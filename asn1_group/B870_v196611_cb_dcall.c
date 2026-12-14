#include <stdio.h>
#include <stdint.h>
#include "NR5G-L2-UL-Data-PDU-v196611-S-H.h"
#include "NR5G-L2-UL-Data-PDU-v196611-LC.h"
#include "NR5G-L2-UL-Data-PDU-v196611-TTI-H.h"
#include "NR5G-L2-UL-Data-PDU-v196611-TB-H.h"
#include "NR5G-L2-UL-Data-PDU-v196611-LC-Packet-Info.h"
#include "host.h"

/*
 * Layout (all little-endian):
 *   S-H 8 bytes | num_lc x LC (32 bytes) | num_tti x { TTI header (8) | num_tb x { TB header (4) |
 *   n x { LC packet info (44) | pdu_info_count x PDU info (4) } } }
 * LC packet info bytes 24-26 / 27-31 hold the first packet PDCP / RLC header (+2 bytes),
 * bytes 32-34 / 35-39 the last packet ones, bytes 40-43 "remaining bytes last pkt" (raw 32-bit).
 */

static void b870_print_pdcp_header(const char *name, const uint8_t *h, long sn_len, long rb_type)
{
    printf("%s\n", name);
    printf("First_Byte_PDCP_Header=%d\n", h[0]);
    printf("DC_Bit_Outer=%d\n", h[0] >> 7);
    printf("PDCP_SN_Length=%ld\n", sn_len);
    printf("PDCP_RB_Type=%ld\n", rb_type);
    if (h[0] >> 7)
    {
        printf("DC_Bit=%d\n", h[0] >> 7);
        printf("SN_First_4_Bits=%d\n", h[0] & 0x0F);
        printf("SN_Next_8_Bits=%d\n", h[1]);
        printf("SN_Last_8_Bits=%d\n", h[2]);
        printf("SN_18_Bits=%d\n", ((h[0] & 0x03) << 16) | (h[1] << 8) | h[2]);
    }
    else
        printf("Extra=%d\n", (h[2] << 8) | h[1]);
}

static void b870_print_rlc_header(const char *name, const uint8_t *r, long rlc_sn_len_value)
{
    int dc = r[0] >> 7, p = (r[0] >> 6) & 1, si = (r[0] >> 4) & 3, so_present = (si >= 2);
    printf("%s\n", name);
    printf("First_Byte_RLC_Header=%d\n", r[0]);
    printf("DC_Bit_Outer=%d\n", dc);
    printf("P_Outer=%d\n", p);
    printf("SI_Outer=%d\n", si);
    printf("SO_Present=%d\n", so_present);
    if (!dc)
    {
        printf("Last_4_Bytes_Raw=%u\n", ((unsigned)r[1] << 24) | (r[2] << 16) | (r[3] << 8) | r[4]);
        return;
    }
    printf("DC=%d\nP=%d\nSI=%d\n", dc, p, si);
    if (rlc_sn_len_value >= 3)      /* 18-bit RLC SN */
    {
        printf("SN_First_2_Bits=%d\n", r[0] & 0x03);
        printf("SN_Next_8_Bits=%d\n", r[1]);
        printf("SN_Last_8_Bits=%d\n", r[2]);
        printf("SN_18_Bits=%d\n", ((r[0] & 0x03) << 16) | (r[1] << 8) | r[2]);
        if (so_present)
            printf("SO_16_Bits=%d\n", (r[3] << 8) | r[4]);
    }
    else                            /* 12-bit RLC SN */
    {
        printf("SN_First_4_Bits=%d\n", r[0] & 0x0F);
        printf("SN_Last_8_Bits=%d\n", r[1]);
        printf("SN_12_Bits=%d\n", ((r[0] & 0x0F) << 8) | r[1]);
        if (so_present)
            printf("SO_16_Bits=%d\n", (r[2] << 8) | r[3]);
    }
}

void decode_NR5G_L2_UL_Data_PDU_v196611(uint8_t *hex_data, size_t length, int *index)
{
    asn_dec_rval_t rval;
    NR5G_L2_UL_Data_PDU_v196611_S_H_t *t_S_H = 0;

    int start_S_H = *index;
    convert_endianess(hex_data, index, 4);
    *index += 4;
    rval = uper_decode(0, &asn_DEF_NR5G_L2_UL_Data_PDU_v196611_S_H, (void **)&t_S_H, hex_data + start_S_H, 8, 0, 0);
    if (rval.code != RC_OK)
    {
        printf("rval_S_H decode error\n");
        ASN_STRUCT_FREE(asn_DEF_NR5G_L2_UL_Data_PDU_v196611_S_H, t_S_H);
        return;
    }
    xer_fprint(stdout, &asn_DEF_NR5G_L2_UL_Data_PDU_v196611_S_H, t_S_H);
    int num_LC = t_S_H->num_lcid_configured;
    int num_TTI = t_S_H->num_tti;
    ASN_STRUCT_FREE(asn_DEF_NR5G_L2_UL_Data_PDU_v196611_S_H, t_S_H);

    for (int i = 0; i < num_LC; i++)
    {
        int start = *index;
        if ((size_t)(start + 32) > length) { printf("B870 LC out of range\n"); return; }
        int p = start;
        convert_endianess(hex_data, &p, 8);
        NR5G_L2_UL_Data_PDU_v196611_LC_t *t = 0;
        printf("[%d]\n", i);
        rval = uper_decode(0, &asn_DEF_NR5G_L2_UL_Data_PDU_v196611_LC, (void **)&t, hex_data + start, 32, 0, 0);
        if (rval.code != RC_OK) printf("rval_LC decode error\n");
        else xer_fprint(stdout, &asn_DEF_NR5G_L2_UL_Data_PDU_v196611_LC, t);
        ASN_STRUCT_FREE(asn_DEF_NR5G_L2_UL_Data_PDU_v196611_LC, t);
        *index = start + 32;
    }

    for (int i = 0; i < num_TTI; i++)
    {
        int start_TTI = *index;
        if ((size_t)(start_TTI + 8) > length) { printf("B870 TTI out of range\n"); return; }
        int p = start_TTI;
        convert_endianess(hex_data, &p, 8);
        NR5G_L2_UL_Data_PDU_v196611_TTI_H_t *t_TTI = 0;
        printf("[%d]\n", i);
        rval = uper_decode(0, &asn_DEF_NR5G_L2_UL_Data_PDU_v196611_TTI_H, (void **)&t_TTI, hex_data + start_TTI, 8, 0, 0);
        if (rval.code != RC_OK)
        {
            printf("rval_TTI_H decode error\n");
            ASN_STRUCT_FREE(asn_DEF_NR5G_L2_UL_Data_PDU_v196611_TTI_H, t_TTI);
            return;
        }
        xer_fprint(stdout, &asn_DEF_NR5G_L2_UL_Data_PDU_v196611_TTI_H, t_TTI);
        int num_TB = t_TTI->num_tb;
        ASN_STRUCT_FREE(asn_DEF_NR5G_L2_UL_Data_PDU_v196611_TTI_H, t_TTI);
        *index = start_TTI + 8;

        for (int j = 0; j < num_TB; j++)
        {
            int start_TB = *index;
            if ((size_t)(start_TB + 4) > length) { printf("B870 TB out of range\n"); return; }
            p = start_TB;
            convert_endianess(hex_data, &p, 4);
            NR5G_L2_UL_Data_PDU_v196611_TB_H_t *t_TB = 0;
            printf("    [%d]\n", j);
            rval = uper_decode(0, &asn_DEF_NR5G_L2_UL_Data_PDU_v196611_TB_H, (void **)&t_TB, hex_data + start_TB, 4, 0, 0);
            if (rval.code != RC_OK)
            {
                printf("rval_TB_H decode error\n");
                ASN_STRUCT_FREE(asn_DEF_NR5G_L2_UL_Data_PDU_v196611_TB_H, t_TB);
                return;
            }
            xer_fprint(stdout, &asn_DEF_NR5G_L2_UL_Data_PDU_v196611_TB_H, t_TB);
            int num_LP = t_TB->num_lc_packet_info_entries;
            ASN_STRUCT_FREE(asn_DEF_NR5G_L2_UL_Data_PDU_v196611_TB_H, t_TB);
            *index = start_TB + 4;

            for (int k = 0; k < num_LP; k++)
            {
                int start_LP = *index;
                if ((size_t)(start_LP + 44) > length) { printf("B870 LC packet info out of range\n"); return; }
                int pdu_info_count = hex_data[start_LP + 2] & 0x0F;   /* read before conversion */
                p = start_LP;
                convert_endianess(hex_data, &p, 8);
                convert_endianess(hex_data, &p, 8);
                NR5G_L2_UL_Data_PDU_v196611_LC_Packet_Info_t *t_LP = 0;
                printf("        [%d]\n", k);
                rval = uper_decode(0, &asn_DEF_NR5G_L2_UL_Data_PDU_v196611_LC_Packet_Info, (void **)&t_LP, hex_data + start_LP, 16, 0, 0);
                if (rval.code != RC_OK)
                    printf("rval_LC_Packet_Info decode error\n");
                else
                {
                    xer_fprint(stdout, &asn_DEF_NR5G_L2_UL_Data_PDU_v196611_LC_Packet_Info, t_LP);
                    /* bytes 8-11 also read as a PDCP COUNT (guess: SN = low 18 bits, HFN = rest) */
                    uint32_t count = ((uint32_t)hex_data[start_LP + 12] << 24) | (hex_data[start_LP + 13] << 16) | (hex_data[start_LP + 14] << 8) | hex_data[start_LP + 15];
                    printf("PDCP_Start_Count\n");
                    if (t_LP->rlc_tx_type != 4) printf("SN=%u\n", count & 0x3FFFF);   /* not printed for RLC TX type 4 (seen in the text output) */
                    printf("HFN=%u\n", count >> 18);
                    const uint8_t *h = hex_data + start_LP + 24;
                    b870_print_pdcp_header("First_Pkt_PDCP_Header", h, t_LP->pdcp_sn_length, t_LP->rb_type);
                    b870_print_rlc_header("First_Pkt_RLC_Header", h + 3, t_LP->rlc_sn_length_value);
                    b870_print_pdcp_header("Last_Pkt_PDCP_Header", h + 8, t_LP->pdcp_sn_length, t_LP->rb_type);
                    b870_print_rlc_header("Last_Pkt_RLC_Header", h + 11, t_LP->rlc_sn_length_value);
                    const uint8_t *rb = hex_data + start_LP + 40;
                    printf("Remaining_Bytes_Last_Pkt=%u\n", (uint32_t)rb[0] | (rb[1] << 8) | (rb[2] << 16) | ((uint32_t)rb[3] << 24));
                }
                ASN_STRUCT_FREE(asn_DEF_NR5G_L2_UL_Data_PDU_v196611_LC_Packet_Info, t_LP);
                *index = start_LP + 44 + 4 * pdu_info_count;
            }
        }
    }
    printf("decode NR5G_L2_UL_Data_PDU_v196611 finished\n");
}
