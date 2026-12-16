/* Hand-written decoder for 0xB092 (LTE RLC UL AM All PDU) version 1, subpacket 70 version 4.
 * Same style as the generated NVD_* decoders: every block is uper_decode()d into one ASN.1 SEQUENCE
 * and printed with xer_fprint().  The RLC header bytes of each PDU (logged_bytes) are parsed as in
 * TS 36.322: data PDU (D/C=1) header + LSF/SO when RF=1 + LI list while E/E1=1; status PDU (D/C=0)
 * ACK_SN/E1 + NACK list (NACK_SN, E1, E2, SOstart/SOend when E2=1).  Parsing stops at the end of the
 * logged bytes, as the text log does. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include "change_byte_sequence.h"
#include "nvd_common.h"
#include "NVD-B092-v1-Hdr.h"
#include "NVD-B092-v1-SubHdr.h"
#include "NVD-B092-v1-RB.h"
#include "NVD-B092-v1-PDU.h"
#include "NVD-B092-v1-DataHdr.h"
#include "NVD-B092-v1-LsfSo.h"
#include "NVD-B092-v1-Li.h"
#include "NVD-B092-v1-CtrlHdr.h"
#include "NVD-B092-v1-Nack.h"
#include "NVD-B092-v1-So.h"

static unsigned le16_B092(const uint8_t *p) { return p[0] | p[1] << 8; }

/* copy nbits starting at MSB-first bit offset bitoff of src into dst (MSB-first, from bit 0) */
static void be_extract_B092(const uint8_t *src, int bitoff, int nbits, uint8_t *dst)
{
    memset(dst, 0, (nbits + 7) / 8);
    for (int i = 0; i < nbits; i++) {
        int b = bitoff + i;
        if (src[b >> 3] & (0x80 >> (b & 7)))
            dst[i >> 3] |= 0x80 >> (i & 7);
    }
}

static unsigned be_bits_B092(const uint8_t *src, int bitoff, int nbits)
{
    unsigned v = 0;
    for (int i = 0; i < nbits; i++) {
        int b = bitoff + i;
        v = v << 1 | ((src[b >> 3] >> (7 - (b & 7))) & 1);
    }
    return v;
}

static void print_bits_B092(asn_TYPE_descriptor_t *td, const uint8_t *src, int bitoff, int nbits)
{
    uint8_t tmp[8];
    be_extract_B092(src, bitoff, nbits, tmp);
    nvd_decode_print(td, tmp, (nbits + 7) / 8);
}

static void decode_rlc_header_B092(const uint8_t *h, int nbytes)
{
    int tb = nbytes * 8;
    if (tb < 8)
        return;
    if (be_bits_B092(h, 0, 1) == 1) {               /* AMD PDU */
        if (tb < 16) return;
        print_bits_B092(&asn_DEF_NVD_B092_v1_DataHdr, h, 0, 16);
        int rf = be_bits_B092(h, 1, 1), e = be_bits_B092(h, 5, 1), pos = 16;
        if (rf && tb >= 32) {
            print_bits_B092(&asn_DEF_NVD_B092_v1_LsfSo, h, 16, 16);
            pos = 32;
        }
        int k = 0;
        while (e && pos + 12 <= tb) {
            printf("[LI %d]\n", k++);
            print_bits_B092(&asn_DEF_NVD_B092_v1_Li, h, pos, 12);
            e = be_bits_B092(h, pos, 1);
            pos += 12;
        }
    } else {                                         /* STATUS PDU */
        if (tb < 15) return;
        print_bits_B092(&asn_DEF_NVD_B092_v1_CtrlHdr, h, 0, 15);
        int e1 = be_bits_B092(h, 14, 1), pos = 15, k = 0;
        while (e1 && pos + 12 <= tb) {
            printf("[NACK %d]\n", k++);
            print_bits_B092(&asn_DEF_NVD_B092_v1_Nack, h, pos, 12);
            e1 = be_bits_B092(h, pos + 10, 1);
            int e2 = be_bits_B092(h, pos + 11, 1);
            pos += 12;
            if (e2 && pos + 30 <= tb) {
                print_bits_B092(&asn_DEF_NVD_B092_v1_So, h, pos, 30);
                pos += 30;
            }
        }
    }
}

int decode_NVD_B092_v1(uint8_t *hex_data, size_t length, int *index)
{
    int start = *index;
    if (start + 4 > (int)length) { printf("decode error: NVD-B092-v1-Hdr out of range\n"); return -1; }
    int nsub = hex_data[start + 1];
    nvd_decode_print(&asn_DEF_NVD_B092_v1_Hdr, hex_data + start, 4);
    *index += 4;
    for (int s = 0; s < nsub; s++) {
        int so = *index;
        if (so + 4 > (int)length) { printf("decode error: NVD-B092-v1-SubHdr out of range\n"); return -1; }
        int sid = hex_data[so], sver = hex_data[so + 1], ssize = le16_B092(hex_data + so + 2);
        printf("[SubPackets %d]\n", s);
        *index = so + 2;
        convert_endianess(hex_data, index, 2);
        nvd_decode_print(&asn_DEF_NVD_B092_v1_SubHdr, hex_data + so, 4);
        if (ssize < 4 || so + ssize > (int)length) { printf("decode error: subpacket size %d\n", ssize); return -1; }
        if (sid == 70 && sver == 4) {
            int q = so + 4;
            if (q + 20 > so + ssize) { printf("decode error: NVD-B092-v1-RB out of range\n"); return -1; }
            int npdu = le16_B092(hex_data + q + 18);
            *index = q + 4;
            convert_endianess(hex_data, index, 2);   /* enabled PDU log packets */
            convert_endianess(hex_data, index, 2);   /* VT(A) */
            convert_endianess(hex_data, index, 2);   /* VT(S) */
            convert_endianess(hex_data, index, 2);   /* PDU without poll */
            convert_endianess(hex_data, index, 4);   /* byte without poll */
            convert_endianess(hex_data, index, 2);   /* poll SN */
            convert_endianess(hex_data, index, 2);   /* number of PDUs */
            nvd_decode_print(&asn_DEF_NVD_B092_v1_RB, hex_data + q, 20);
            int r = q + 20;
            for (int i = 0; i < npdu; i++) {
                if (r + 7 > so + ssize) { printf("decode error: NVD-B092-v1-PDU out of range\n"); return -1; }
                int lb = le16_B092(hex_data + r + 4);
                if (r + 7 + lb > so + ssize) { printf("decode error: logged bytes out of range\n"); return -1; }
                printf("[RLCUL PDU %d]\n", i);
                *index = r;
                convert_endianess(hex_data, index, 2);
                convert_endianess(hex_data, index, 2);
                convert_endianess(hex_data, index, 2);
                nvd_decode_print(&asn_DEF_NVD_B092_v1_PDU, hex_data + r, 7);
                decode_rlc_header_B092(hex_data + r + 7, lb);
                r += 7 + lb;
            }
        } else {
            printf("subpacket id %d version %d not decoded\n", sid, sver);
        }
        *index = so + ssize;
    }
    printf("decode over\n");
    return 0;
}
