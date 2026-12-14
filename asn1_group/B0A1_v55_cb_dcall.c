#include <stdio.h>
#include <stdint.h>
#include "change_byte_sequence.h"
#include "LTE-PDCP-DL-Data-PDU-Specific-Header-v55.h"
#include "LTE-PDCP-DL-Data-PDU-Pdcp-State-v55.h"
#include "LTE-PDCP-DL-Data-PDU-Meta-Log-Buffer-v55.h"
#include "host.h"

/* LTE PDCP DL Data PDU (0xB0A1) version 55.
 * v55 vs v53: the header has a new 2-byte payload length (12 bytes instead of 10), the PDCP state COUNTs are read as
 * 32-bit, and each meta log buffer entry is 40 bytes instead of 39 (one padding byte before Start Count, number of IP
 * packets moved to bytes 34..35).  Schema: LTE_PDCP_DL_Data_PDU_v55.asn1. */

#define B0A1_V55_HDR_LEN    12
#define B0A1_V55_STATE_LEN  16
#define B0A1_V55_META_LEN   40

// specific header
static void convert_S_H_B0A1_v55(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 1);
    convert_endianess(hex_data, index, 3);
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
}

// PDCP State
static void convert_pdcp_state_B0A1_v55(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 1);
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 1);
    convert_endianess(hex_data, index, 4);
    convert_endianess(hex_data, index, 4);
    convert_endianess(hex_data, index, 4);
}

//meta log buffer
static void convert_meta_log_buffer_B0A1_v55(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 2);   // sub fn
    convert_endianess(hex_data, index, 2);   // sfn
    convert_endianess(hex_data, index, 4);   // rx timetick raw
    convert_endianess(hex_data, index, 4);   // skip5
    convert_endianess(hex_data, index, 1);   // unknown0
    convert_endianess(hex_data, index, 1);   // rb cfg index
    convert_endianess(hex_data, index, 1);   // key index
    convert_endianess(hex_data, index, 1);   // rlc path
    convert_endianess(hex_data, index, 1);   // route status
    convert_endianess(hex_data, index, 1);   // ip packet header[0]
    convert_endianess(hex_data, index, 1);   // ip packet header[1]
    convert_endianess(hex_data, index, 1);   // reserved0
    convert_endianess(hex_data, index, 4);   // start count
    convert_endianess(hex_data, index, 4);   // end count
    convert_endianess(hex_data, index, 4);   // rlc end sn
    convert_endianess(hex_data, index, 2);   // reserved1
    convert_endianess(hex_data, index, 2);   // number ip pkts
    convert_endianess(hex_data, index, 4);   // number ip bytes
}

void decode_B0A1_v55(uint8_t *hex_data, size_t length, int *index)
{
    LTE_PDCP_DL_Data_PDU_Specific_Header_v55_t *t_S_H = 0;
    asn_dec_rval_t rval_S_H;
    LTE_PDCP_DL_Data_PDU_Pdcp_State_v55_t *t_pdcp_State = 0;
    asn_dec_rval_t rval_Pdcp_State;
    LTE_PDCP_DL_Data_PDU_Meta_Log_Buffer_v55_t *t_meta_log_buffer = 0;
    asn_dec_rval_t rval_Meta_Log_Buffer;

    int start = *index;
    /* payload length from the log packet header (len, 2 bytes LE) that precedes the 12-byte header */
    int payload_len = -1;
    if (start >= 12)
        payload_len = ((hex_data[start - 11] << 8) | hex_data[start - 12]) - 12;
    if ((payload_len >= 0 && payload_len < B0A1_V55_HDR_LEN) ||
        (payload_len < 0 && (size_t)start + B0A1_V55_HDR_LEN > length)) {
        printf("rval_S_H decode error (packet too short)\n");
        return;
    }

    /* counts, read before the in-place byte swaps */
    int num_of_Meta = hex_data[start + 4] | (hex_data[start + 5] << 8);
    int num_of_RB = hex_data[start + 6] | (hex_data[start + 7] << 8);
    int body_len = hex_data[start + 10] | (hex_data[start + 11] << 8);

    /*S_H*/
    int start_S_H = *index;
    convert_S_H_B0A1_v55(hex_data, index);
    int S_H_length = *index - start_S_H;

    rval_S_H = uper_decode(0, &asn_DEF_LTE_PDCP_DL_Data_PDU_Specific_Header_v55, (void **)&t_S_H, hex_data + start_S_H, S_H_length, 0, 0);
    if (rval_S_H.code != RC_OK) {
        printf("rval_S_H decode error\n");
        ASN_STRUCT_FREE(asn_DEF_LTE_PDCP_DL_Data_PDU_Specific_Header_v55, t_S_H);
        return;
    }
    xer_fprint(stdout, &asn_DEF_LTE_PDCP_DL_Data_PDU_Specific_Header_v55, t_S_H);
    ASN_STRUCT_FREE(asn_DEF_LTE_PDCP_DL_Data_PDU_Specific_Header_v55, t_S_H);

    printf("num of meta=%d\n", num_of_Meta);
    printf("num_of_RB=%d\n", num_of_RB);

    /* the record counts must fill exactly the payload length given in the header (and the log packet) */
    int needed = num_of_RB * B0A1_V55_STATE_LEN + num_of_Meta * B0A1_V55_META_LEN;
    if (needed != body_len || (payload_len >= 0 && B0A1_V55_HDR_LEN + needed != payload_len) ||
        (payload_len < 0 && (size_t)start + B0A1_V55_HDR_LEN + needed > length)) {
        printf("rval_Pdcp_State decode error (%d RB + %d meta need %d bytes, header says %d, packet has %d)\n",
               num_of_RB, num_of_Meta, needed, body_len, payload_len - B0A1_V55_HDR_LEN);
        return;
    }

    printf("PDCP State\n");
    for (int i = 0; i < num_of_RB; i++)
    {
        printf("[%d]\n", i);
        int start_Pdcp = *index;
        convert_pdcp_state_B0A1_v55(hex_data, index);
        int Pdcp_length = *index - start_Pdcp;

        rval_Pdcp_State = uper_decode(0, &asn_DEF_LTE_PDCP_DL_Data_PDU_Pdcp_State_v55, (void **)&t_pdcp_State, hex_data + start_Pdcp, Pdcp_length, 0, 0);
        if (rval_Pdcp_State.code != RC_OK) {
            printf("rval_Pdcp_State decode error\n");
            ASN_STRUCT_FREE(asn_DEF_LTE_PDCP_DL_Data_PDU_Pdcp_State_v55, t_pdcp_State);
            return;
        }
        xer_fprint(stdout, &asn_DEF_LTE_PDCP_DL_Data_PDU_Pdcp_State_v55, t_pdcp_State);
        ASN_STRUCT_FREE(asn_DEF_LTE_PDCP_DL_Data_PDU_Pdcp_State_v55, t_pdcp_State);
        t_pdcp_State = 0;
    }

    printf("Meta Log Buffer\n");
    for (int i = 0; i < num_of_Meta; i++)
    {
        printf("[%d]\n", i);
        int start_Meta = *index;
        convert_meta_log_buffer_B0A1_v55(hex_data, index);
        int Meta_length = *index - start_Meta;

        rval_Meta_Log_Buffer = uper_decode(0, &asn_DEF_LTE_PDCP_DL_Data_PDU_Meta_Log_Buffer_v55, (void **)&t_meta_log_buffer, hex_data + start_Meta, Meta_length, 0, 0);
        if (rval_Meta_Log_Buffer.code != RC_OK) {
            printf("rval_Meta_Log_Buffer decode error\n");
            ASN_STRUCT_FREE(asn_DEF_LTE_PDCP_DL_Data_PDU_Meta_Log_Buffer_v55, t_meta_log_buffer);
            return;
        }
        xer_fprint(stdout, &asn_DEF_LTE_PDCP_DL_Data_PDU_Meta_Log_Buffer_v55, t_meta_log_buffer);
        ASN_STRUCT_FREE(asn_DEF_LTE_PDCP_DL_Data_PDU_Meta_Log_Buffer_v55, t_meta_log_buffer);
        t_meta_log_buffer = 0;
    }
    printf("decode_B0A1_v55 over!!!!\n");
}
