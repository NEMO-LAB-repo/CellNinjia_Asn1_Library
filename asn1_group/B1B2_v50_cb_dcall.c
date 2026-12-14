#include <stdio.h>
#include <stdint.h>
#include "change_byte_sequence.h"
#include "LTE-ML1-Common-DC-Offset-S-H-v50.h"
#include "LTE-ML1-Common-DC-Offset-Table-Info-v50.h"
#include "LTE-ML1-Common-DC-Offset-Record-v50.h"
#include "host.h"

/* LTE ML1 Common DC Offset (0xB1B2) version 50.
 * payload = 8-byte header (same as v49) + 4-byte table info word + num-records * 12-byte record.
 * Schema: LTE_ML1_Common_DC_Offset_v50.asn1. */

#define B1B2_V50_HDR_LEN   12
#define B1B2_V50_REC_LEN   12

// bytes 0..7: version, update, band, bandwidth index (1 byte each), E-ARFCN (4 bytes)
static void convert_S_H_B1B2_v50(uint8_t *hex_data, int *index)
{
    *index += 4;
    convert_endianess(hex_data, index, 4);
}

// bytes 8..11: one 32-bit word (num records / sub fn / sfn)
static void convert_table_info_B1B2_v50(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 4);
}

// 12-byte record: entry id (4 bytes), I (int16 + 2 bytes), Q (int16 + 2 bytes)
static void convert_record_B1B2_v50(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 4);
    convert_endianess(hex_data, index, 2);
    hex_data[*index - 2] ^= 0x80;   /* signed 16 bits: two's complement -> UPER offset */
    *index += 2;
    convert_endianess(hex_data, index, 2);
    hex_data[*index - 2] ^= 0x80;   /* signed 16 bits: two's complement -> UPER offset */
    *index += 2;
}

static const char *bandwidth_text_B1B2_v50(int bw)
{
    switch (bw)
    {
    case 0: return "1.4";
    case 1: return "3";
    case 2: return "5";
    case 3: return "10";
    case 4: return "15";
    case 5: return "20";
    default: return "unknown";
    }
}

void decode_B1B2_v50(uint8_t *hex_data, size_t length, int *index)
{
    LTE_ML1_Common_DC_Offset_S_H_v50_t *t_S_H = 0;
    asn_dec_rval_t rval_S_H;
    LTE_ML1_Common_DC_Offset_Table_Info_v50_t *t_Table_Info = 0;
    asn_dec_rval_t rval_Table_Info;
    LTE_ML1_Common_DC_Offset_Record_v50_t *t_Record = 0;
    asn_dec_rval_t rval_Record;

    int start = *index;
    /* payload length from the log packet header (len, 2 bytes LE) that precedes the 12-byte header */
    int payload_len = -1;
    if (start >= 12)
        payload_len = ((hex_data[start - 11] << 8) | hex_data[start - 12]) - 12;
    if (payload_len >= 0 && payload_len < B1B2_V50_HDR_LEN) {
        printf("rval_S_H decode error (payload %d bytes, too short)\n", payload_len);
        return;
    }
    if (payload_len < 0 && (size_t)start + B1B2_V50_HDR_LEN > length) {
        printf("rval_S_H decode error (out of range)\n");
        return;
    }

    /* raw values used for the derived prints, read before the in-place byte swaps */
    int band_raw = hex_data[start + 2];
    int bw_raw = hex_data[start + 3] & 0x0F;
    uint32_t info = (uint32_t)hex_data[start + 8] | ((uint32_t)hex_data[start + 9] << 8) |
                    ((uint32_t)hex_data[start + 10] << 16) | ((uint32_t)hex_data[start + 11] << 24);
    int num_records = (int)(info >> 20);

    /*S_H*/
    int start_S_H = *index;
    convert_S_H_B1B2_v50(hex_data, index);
    int S_H_length = *index - start_S_H;

    rval_S_H = uper_decode(0, &asn_DEF_LTE_ML1_Common_DC_Offset_S_H_v50, (void **)&t_S_H, hex_data + start_S_H, S_H_length, 0, 0);
    if (rval_S_H.code != RC_OK) {
        printf("rval_S_H decode error\n");
        ASN_STRUCT_FREE(asn_DEF_LTE_ML1_Common_DC_Offset_S_H_v50, t_S_H);
        return;
    }
    xer_fprint(stdout, &asn_DEF_LTE_ML1_Common_DC_Offset_S_H_v50, t_S_H);
    ASN_STRUCT_FREE(asn_DEF_LTE_ML1_Common_DC_Offset_S_H_v50, t_S_H);
    printf("LTE band = %d\n", band_raw + 1);
    printf("Bandwidth = %s MHz\n", bandwidth_text_B1B2_v50(bw_raw));

    /*Table info*/
    int start_Table_Info = *index;
    convert_table_info_B1B2_v50(hex_data, index);
    int Table_Info_length = *index - start_Table_Info;

    rval_Table_Info = uper_decode(0, &asn_DEF_LTE_ML1_Common_DC_Offset_Table_Info_v50, (void **)&t_Table_Info, hex_data + start_Table_Info, Table_Info_length, 0, 0);
    if (rval_Table_Info.code != RC_OK) {
        printf("rval_Table_Info decode error\n");
        ASN_STRUCT_FREE(asn_DEF_LTE_ML1_Common_DC_Offset_Table_Info_v50, t_Table_Info);
        return;
    }
    xer_fprint(stdout, &asn_DEF_LTE_ML1_Common_DC_Offset_Table_Info_v50, t_Table_Info);
    ASN_STRUCT_FREE(asn_DEF_LTE_ML1_Common_DC_Offset_Table_Info_v50, t_Table_Info);
    printf("num_records=%d\n", num_records);

    int needed = B1B2_V50_HDR_LEN + num_records * B1B2_V50_REC_LEN;
    if ((payload_len >= 0 && needed != payload_len) || (payload_len < 0 && (size_t)start + needed > length)) {
        printf("rval_Record decode error (num_records %d needs %d bytes, payload has %d)\n", num_records, needed, payload_len);
        return;
    }

    printf("DC Offset Records\n");
    for (int i = 0; i < num_records; i++)
    {
        printf("[%d]\n", i);
        int entry_id = hex_data[*index];
        int start_Record = *index;
        convert_record_B1B2_v50(hex_data, index);
        int Record_length = *index - start_Record;

        rval_Record = uper_decode(0, &asn_DEF_LTE_ML1_Common_DC_Offset_Record_v50, (void **)&t_Record, hex_data + start_Record, Record_length, 0, 0);
        if (rval_Record.code != RC_OK) {
            printf("rval_Record decode error\n");
            ASN_STRUCT_FREE(asn_DEF_LTE_ML1_Common_DC_Offset_Record_v50, t_Record);
            return;
        }
        printf("entry id = 0x%02X\n", entry_id);
        xer_fprint(stdout, &asn_DEF_LTE_ML1_Common_DC_Offset_Record_v50, t_Record);
        ASN_STRUCT_FREE(asn_DEF_LTE_ML1_Common_DC_Offset_Record_v50, t_Record);
        t_Record = 0;
    }
    printf("decode_B1B2_v50 over!!!!\n");
}
