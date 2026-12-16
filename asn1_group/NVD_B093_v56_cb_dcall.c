/* Hand-written decoder for 0xB093 (LTE RLC UL AM Control PDU) version 56.
 * Same style as the generated NVD_* decoders: every block is uper_decode()d into one ASN.1 SEQUENCE and printed
 * with xer_fprint().  Packet: version, 3 reserved, Num PDUs u16, then per PDU an 8-byte header
 * {RB cfg idx u8, SN length code u8 (2 = 10 bits), Control PDU Size u16, Sub FN u8, 1 reserved, word16 {SFN 10, 6 bits}}
 * followed by Control PDU Size bytes of the RLC control PDU, parsed as a TS 36.322 STATUS PDU (10-bit SN):
 * D/C, CPT, ACK_SN, E1, then NACK_SN / E1 / E2 entries with SOstart / SOend when E2 = 1.  Parsing stops at the
 * end of the logged bytes, as the text log does. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "change_byte_sequence.h"
#include "nvd_common.h"
#include "NVD-B093-v56-Hdr.h"
#include "NVD-B093-v56-PDU.h"
#include "NVD-B093-v56-CtrlHdr.h"
#include "NVD-B093-v56-Nack.h"
#include "NVD-B093-v56-So.h"
#include "NVD-B093-v56-Raw.h"

static unsigned le16_B093(const uint8_t *p) { return p[0] | p[1] << 8; }

static void be_extract_B093(const uint8_t *src, int bitoff, int nbits, uint8_t *dst)
{
    memset(dst, 0, (nbits + 7) / 8);
    for (int i = 0; i < nbits; i++) {
        int b = bitoff + i;
        if (src[b >> 3] & (0x80 >> (b & 7)))
            dst[i >> 3] |= 0x80 >> (i & 7);
    }
}

static unsigned be_bits_B093(const uint8_t *src, int bitoff, int nbits)
{
    unsigned v = 0;
    for (int i = 0; i < nbits; i++) {
        int b = bitoff + i;
        v = v << 1 | ((src[b >> 3] >> (7 - (b & 7))) & 1);
    }
    return v;
}

static void print_bits_B093(asn_TYPE_descriptor_t *td, const uint8_t *src, int bitoff, int nbits)
{
    uint8_t tmp[8];
    be_extract_B093(src, bitoff, nbits, tmp);
    nvd_decode_print(td, tmp, (nbits + 7) / 8);
}

static void print_raw_B093(const uint8_t *p, int n)
{
    uint8_t *buf = calloc(n + 3, 1);
    if (!buf) return;
    buf[0] = n >> 8; buf[1] = n & 0xFF;
    memcpy(buf + 2, p, n);
    nvd_decode_print(&asn_DEF_NVD_B093_v56_Raw, buf, n + 2);
    free(buf);
}

static void decode_status_B093(const uint8_t *h, int nbytes)
{
    int tb = nbytes * 8;
    if (tb < 15 || be_bits_B093(h, 0, 1) != 0) { print_raw_B093(h, nbytes); return; }
    print_bits_B093(&asn_DEF_NVD_B093_v56_CtrlHdr, h, 0, 15);
    int e1 = be_bits_B093(h, 14, 1), pos = 15, k = 0;
    while (e1 && pos + 12 <= tb) {
        printf("[NACK %d]\n", k++);
        print_bits_B093(&asn_DEF_NVD_B093_v56_Nack, h, pos, 12);
        e1 = be_bits_B093(h, pos + 10, 1);
        int e2 = be_bits_B093(h, pos + 11, 1);
        pos += 12;
        if (e2 && pos + 30 <= tb) {
            print_bits_B093(&asn_DEF_NVD_B093_v56_So, h, pos, 30);
            pos += 30;
        }
    }
}

int decode_NVD_B093_v56(uint8_t *hex_data, size_t length, int *index)
{
    int start = *index;
    if (start + 6 > (int)length) { printf("decode error: NVD-B093-v56-Hdr out of range\n"); return -1; }
    int npdu = le16_B093(hex_data + start + 4);
    *index = start + 4;
    convert_endianess(hex_data, index, 2);
    nvd_decode_print(&asn_DEF_NVD_B093_v56_Hdr, hex_data + start, 6);
    int r = start + 6;
    for (int i = 0; i < npdu; i++) {
        if (r + 8 > (int)length) { printf("decode error: NVD-B093-v56-PDU out of range\n"); return -1; }
        int sz = le16_B093(hex_data + r + 2), snl = hex_data[r + 1];
        if (r + 8 + sz > (int)length) { printf("decode error: control PDU bytes out of range\n"); return -1; }
        printf("[PDUs %d]\n", i);
        *index = r + 2;
        convert_endianess(hex_data, index, 2);
        *index = r + 6;
        convert_endianess(hex_data, index, 2);
        nvd_decode_print(&asn_DEF_NVD_B093_v56_PDU, hex_data + r, 8);
        if (snl == 2) decode_status_B093(hex_data + r + 8, sz);
        else print_raw_B093(hex_data + r + 8, sz);
        r += 8 + sz;
    }
    *index = r;
    printf("decode over\n");
    return 0;
}
