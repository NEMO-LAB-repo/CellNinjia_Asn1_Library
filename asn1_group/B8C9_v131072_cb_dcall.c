#include <stdio.h>
#include <stdint.h>
#include "NR5G-LL1-FW-RX-Control-AGC-v131072-S-H.h"
#include "NR5G-LL1-FW-RX-Control-AGC-v131072-AGC-Record.h"
#include "NR5G-LL1-FW-RX-Control-AGC-v131072-Sub6.h"
#include "host.h"

void convert_S_H_B8C9_v131072(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 4);
    *index += 8;
}

/*
 * Record layout (after the 4-byte code/length header), all little-endian:
 *   word 1: bits 0-3 variant id, bits 4-7 version
 *   word 2: bits 0-2 log2 slot to unit slot, 3-9 fractional unit slot, 10-19 SFN,
 *           20-23 carrier index, 24-30 log size, 31 mode
 *   word 3: bits 28-31 Rx bit0..bit3
 *   then N x 32-byte AGC RX Sub6 entries, N = (length - 16) / 32
 *   entry: bits 0-3 current LNA gain state, bits 28-43 inband RSSI (signed, Q7 dB)
 */
void decode_NR5G_LL1_FW_RX_Control_AGC_v131072(uint8_t *hex_data, size_t length, int *index)
{
    NR5G_LL1_FW_RX_Control_AGC_v131072_S_H_t *t_S_H = 0;
    asn_dec_rval_t rval;

    int start_S_H = *index;
    convert_S_H_B8C9_v131072(hex_data, index);
    rval = uper_decode(0, &asn_DEF_NR5G_LL1_FW_RX_Control_AGC_v131072_S_H, (void **)&t_S_H, hex_data + start_S_H, *index - start_S_H, 0, 0);
    if (rval.code != RC_OK)
    {
        printf("rval_S_H decode error\n");
        return;
    }
    xer_fprint(stdout, &asn_DEF_NR5G_LL1_FW_RX_Control_AGC_v131072_S_H, t_S_H);
    ASN_STRUCT_FREE(asn_DEF_NR5G_LL1_FW_RX_Control_AGC_v131072_S_H, t_S_H);

    while ((size_t)(*index + 4) <= length)
    {
        int start_record = *index;
        int code_cur = hex_data[start_record];
        int length_cur = (hex_data[start_record + 1] | (hex_data[start_record + 2] << 8)) & 0xFFF; // 12-bit length

        if (code_cur == 0xFC)
        {
            printf("Code: FULL_PKT\n");
            printf("Length: %d\n", length_cur);
            *index += 4;
            continue;
        }
        if (length_cur < 4 || (size_t)(start_record + length_cur) > length)
        {
            printf("Unknown code: %02X\n", code_cur);
            return;
        }
        if (code_cur == 0xFD)
        {
            printf("Code: DISCARD_PKT\n");
            printf("Length: %d\n", length_cur);
            *index += length_cur;
        }
        else if (code_cur == 0xFE)
        {
            printf("Code: PAD_PKT\n");
            printf("Length: %d\n", length_cur);
            *index += length_cur;
        }
        else if (code_cur == 0x04 && length_cur >= 16)
        {
            printf("Code: AGC\n");
            printf("Length: %d\n", length_cur);

            int start_rec = start_record + 4;
            int p = start_rec;
            convert_endianess(hex_data, &p, 4);
            convert_endianess(hex_data, &p, 4);
            convert_endianess(hex_data, &p, 4);
            NR5G_LL1_FW_RX_Control_AGC_v131072_AGC_Record_t *t_rec = 0;
            rval = uper_decode(0, &asn_DEF_NR5G_LL1_FW_RX_Control_AGC_v131072_AGC_Record, (void **)&t_rec, hex_data + start_rec, 12, 0, 0);
            if (rval.code != RC_OK)
                printf("rval_AGC_Record decode error\n");
            else
                xer_fprint(stdout, &asn_DEF_NR5G_LL1_FW_RX_Control_AGC_v131072_AGC_Record, t_rec);
            ASN_STRUCT_FREE(asn_DEF_NR5G_LL1_FW_RX_Control_AGC_v131072_AGC_Record, t_rec);

            int n_sub6 = (length_cur - 16) / 32;
            for (int k = 0; k < n_sub6; k++)
            {
                int start_e = start_record + 16 + 32 * k;
                int q = start_e;
                convert_endianess(hex_data, &q, 8);
                NR5G_LL1_FW_RX_Control_AGC_v131072_Sub6_t *t_e = 0;
                rval = uper_decode(0, &asn_DEF_NR5G_LL1_FW_RX_Control_AGC_v131072_Sub6, (void **)&t_e, hex_data + start_e, 8, 0, 0);
                if (rval.code != RC_OK)
                {
                    printf("rval_Sub6 decode error\n");
                    ASN_STRUCT_FREE(asn_DEF_NR5G_LL1_FW_RX_Control_AGC_v131072_Sub6, t_e);
                    continue;
                }
                printf("AGC_RX_Sub6[%d]\n", k);
                xer_fprint(stdout, &asn_DEF_NR5G_LL1_FW_RX_Control_AGC_v131072_Sub6, t_e);
                int16_t raw = (int16_t)(t_e->inband_rssi_raw);
                printf("Inband_RSSI=%.3f\n", raw / 128.0);
                ASN_STRUCT_FREE(asn_DEF_NR5G_LL1_FW_RX_Control_AGC_v131072_Sub6, t_e);
            }
            *index += length_cur;
        }
        else
        {
            printf("Unknown code: %02X\n", code_cur);
            return;
        }
    }
    printf("decode NR5G_LL1_FW_RX_Control_AGC_v131072 done\n");
}
