/* Hand-written decoder for the LTE NAS plain OTA log packets, version 1:
 *   0xB0E2 LTE NAS ESM Plain OTA Incoming Message     0xB0E3 LTE NAS ESM Plain OTA Outgoing Message
 *   0xB0EC LTE NAS EMM Plain OTA Incoming Message     0xB0ED LTE NAS EMM Plain OTA Outgoing Message
 * and the security protected NAS log packets, version 1 (added 2026-12-15, batch 7):
 *   0xB0E1 LTE NAS ESM Security Protected Outgoing Msg
 *   0xB0EA LTE NAS EMM Security Protected Incoming Msg  0xB0EB LTE NAS EMM Security Protected Outgoing Msg
 * For those QXDM prints only the raw NAS octets; this decoder prints them too (NVD-NAS-Raw), then the security
 * protected header (security header type / PD, MAC, sequence number) and, when the octets after it are a plain EMM
 * message of a known type (the modem logs some messages already deciphered), that message decoded as for 0xB0EC/B0ED;
 * otherwise (ciphered contents) the rest stays raw.
 * Packet body: version (1 byte), NAS release major/minor/patch (3 bytes), then one NAS message (TS 24.301).
 * Same style as the generated NVD_* decoders: every block is uper_decode()d into one ASN.1 SEQUENCE of
 * module NVD-NAS-EPS and printed with xer_fprint().  NAS octets are big-endian bit fields, so they are passed
 * to uper_decode() unchanged; BCD digits, swapped-BCD time / time zone and byte strings are converted first and
 * re-encoded with a small UPER bit writer.  Mandatory IEs are decoded per message type; optional IEs are read
 * by IEI (type 1 half-octet IEs, TV with a fixed length, TLV, TLV-E) and printed as Iei [+ Len] + contents;
 * an IE or message type without a breakdown is printed as Raw so no octet is skipped silently.  Every read is
 * bounded by the end of the packet. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "nvd_common.h"
#include "NVD-NAS-Hdr.h"
#include "NVD-NAS-Dir.h"
#include "NVD-NAS-EmmHdr.h"
#include "NVD-NAS-EsmHdr.h"
#include "NVD-NAS-MsgType.h"
#include "NVD-NAS-SecHdr.h"
#include "NVD-NAS-KsiSeq.h"
#include "NVD-NAS-ShortMac.h"
#include "NVD-NAS-Iei.h"
#include "NVD-NAS-Len.h"
#include "NVD-NAS-LenE.h"
#include "NVD-NAS-Raw.h"
#include "NVD-NAS-Half.h"
#include "NVD-NAS-NeksiUpdType.h"
#include "NVD-NAS-EpsUpdateResult.h"
#include "NVD-NAS-IdHdr.h"
#include "NVD-NAS-Plmn.h"
#include "NVD-NAS-GutiTail.h"
#include "NVD-NAS-Digits.h"
#include "NVD-NAS-GprsTimer.h"
#include "NVD-NAS-TaiListHdr.h"
#include "NVD-NAS-Tac.h"
#include "NVD-NAS-BearerStatus.h"
#include "NVD-NAS-EmergNumHdr.h"
#include "NVD-NAS-EpsNfs1.h"
#include "NVD-NAS-EpsNfs2.h"
#include "NVD-NAS-UeNetCap1.h"
#include "NVD-NAS-UeNetCap2.h"
#include "NVD-NAS-UeNetCap3.h"
#include "NVD-NAS-UeNetCap4.h"
#include "NVD-NAS-UeNetCap5.h"
#include "NVD-NAS-UeNetCap6.h"
#include "NVD-NAS-UeNetCap7.h"
#include "NVD-NAS-VoiceDomain.h"
#include "NVD-NAS-GutiType.h"
#include "NVD-NAS-MsNfs.h"
#include "NVD-NAS-UeAddSecCap.h"
#include "NVD-NAS-UeStatus.h"
#include "NVD-NAS-TimeZone.h"
#include "NVD-NAS-UniversalTime.h"
#include "NVD-NAS-ApnAmbr.h"
#include "NVD-NAS-ApnAmbrExt.h"
#include "NVD-NAS-ApnAmbrExt2.h"
#include "NVD-NAS-PcoHdr.h"
#include "NVD-NAS-PcoItem.h"

/* ---- small UPER bit writer for converted values ---- */
typedef struct { uint8_t *b; size_t cap, nbits; } nas_bw;

static void nas_bw_put(nas_bw *w, uint64_t v, int n)
{
    for (int i = n - 1; i >= 0; i--) {
        size_t k = w->nbits++;
        if ((k >> 3) < w->cap && ((v >> i) & 1))
            w->b[k >> 3] |= 0x80 >> (k & 7);
    }
}

static void nas_print_raw(const uint8_t *p, int n)            /* NVD-NAS-Raw: 16-bit length + octets */
{
    if (n < 0) n = 0;
    uint8_t *buf = calloc(n + 3, 1);
    if (!buf) return;
    buf[0] = n >> 8; buf[1] = n & 0xFF;
    memcpy(buf + 2, p, n);
    nvd_decode_print(&asn_DEF_NVD_NAS_Raw, buf, n + 2);
    free(buf);
}

static void nas_print_digits(const char *s)                   /* NVD-NAS-Digits: 6-bit length + 7-bit chars */
{
    uint8_t buf[64] = {0};
    nas_bw w = { buf, sizeof buf, 0 };
    int n = strlen(s);
    if (n > 63) n = 63;
    nas_bw_put(&w, n, 6);
    for (int i = 0; i < n; i++) nas_bw_put(&w, (uint8_t)s[i] & 0x7F, 7);
    nvd_decode_print(&asn_DEF_NVD_NAS_Digits, buf, (w.nbits + 7) / 8);
}

static void nas_print_u8(asn_TYPE_descriptor_t *td, unsigned v)
{
    uint8_t b = v;
    nvd_decode_print(td, &b, 1);
}

static void nas_print_half(asn_TYPE_descriptor_t *td, unsigned v)  /* 4-bit value types */
{
    uint8_t b = (v & 0xF) << 4;
    nvd_decode_print(td, &b, 1);
}

static void nas_print_len16(unsigned v)
{
    uint8_t b[2] = { v >> 8, v & 0xFF };
    nvd_decode_print(&asn_DEF_NVD_NAS_LenE, b, 2);
}

/* BCD digits, low nibble first, 0xF = filler; first_hi: start with the high nibble of p[0] */
static void nas_bcd(const uint8_t *p, int n, int first_hi, char *out, int cap)
{
    int k = 0;
    for (int i = 0; i < n; i++) {
        int lo = p[i] & 0xF, hi = p[i] >> 4;
        if (!(i == 0 && first_hi)) { if (lo != 0xF && k < cap - 1) out[k++] = lo < 10 ? '0' + lo : '?'; }
        if (hi != 0xF && k < cap - 1) out[k++] = hi < 10 ? '0' + hi : '?';
    }
    out[k] = 0;
}

static unsigned nas_swbcd(uint8_t b) { return (b & 0xF) * 10 + (b >> 4); }

static void nas_print_tz(uint8_t b)
{
    unsigned q = (b & 0x7) * 10 + (b >> 4);
    uint8_t o = ((b >> 3) & 1) << 7 | (q & 0x7F);
    nvd_decode_print(&asn_DEF_NVD_NAS_TimeZone, &o, 1);
}

/* ---- IE contents ---- */
static void nas_mobile_identity(const uint8_t *p, int n)          /* 9.9.3.12, n = contents length */
{
    if (n < 1) return;
    nvd_decode_print(&asn_DEF_NVD_NAS_IdHdr, p, 1);
    if ((p[0] & 7) == 6 && n >= 11) {
        nvd_decode_print(&asn_DEF_NVD_NAS_Plmn, p + 1, 3);
        nvd_decode_print(&asn_DEF_NVD_NAS_GutiTail, p + 4, 7);
        if (n > 11) nas_print_raw(p + 11, n - 11);
    } else if ((p[0] & 7) == 1 || (p[0] & 7) == 3) {        /* IMSI / IMEI: digit 1 in the high nibble of octet 3 */
        char d[64];
        nas_bcd(p, n, 1, d, sizeof d);
        nas_print_digits(d);
    } else if (n > 1) {
        nas_print_raw(p + 1, n - 1);
    }
}

static void nas_tai_list(const uint8_t *p, int n)                 /* 9.9.3.33 */
{
    int i = 0, k = 0;
    while (i < n) {
        int type = (p[i] >> 5) & 3, cnt = (p[i] & 0x1F) + 1;
        int need = type == 0 ? 4 + 2 * cnt : type == 1 ? 6 : 1 + 5 * cnt;
        if (i + need > n) { nas_print_raw(p + i, n - i); return; }
        printf("[TAI %d]\n", k++);
        nvd_decode_print(&asn_DEF_NVD_NAS_TaiListHdr, p + i, 1);
        if (type == 2) {
            for (int j = 0; j < cnt; j++) {
                nvd_decode_print(&asn_DEF_NVD_NAS_Plmn, p + i + 1 + 5 * j, 3);
                nvd_decode_print(&asn_DEF_NVD_NAS_Tac, p + i + 4 + 5 * j, 2);
            }
        } else {
            nvd_decode_print(&asn_DEF_NVD_NAS_Plmn, p + i + 1, 3);
            for (int j = 0; j < (type == 0 ? cnt : 1); j++)
                nvd_decode_print(&asn_DEF_NVD_NAS_Tac, p + i + 4 + 2 * j, 2);
        }
        i += need;
    }
}

static void nas_emergency_numbers(const uint8_t *p, int n)        /* 24.008 10.5.3.13 */
{
    int i = 0, k = 0;
    while (i + 2 <= n) {
        int l = p[i];
        if (l < 1 || i + 1 + l > n) break;
        printf("[Number %d]\n", k++);
        nvd_decode_print(&asn_DEF_NVD_NAS_EmergNumHdr, p + i, 2);
        char d[64];
        nas_bcd(p + i + 2, l - 1, 0, d, sizeof d);
        nas_print_digits(d);
        i += 1 + l;
    }
    if (i < n) nas_print_raw(p + i, n - i);
}

static void nas_bits_octets(asn_TYPE_descriptor_t **tds, int ntd, const uint8_t *p, int n)
{
    int i;
    for (i = 0; i < n && i < ntd; i++) nvd_decode_print(tds[i], p + i, 1);
    if (i < n) nas_print_raw(p + i, n - i);
}

static void nas_apn_ambr(const uint8_t *p, int n)                 /* 9.9.4.2 */
{
    if (n >= 2) nvd_decode_print(&asn_DEF_NVD_NAS_ApnAmbr, p, 2);
    if (n >= 4) nvd_decode_print(&asn_DEF_NVD_NAS_ApnAmbrExt, p + 2, 2);
    if (n >= 6) nvd_decode_print(&asn_DEF_NVD_NAS_ApnAmbrExt2, p + 4, 2);
    if (n > 6 || n % 2) nas_print_raw(p + (n > 6 ? 6 : n - 1), n > 6 ? n - 6 : 1);
}

static void nas_pco(const uint8_t *p, int n)                      /* 24.008 10.5.6.3 */
{
    if (n < 1) return;
    nvd_decode_print(&asn_DEF_NVD_NAS_PcoHdr, p, 1);
    int i = 1, k = 0;
    while (i + 3 <= n) {
        int id = p[i] << 8 | p[i + 1], l = p[i + 2];
        if (i + 3 + l > n) break;
        printf("[Protocol %d]\n", k++);
        nvd_decode_print(&asn_DEF_NVD_NAS_PcoItem, p + i, 3);
        if (id >= 0xFF00 && l >= 3) {                 /* operator specific use: PLMN + application specific information */
            nvd_decode_print(&asn_DEF_NVD_NAS_Plmn, p + i + 3, 3);
            nas_print_raw(p + i + 6, l - 3);
        } else {
            nas_print_raw(p + i + 3, l);
        }
        i += 3 + l;
    }
    if (i < n) nas_print_raw(p + i, n - i);
}

/* ---- optional IE dispatch ---- */
enum { F_T1, F_TV, F_TLV, F_TLVE };
typedef struct { int iei; int fmt; int tvlen; void (*fn)(const uint8_t *, int); const char *name; } nas_ie;

static void ie_timer(const uint8_t *p, int n) { if (n >= 1) nvd_decode_print(&asn_DEF_NVD_NAS_GprsTimer, p, 1); }
static void ie_guti(const uint8_t *p, int n) { nas_mobile_identity(p, n); }
static void ie_bearer(const uint8_t *p, int n) { if (n >= 2) nvd_decode_print(&asn_DEF_NVD_NAS_BearerStatus, p, 2); if (n > 2) nas_print_raw(p + 2, n - 2); }
static void ie_epsnfs(const uint8_t *p, int n)
{
    asn_TYPE_descriptor_t *t[] = { &asn_DEF_NVD_NAS_EpsNfs1, &asn_DEF_NVD_NAS_EpsNfs2 };
    nas_bits_octets(t, 2, p, n);
}
static void ie_uenetcap(const uint8_t *p, int n)
{
    asn_TYPE_descriptor_t *t[] = { &asn_DEF_NVD_NAS_UeNetCap1, &asn_DEF_NVD_NAS_UeNetCap2, &asn_DEF_NVD_NAS_UeNetCap3,
        &asn_DEF_NVD_NAS_UeNetCap4, &asn_DEF_NVD_NAS_UeNetCap5, &asn_DEF_NVD_NAS_UeNetCap6, &asn_DEF_NVD_NAS_UeNetCap7 };
    nas_bits_octets(t, 7, p, n);
}
static void ie_tai(const uint8_t *p, int n) { if (n >= 5) { nvd_decode_print(&asn_DEF_NVD_NAS_Plmn, p, 3); nvd_decode_print(&asn_DEF_NVD_NAS_Tac, p + 3, 2); } }
static void ie_voice(const uint8_t *p, int n) { if (n >= 1) nvd_decode_print(&asn_DEF_NVD_NAS_VoiceDomain, p, 1); if (n > 1) nas_print_raw(p + 1, n - 1); }
static void ie_gutitype(const uint8_t *p, int n) { (void)n; nas_print_half(&asn_DEF_NVD_NAS_GutiType, p[0] & 0xF); }
static void ie_msnfs(const uint8_t *p, int n) { (void)n; nas_print_half(&asn_DEF_NVD_NAS_MsNfs, p[0] & 0xF); }
static void ie_addsec(const uint8_t *p, int n) { if (n >= 4) nvd_decode_print(&asn_DEF_NVD_NAS_UeAddSecCap, p, 4); if (n > 4 || n < 4) nas_print_raw(p + (n >= 4 ? 4 : 0), n >= 4 ? n - 4 : n); }
static void ie_uestatus(const uint8_t *p, int n) { if (n >= 1) nvd_decode_print(&asn_DEF_NVD_NAS_UeStatus, p, 1); if (n > 1) nas_print_raw(p + 1, n - 1); }
static void ie_tz(const uint8_t *p, int n) { if (n >= 1) nas_print_tz(p[0]); }
static void ie_utime(const uint8_t *p, int n)
{
    if (n < 7) return;
    uint8_t o[6];
    for (int i = 0; i < 6; i++) o[i] = nas_swbcd(p[i]);
    nvd_decode_print(&asn_DEF_NVD_NAS_UniversalTime, o, 6);
    nas_print_tz(p[6]);
}

static const nas_ie IE_TAU_REQ[] = {     /* 8.2.29 */
    { 0x0B, F_T1, 1, 0, "Non-current native NAS key set identifier" },
    { 0x13, F_TV, 6, 0, "Old location area identification" },
    { 0x19, F_TV, 4, 0, "Old P-TMSI signature" },
    { 0x50, F_TLV, 0, ie_guti, "Additional GUTI" },
    { 0x52, F_TV, 6, ie_tai, "Last visited registered TAI" },
    { 0x55, F_TV, 5, 0, "NonceUE" },
    { 0x57, F_TLV, 0, ie_bearer, "EPS bearer context status" },
    { 0x58, F_TLV, 0, ie_uenetcap, "UE Network Capability" },
    { 0x5C, F_TV, 3, 0, "DRX parameter" },
    { 0x5D, F_TLV, 0, ie_voice, "Voice domain preference and UE's usage setting" },
    { 0x0C, F_T1, 1, ie_msnfs, "MS Network Feature Support" },
    { 0x0D, F_T1, 1, 0, "Device properties" },
    { 0x0E, F_T1, 1, ie_gutitype, "Old GUTI type" },
    { 0x0F, F_T1, 1, 0, "Additional update type" },
    { 0x0A, F_T1, 1, 0, "TMSI based NRI container" },
    { 0x09, F_T1, 1, 0, "TMSI status" },
    { 0x6F, F_TLV, 0, ie_addsec, "UE additional security capability" },
    { 0x6D, F_TLV, 0, ie_uestatus, "UE status" },
    { -1, 0, 0, 0, 0 } };
static const nas_ie IE_TAU_ACC[] = {     /* 8.2.26 */
    { 0x5A, F_TV, 2, ie_timer, "T3412 value" },
    { 0x50, F_TLV, 0, ie_guti, "GUTI" },
    { 0x54, F_TLV, 0, nas_tai_list, "TAI list" },
    { 0x57, F_TLV, 0, ie_bearer, "EPS bearer context status" },
    { 0x13, F_TV, 6, 0, "Location area identification" },
    { 0x53, F_TV, 2, 0, "EMM cause" },
    { 0x17, F_TV, 2, ie_timer, "T3402 value" },
    { 0x59, F_TV, 2, ie_timer, "T3423 value" },
    { 0x34, F_TLV, 0, nas_emergency_numbers, "Emergency number list" },
    { 0x64, F_TLV, 0, ie_epsnfs, "EPS network feature support" },
    { 0x0F, F_T1, 1, 0, "Additional update result" },
    { 0x08, F_T1, 1, 0, "SMS services status" },
    { -1, 0, 0, 0, 0 } };
static const nas_ie IE_EMM_INFO[] = {    /* 8.2.13 */
    { 0x46, F_TV, 2, ie_tz, "Local Time Zone" },
    { 0x47, F_TV, 8, ie_utime, "Universal Time And Local Time Zone" },
    { -1, 0, 0, 0, 0 } };
static const nas_ie IE_ESM_MOD_REQ[] = { /* 8.3.18 */
    { 0x5E, F_TLV, 0, nas_apn_ambr, "APN-AMBR" },
    { 0x27, F_TLV, 0, nas_pco, "Protocol Configuration Options" },
    { 0x32, F_TV, 2, 0, "Negotiated LLC SAPI" },
    { 0x08, F_T1, 1, 0, "Radio priority" },
    { 0x0C, F_T1, 1, 0, "WLAN offload indication" },
    { 0x7B, F_TLVE, 0, 0, "Extended protocol configuration options" },
    { -1, 0, 0, 0, 0 } };
static const nas_ie IE_ESM_PCO_ONLY[] = {
    { 0x27, F_TLV, 0, nas_pco, "Protocol Configuration Options" },
    { 0x7B, F_TLVE, 0, 0, "Extended protocol configuration options" },
    { -1, 0, 0, 0, 0 } };
static const nas_ie IE_NONE[] = { { -1, 0, 0, 0, 0 } };

static void nas_optional_ies(const uint8_t *p, int i, int end, const nas_ie *tab)
{
    while (i < end) {
        int o = p[i], hi = o >> 4;
        const nas_ie *e = 0;
        for (const nas_ie *t = tab; t->iei >= 0; t++)
            if ((t->fmt == F_T1 && t->iei == hi) || (t->fmt != F_T1 && t->iei == o)) { e = t; break; }
        int fmt = e ? e->fmt : (o & 0x80) ? F_T1 : (o == 0x78 || o == 0x7B) ? F_TLVE : F_TLV;
        if (fmt == F_T1) {
            printf("[%s]\n", e ? e->name : "IE");
            nas_print_u8(&asn_DEF_NVD_NAS_Iei, hi);
            if (e && e->fn) e->fn(p + i, 1); else nas_print_half(&asn_DEF_NVD_NAS_Half, o & 0xF);
            i += 1;
        } else if (fmt == F_TV) {
            int l = e->tvlen;
            if (i + l > end) break;
            printf("[%s]\n", e->name);
            nas_print_u8(&asn_DEF_NVD_NAS_Iei, o);
            if (e->fn) e->fn(p + i + 1, l - 1); else nas_print_raw(p + i + 1, l - 1);
            i += l;
        } else {
            int h = fmt == F_TLVE ? 3 : 2;
            if (i + h > end) break;
            int l = fmt == F_TLVE ? (p[i + 1] << 8 | p[i + 2]) : p[i + 1];
            if (i + h + l > end) break;
            printf("[%s]\n", e ? e->name : "IE");
            nas_print_u8(&asn_DEF_NVD_NAS_Iei, o);
            if (fmt == F_TLVE) nas_print_len16(l); else nas_print_u8(&asn_DEF_NVD_NAS_Len, l);
            if (e && e->fn) e->fn(p + i + h, l); else nas_print_raw(p + i + h, l);
            i += h + l;
        }
    }
    if (i < end) {
        printf("decode error: IE truncated at offset %d\n", i);
        nas_print_raw(p + i, end - i);
    }
}

/* ---- messages ---- */
static const char *nas_emm_name(int t)
{
    switch (t) {
    case 0x41: return "Attach Request"; case 0x42: return "Attach Accept"; case 0x43: return "Attach Complete";
    case 0x44: return "Attach Reject"; case 0x45: return "Detach Request"; case 0x46: return "Detach Accept";
    case 0x48: return "Tracking Area Update Request"; case 0x49: return "Tracking Area Update Accept";
    case 0x4A: return "Tracking Area Update Complete"; case 0x4B: return "Tracking Area Update Reject";
    case 0x4C: return "Extended Service Request"; case 0x4D: return "Control Plane Service Request";
    case 0x4E: return "Service Reject"; case 0x4F: return "Service Accept";
    case 0x50: return "GUTI Reallocation Command"; case 0x51: return "GUTI Reallocation Complete";
    case 0x52: return "Authentication Request"; case 0x53: return "Authentication Response";
    case 0x54: return "Authentication Reject"; case 0x55: return "Identity Request"; case 0x56: return "Identity Response";
    case 0x5C: return "Authentication Failure"; case 0x5D: return "Security Mode Command";
    case 0x5E: return "Security Mode Complete"; case 0x5F: return "Security Mode Reject";
    case 0x60: return "EMM Status"; case 0x61: return "EMM Information";
    case 0x62: return "Downlink NAS Transport"; case 0x63: return "Uplink NAS Transport";
    case 0x64: return "CS Service Notification"; case 0x68: return "Downlink Generic NAS Transport";
    case 0x69: return "Uplink Generic NAS Transport";
    }
    return "Unknown EMM message";
}

static const char *nas_esm_name(int t)
{
    switch (t) {
    case 0xC1: return "Activate Default EPS Bearer Context Request"; case 0xC2: return "Activate Default EPS Bearer Context Accept";
    case 0xC3: return "Activate Default EPS Bearer Context Reject"; case 0xC5: return "Activate Dedicated EPS Bearer Context Request";
    case 0xC6: return "Activate Dedicated EPS Bearer Context Accept"; case 0xC7: return "Activate Dedicated EPS Bearer Context Reject";
    case 0xC9: return "Modify EPS Bearer Context Request"; case 0xCA: return "Modify EPS Bearer Context Accept";
    case 0xCB: return "Modify EPS Bearer Context Reject"; case 0xCD: return "Deactivate EPS Bearer Context Request";
    case 0xCE: return "Deactivate EPS Bearer Context Accept"; case 0xD0: return "PDN Connectivity Request";
    case 0xD1: return "PDN Connectivity Reject"; case 0xD2: return "PDN Disconnect Request"; case 0xD3: return "PDN Disconnect Reject";
    case 0xD4: return "Bearer Resource Allocation Request"; case 0xD5: return "Bearer Resource Allocation Reject";
    case 0xD6: return "Bearer Resource Modification Request"; case 0xD7: return "Bearer Resource Modification Reject";
    case 0xD9: return "ESM Information Request"; case 0xDA: return "ESM Information Response"; case 0xDB: return "Notification";
    case 0xDC: return "ESM Dummy Message"; case 0xE8: return "ESM Status"; case 0xEA: return "Remote UE Report";
    case 0xEB: return "Remote UE Report Response"; case 0xEC: return "ESM Data Transport";
    }
    return "Unknown ESM message";
}

static void nas_message(const uint8_t *p, int i, int end, int depth)
{
    if (i >= end) return;
    int pd = p[i] & 0xF, sht = p[i] >> 4;
    if (pd == 7) {
        nvd_decode_print(&asn_DEF_NVD_NAS_EmmHdr, p + i, 1);
        if (sht == 12) {                                   /* SERVICE REQUEST */
            if (i + 4 > end) { printf("decode error: SERVICE REQUEST out of range\n"); return; }
            printf("[Service Request]\n");
            nvd_decode_print(&asn_DEF_NVD_NAS_KsiSeq, p + i + 1, 1);
            nvd_decode_print(&asn_DEF_NVD_NAS_ShortMac, p + i + 2, 2);
            if (i + 4 < end) nas_print_raw(p + i + 4, end - i - 4);
            return;
        }
        if (sht >= 1 && sht <= 5 && depth == 0) {          /* security protected: MAC + SQN, then the plain message */
            if (i + 6 > end) { printf("decode error: security header out of range\n"); return; }
            nvd_decode_print(&asn_DEF_NVD_NAS_SecHdr, p + i + 1, 5);
            nas_message(p, i + 6, end, 1);
            return;
        }
        if (sht != 0 || i + 2 > end) { if (i + 1 < end) nas_print_raw(p + i + 1, end - i - 1); return; }
        int mt = p[i + 1];
        nvd_decode_print(&asn_DEF_NVD_NAS_MsgType, p + i + 1, 1);
        printf("[%s]\n", nas_emm_name(mt));
        int q = i + 2;
        switch (mt) {
        case 0x48:                                          /* TAU REQUEST: NAS KSI + EPS update type, old GUTI (LV) */
            if (q + 2 > end || q + 2 + p[q + 1] > end) { printf("decode error: TAU REQUEST out of range\n"); break; }
            nvd_decode_print(&asn_DEF_NVD_NAS_NeksiUpdType, p + q, 1);
            nas_print_u8(&asn_DEF_NVD_NAS_Len, p[q + 1]);
            nas_mobile_identity(p + q + 2, p[q + 1]);
            nas_optional_ies(p, q + 2 + p[q + 1], end, IE_TAU_REQ);
            return;
        case 0x49:                                          /* TAU ACCEPT: EPS update result */
            if (q + 1 > end) { printf("decode error: TAU ACCEPT out of range\n"); break; }
            nvd_decode_print(&asn_DEF_NVD_NAS_EpsUpdateResult, p + q, 1);
            nas_optional_ies(p, q + 1, end, IE_TAU_ACC);
            return;
        case 0x4A:                                          /* TAU COMPLETE: no IEs */
            nas_optional_ies(p, q, end, IE_NONE);
            return;
        case 0x61:                                          /* EMM INFORMATION: optional IEs only */
            nas_optional_ies(p, q, end, IE_EMM_INFO);
            return;
        }
        if (q < end) nas_print_raw(p + q, end - q);
    } else if (pd == 2) {
        if (i + 3 > end) { printf("decode error: ESM header out of range\n"); return; }
        nvd_decode_print(&asn_DEF_NVD_NAS_EsmHdr, p + i, 2);
        int mt = p[i + 2];
        nvd_decode_print(&asn_DEF_NVD_NAS_MsgType, p + i + 2, 1);
        printf("[%s]\n", nas_esm_name(mt));
        int q = i + 3;
        if (mt == 0xC9) nas_optional_ies(p, q, end, IE_ESM_MOD_REQ);
        else if (mt == 0xCA || mt == 0xCE || mt == 0xC2 || mt == 0xC6) nas_optional_ies(p, q, end, IE_ESM_PCO_ONLY);
        else if (q < end) nas_print_raw(p + q, end - q);
    } else {
        nvd_decode_print(&asn_DEF_NVD_NAS_EmmHdr, p + i, 1);
        if (i + 1 < end) nas_print_raw(p + i + 1, end - i - 1);
    }
}

static int nas_decode(uint8_t *hex_data, size_t length, int *index, int dir)
{
    int start = *index, end = (int)length;
    if (start + 4 > end) { printf("decode error: NVD-NAS-Hdr out of range\n"); return -1; }
    nvd_decode_print(&asn_DEF_NVD_NAS_Hdr, hex_data + start, 4);
    uint8_t d = dir ? 0x80 : 0;
    nvd_decode_print(&asn_DEF_NVD_NAS_Dir, &d, 1);
    nas_message(hex_data, start + 4, end, 0);
    *index = end;
    printf("decode over\n");
    return 0;
}

static int nas_sec_decode(uint8_t *hex_data, size_t length, int *index, int dir)
{
    int start = *index, end = (int)length, i = start + 4;
    if (start + 4 > end) { printf("decode error: NVD-NAS-Hdr out of range\n"); return -1; }
    nvd_decode_print(&asn_DEF_NVD_NAS_Hdr, hex_data + start, 4);
    uint8_t d = dir ? 0x80 : 0;
    nvd_decode_print(&asn_DEF_NVD_NAS_Dir, &d, 1);
    printf("[Raw data]\n");
    nas_print_raw(hex_data + i, end - i);
    if (i + 6 <= end) {
        printf("[Security protected NAS message]\n");
        nvd_decode_print(&asn_DEF_NVD_NAS_EmmHdr, hex_data + i, 1);
        nvd_decode_print(&asn_DEF_NVD_NAS_SecHdr, hex_data + i + 1, 5);
        int q = i + 6;
        if (q + 2 <= end && hex_data[q] == 0x07 && strncmp(nas_emm_name(hex_data[q + 1]), "Unknown", 7) != 0) {
            printf("[Plain NAS message]\n");
            nas_message(hex_data, q, end, 1);
        } else if (q < end) {
            printf("[Ciphered NAS message]\n");
            nas_print_raw(hex_data + q, end - q);
        }
    }
    *index = end;
    printf("decode over\n");
    return 0;
}

int decode_NVD_B0E1_v1(uint8_t *hex_data, size_t length, int *index) { return nas_sec_decode(hex_data, length, index, 0); }
int decode_NVD_B0EA_v1(uint8_t *hex_data, size_t length, int *index) { return nas_sec_decode(hex_data, length, index, 1); }
int decode_NVD_B0EB_v1(uint8_t *hex_data, size_t length, int *index) { return nas_sec_decode(hex_data, length, index, 0); }
int decode_NVD_B0E2_v1(uint8_t *hex_data, size_t length, int *index) { return nas_decode(hex_data, length, index, 1); }
int decode_NVD_B0E3_v1(uint8_t *hex_data, size_t length, int *index) { return nas_decode(hex_data, length, index, 0); }
int decode_NVD_B0EC_v1(uint8_t *hex_data, size_t length, int *index) { return nas_decode(hex_data, length, index, 1); }
int decode_NVD_B0ED_v1(uint8_t *hex_data, size_t length, int *index) { return nas_decode(hex_data, length, index, 0); }
