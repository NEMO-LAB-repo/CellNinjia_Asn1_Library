/* Hand-written decoder for 0xB063 (LTE MAC DL Transport Block) versions 49 and 50.
 * Layout (all words little-endian):
 *   header 8 bytes: Version, 3 reserved, Num Tb, reserved, Num LCID, Reason
 *   v49 only: 19 fixed 28-byte RB config entries (first Num LCID printed)
 *   per TB (Num Tb): 16-byte TB common info, then Num MAC Sdu SDU entries of 12 bytes:
 *     MAC CE (Is MCE = 1): 3-byte common word + 9-byte CE payload
 *     otherwise: 12-byte MAC/RLC/PDCP info, then Num NLOs 4-byte dynamic LI entries, then Num PDCP Grp
 *     groups of 4-byte entries (a group ends at the entry whose e bit is 0).
 * Group Type is not a field of the entry; the text log derives it: cs=1 -> PDCP_HEADER_INFO if Hdr Flag
 * else PDCP_FRAG_TAIL_INNER_INFO; cs=0 -> PDCP_START_INFO / PDCP_END_INFO alternately within a group. */
#include <stdio.h>
#include <stdint.h>
#include "change_byte_sequence.h"
#include "nvd_common.h"
#include "NVD-B063-Hdr.h"
#include "NVD-B063-RB.h"
#include "NVD-B063-TB.h"
#include "NVD-B063-MCE.h"
#include "NVD-B063-SDU.h"
#include "NVD-B063-DynLog.h"
#include "NVD-B063-PdcpEnt.h"

static uint32_t le32_B063(const uint8_t *p) { return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }

static int decode_B063_common(uint8_t *hex_data, size_t length, int *index, int has_rb_area)
{
    int o = *index;
    if (o + 8 > (int)length) { printf("decode error: NVD-B063-Hdr out of range\n"); return -1; }
    int num_tb = hex_data[o + 4], num_lcid = hex_data[o + 6];
    nvd_decode_print(&asn_DEF_NVD_B063_Hdr, hex_data + o, 8);
    o += 8;
    if (has_rb_area) {
        if (o + 28 * 19 > (int)length) { printf("decode error: NVD-B063-RB out of range\n"); return -1; }
        for (int i = 0; i < num_lcid && i < 19; i++) {
            int q = o + 28 * i;
            printf("[RB Config %d]\n", i);
            *index = q;
            for (int k = 0; k < 7; k++) convert_endianess(hex_data, index, 4);
            nvd_decode_print(&asn_DEF_NVD_B063_RB, hex_data + q, 28);
        }
        o += 28 * 19;
    }
    for (int t = 0; t < num_tb; t++) {
        if (o + 16 > (int)length) { printf("decode error: NVD-B063-TB out of range\n"); return -1; }
        int num_sdu = hex_data[o + 13];
        printf("[TB Info %d]\n", t);
        *index = o;
        for (int k = 0; k < 4; k++) convert_endianess(hex_data, index, 4);
        nvd_decode_print(&asn_DEF_NVD_B063_TB, hex_data + o, 16);
        o += 16;
        for (int s = 0; s < num_sdu; s++) {
            if (o + 12 > (int)length) { printf("decode error: NVD-B063-SDU out of range\n"); return -1; }
            printf("[MAC Sdu Info %d]\n", s);
            if (hex_data[o] & 1) {                       /* MAC CE */
                *index = o;
                convert_endianess(hex_data, index, 3);
                nvd_decode_print(&asn_DEF_NVD_B063_MCE, hex_data + o, 12);
                o += 12;
                continue;
            }
            int num_grp = hex_data[o + 8], num_nlo = hex_data[o + 9];
            *index = o;
            convert_endianess(hex_data, index, 12);
            nvd_decode_print(&asn_DEF_NVD_B063_SDU, hex_data + o, 12);
            o += 12;
            for (int k = 0; k < num_nlo; k++) {
                if (o + 4 > (int)length) { printf("decode error: NVD-B063-DynLog out of range\n"); return -1; }
                printf("[Dynamic Log Info %d]\n", k);
                *index = o;
                convert_endianess(hex_data, index, 4);
                nvd_decode_print(&asn_DEF_NVD_B063_DynLog, hex_data + o, 4);
                o += 4;
            }
            for (int g = 0; g < num_grp; g++) {
                int ncs0 = 0, e = 1;
                printf("[PDCP Group Info %d]\n", g);
                for (int k = 0; e; k++) {
                    if (o + 4 > (int)length) { printf("decode error: NVD-B063-PdcpEnt out of range\n"); return -1; }
                    uint32_t w = le32_B063(hex_data + o);
                    int cs = (w >> 1) & 1, hdr = (w >> 21) & 1;
                    e = w & 1;
                    const char *type = cs ? (hdr ? "PDCP_HEADER_INFO" : "PDCP_FRAG_TAIL_INNER_INFO")
                                          : ((ncs0++ % 2) == 0 ? "PDCP_START_INFO" : "PDCP_END_INFO");
                    printf("[Group %d]\n<NVD-B063-GroupType>\n    <group-type>%s</group-type>\n</NVD-B063-GroupType>\n", k, type);
                    *index = o;
                    convert_endianess(hex_data, index, 4);
                    nvd_decode_print(&asn_DEF_NVD_B063_PdcpEnt, hex_data + o, 4);
                    o += 4;
                }
            }
        }
    }
    *index = o;
    printf("decode over\n");
    return 0;
}

int decode_NVD_B063_v49(uint8_t *hex_data, size_t length, int *index)
{
    return decode_B063_common(hex_data, length, index, 1);
}

int decode_NVD_B063_v50(uint8_t *hex_data, size_t length, int *index)
{
    return decode_B063_common(hex_data, length, index, 0);
}
