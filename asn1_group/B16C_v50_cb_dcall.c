#include <stdio.h>
#include <stdint.h>
#include "change_byte_sequence.h"
#include "DCIReport-v50.h"
#include "RecordHeader-v50.h"
#include "DCIUL-v50.h"
#include "DCIDL-v50.h"
#include "host.h"

/* LTE ML1 DCI Information Report (0xB16C) version 50.
 * Packet structure, header, record header and UL grant are the v49 layout (decode_B16C).
 * The 8-byte DL grant changed (see LTE_ML1_DCI_Information_Report_v50.asn1): from bit 7 of the first word on,
 * every v49 field moved up one bit (Num ACK/NAK bits 8..9, TPC 10..11, N CCE 17..24), and the RNTI type
 * (bits 27..30) and aggregation level (bits 32..33) are now filled in.
 * `length` is the end offset of this packet in hex_data (host.c passes index + msg_len - 12); every chunk is
 * bounds-checked against it, and a decode error ends this packet only. */

static void convert_S_H_B16C_v50(uint8_t *hex_data, int *index)
{
    *index += 1;
    convert_endianess(hex_data, index, 2);
    *index += 1;
}

static void convert_R_H_B16C_v50(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 4);
}

static void convert_UL_B16C_v50(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
    *index += 1;
    convert_endianess(hex_data, index, 2);
    *index += 1;
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
    *index += 4;
}

static void convert_DL_B16C_v50(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 4);
}

void decode_B16C_v50(uint8_t *hex_data, size_t length, int *index)
{
    DCIReport_v50_t *t = 0;
    RecordHeader_v50_t *t1 = 0;
    DCIUL_v50_t *t2 = 0;
    DCIDL_v50_t *t3 = 0;
    asn_dec_rval_t rval;

    /* S_H */
    int start_S_H = *index;
    if ((size_t)(start_S_H + 4) > length) { printf("rval_S_H decode error\n"); return; }
    printf("start_S_H=%d\n", start_S_H);
    convert_S_H_B16C_v50(hex_data, index);
    int S_H_length = *index - start_S_H;
    printf("S_H_length=%d\n", S_H_length);
    printf("Converted Hex Data: ");
    print_hex(hex_data, start_S_H, start_S_H + S_H_length);

    rval = uper_decode(0, &asn_DEF_DCIReport_v50, (void **)&t, hex_data + start_S_H, S_H_length, 0, 0);
    if (rval.code != RC_OK) {
        printf("rval_S_H decode error\n");
        ASN_STRUCT_FREE(asn_DEF_DCIReport_v50, t);
        return;
    }
    xer_fprint(stdout, &asn_DEF_DCIReport_v50, t);
    int num_of_records = (int)t->dcireport_S_H.numinfometaheader.number_of_records;
    ASN_STRUCT_FREE(asn_DEF_DCIReport_v50, t);
    printf("num of records=%d\n", num_of_records);

    for (int i = 0; i < num_of_records; i++)
    {
        /* R_H */
        int temp_start_R_H = *index;
        if ((size_t)(temp_start_R_H + 4) > length) { printf("rval_R_H decode error\n"); return; }
        convert_R_H_B16C_v50(hex_data, index);
        int R_H_length = *index - temp_start_R_H;
        t1 = 0;
        rval = uper_decode(0, &asn_DEF_RecordHeader_v50, (void **)&t1, hex_data + temp_start_R_H, R_H_length, 0, 0);
        if (rval.code != RC_OK) {
            printf("rval_R_H decode error\n");
            ASN_STRUCT_FREE(asn_DEF_RecordHeader_v50, t1);
            return;
        }
        xer_fprint(stdout, &asn_DEF_RecordHeader_v50, t1);
        int num_of_dl = (int)t1->numdlgrant;
        int num_of_ul = (int)t1->numulgrant;
        ASN_STRUCT_FREE(asn_DEF_RecordHeader_v50, t1);
        printf("NUM OF DL=%d\n", num_of_dl);
        printf("num of Ul=%d\n", num_of_ul);

        /* UL grants, 16 bytes each */
        for (int j = 0; j < num_of_ul; j++)
        {
            int temp_start_UL = *index;
            if ((size_t)(temp_start_UL + 16) > length) { printf("rval_UL decode error\n"); return; }
            convert_UL_B16C_v50(hex_data, index);
            int U_L_length = *index - temp_start_UL;
            t2 = 0;
            rval = uper_decode(0, &asn_DEF_DCIUL_v50, (void **)&t2, hex_data + temp_start_UL, U_L_length, 0, 0);
            if (rval.code != RC_OK) {
                printf("rval_UL decode error\n");
                ASN_STRUCT_FREE(asn_DEF_DCIUL_v50, t2);
                return;
            }
            xer_fprint(stdout, &asn_DEF_DCIUL_v50, t2);
            ASN_STRUCT_FREE(asn_DEF_DCIUL_v50, t2);
        }

        /* DL grants, 8 bytes each */
        for (int j = 0; j < num_of_dl; j++)
        {
            int temp_start_DL = *index;
            if ((size_t)(temp_start_DL + 8) > length) { printf("rval_DL decode error\n"); return; }
            convert_DL_B16C_v50(hex_data, index);
            int D_L_length = *index - temp_start_DL;
            t3 = 0;
            rval = uper_decode(0, &asn_DEF_DCIDL_v50, (void **)&t3, hex_data + temp_start_DL, D_L_length, 0, 0);
            if (rval.code != RC_OK) {
                printf("rval_DL decode error\n");
                ASN_STRUCT_FREE(asn_DEF_DCIDL_v50, t3);
                return;
            }
            xer_fprint(stdout, &asn_DEF_DCIDL_v50, t3);
            printf("aggregation level (CCEs)=%d\n", 1 << (int)t3->aggregationlevel);
            ASN_STRUCT_FREE(asn_DEF_DCIDL_v50, t3);
        }
    }
    printf("decode_B16C over!!!!\n");
    printf("index=%d\n", *index);
}
