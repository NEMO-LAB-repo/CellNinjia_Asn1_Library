#include <stdio.h>
#include <stdint.h>
#include "change_byte_sequence.h"
#include "LTE-ML1-PDSCH-Stat-Indication-S-H-v50.h"
#include "LTE-ML1-PDSCH-Stat-Indication-R-H-v50.h"
#include "LTE-ML1-PDSCH-Stat-Indication-TB-v50.h"
#include "LTE-ML1-PDSCH-Stat-Indication-R-T-v50.h"
#include "host.h"

/* 0xB173 LTE ML1 PDSCH Stat Indication, version 50.
 * Payload: 4-byte header (version, number of records, 2 bytes 0) + number_of_records x 40-byte record.
 * Record: 12-byte record header, 2 x 12-byte TB slot (slot 1 is all zero when only one TB), 4-byte tail.
 * Differences against v48 (decode_B173), record header only:
 *   v48: byte 2 number of RBs, byte 3 layers, byte 4 number of TBs, byte 5 bits 0-1 serving cell index
 *   v50: byte 2 layers, byte 3 number of TBs, byte 4 serving cell index (0..3 seen), byte 5 always 0;
 *        the record-level number of RBs no longer exists (each TB still carries its own number of RBs).
 * TB slot and record tail are unchanged from v48. */

#define B173_V50_HDR_LEN 4
#define B173_V50_REC_LEN 40

static void convert_S_H_B173_v50(uint8_t *hex_data, int *index)
{
    *index+=4;
}

static void convert_R_H_B173_v50(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 2);
    *index+=10;
}

static void convert_TB_B173_v50(uint8_t *hex_data, int *index)
{
    *index+=4;
    convert_endianess(hex_data, index, 2);
    *index+=6;
}

static void convert_R_T_B173_v50(uint8_t *hex_data, int *index)
{
    *index+=4;
}

/* Payload length from the log header that precedes the payload (len(2) | logcode(2) | timestamp(8) | payload),
 * used only if the log code found there is the expected one; otherwise -1 (no length check, as in decode_B173). */
static int payload_length_B173_v50(const uint8_t *hex_data, int payload_start, uint16_t logcode)
{
    if (payload_start < 12)
        return -1;
    int msg_len = hex_data[payload_start - 12] | (hex_data[payload_start - 11] << 8);
    int code = hex_data[payload_start - 10] | (hex_data[payload_start - 9] << 8);
    if (code != logcode || msg_len < 12 + B173_V50_HDR_LEN)
        return -1;
    return msg_len - 12;
}

void decode_B173_v50(uint8_t *hex_data, size_t length, int *index, uint64_t time_in_us_total, uint16_t logcode)
{
    LTE_ML1_PDSCH_Stat_Indication_S_H_v50_t *t_S_H=0;
    asn_dec_rval_t rval_S_H;
    LTE_ML1_PDSCH_Stat_Indication_R_H_v50_t *t_R_H=0;
    asn_dec_rval_t rval_R_H;
    LTE_ML1_PDSCH_Stat_Indication_TB_v50_t *t_TB=0;
    asn_dec_rval_t rval_TB;
    LTE_ML1_PDSCH_Stat_Indication_R_T_v50_t *t_R_T=0;
    asn_dec_rval_t rval_R_T;
    (void)length; (void)time_in_us_total;

    /*S_H*/
    int start_S_H = *index;
    int payload_len = payload_length_B173_v50(hex_data, start_S_H, logcode);
    convert_S_H_B173_v50(hex_data, index);
    int S_H_length = *index - start_S_H;

    rval_S_H = uper_decode(0, &asn_DEF_LTE_ML1_PDSCH_Stat_Indication_S_H_v50, (void **)&t_S_H, hex_data+start_S_H, S_H_length, 0, 0);
    if(rval_S_H.code != RC_OK) {
      printf("rval_S_H decode error\n");
      ASN_STRUCT_FREE(asn_DEF_LTE_ML1_PDSCH_Stat_Indication_S_H_v50, t_S_H);
      return;
    }
    xer_fprint(stdout, &asn_DEF_LTE_ML1_PDSCH_Stat_Indication_S_H_v50, t_S_H);
    ASN_STRUCT_FREE(asn_DEF_LTE_ML1_PDSCH_Stat_Indication_S_H_v50, t_S_H);

    int num_of_record = (hex_data[start_S_H+1]);
    printf("num_of_record=%d\n",num_of_record);
    if (payload_len >= 0 && B173_V50_HDR_LEN + num_of_record * B173_V50_REC_LEN > payload_len)
    {
        int fit = (payload_len - B173_V50_HDR_LEN) / B173_V50_REC_LEN;
        printf("rval_R_H decode error: %d records do not fit in %d payload bytes, decoding %d\n", num_of_record, payload_len, fit);
        num_of_record = fit;
    }

    for(int i=0;i<num_of_record;i++)
    {
        int start_record = *index;
        convert_R_H_B173_v50(hex_data, index);
        int R_H_Length = *index-start_record;

        rval_R_H = uper_decode(0, &asn_DEF_LTE_ML1_PDSCH_Stat_Indication_R_H_v50, (void **)&t_R_H, hex_data+start_record, R_H_Length, 0, 0);
        if(rval_R_H.code != RC_OK) {
            printf("rval_R_H decode error\n");
            ASN_STRUCT_FREE(asn_DEF_LTE_ML1_PDSCH_Stat_Indication_R_H_v50, t_R_H);
            return;
        }
        xer_fprint(stdout, &asn_DEF_LTE_ML1_PDSCH_Stat_Indication_R_H_v50, t_R_H);
        ASN_STRUCT_FREE(asn_DEF_LTE_ML1_PDSCH_Stat_Indication_R_H_v50, t_R_H);
        t_R_H = 0;

        int number_of_TB = (hex_data[start_record+3]);
        printf("number_of_TB=%d\n",number_of_TB);

        /* two TB slots are always present; only the first number_of_TB are filled */
        for(int j=0;j<2;j++)
        {
            int start_TB = *index;
            convert_TB_B173_v50(hex_data, index);
            int TB_Length = *index-start_TB;
            if(j >= number_of_TB)
                continue;
            printf("[%d] TB\n",j);

            rval_TB = uper_decode(0, &asn_DEF_LTE_ML1_PDSCH_Stat_Indication_TB_v50, (void **)&t_TB, hex_data+start_TB, TB_Length, 0, 0);
            if(rval_TB.code != RC_OK) {
                printf("rval_TB decode error\n");
                ASN_STRUCT_FREE(asn_DEF_LTE_ML1_PDSCH_Stat_Indication_TB_v50, t_TB);
                return;
            }
            xer_fprint(stdout, &asn_DEF_LTE_ML1_PDSCH_Stat_Indication_TB_v50, t_TB);
            ASN_STRUCT_FREE(asn_DEF_LTE_ML1_PDSCH_Stat_Indication_TB_v50, t_TB);
            t_TB = 0;
        }

        int start_record_tail = *index;
        convert_R_T_B173_v50(hex_data, index);
        int R_T_Length = *index-start_record_tail;

        rval_R_T = uper_decode(0, &asn_DEF_LTE_ML1_PDSCH_Stat_Indication_R_T_v50, (void **)&t_R_T, hex_data+start_record_tail, R_T_Length, 0, 0);
        if(rval_R_T.code != RC_OK) {
            printf("rval_R_T decode error\n");
            ASN_STRUCT_FREE(asn_DEF_LTE_ML1_PDSCH_Stat_Indication_R_T_v50, t_R_T);
            return;
        }
        xer_fprint(stdout, &asn_DEF_LTE_ML1_PDSCH_Stat_Indication_R_T_v50, t_R_T);
        ASN_STRUCT_FREE(asn_DEF_LTE_ML1_PDSCH_Stat_Indication_R_T_v50, t_R_T);
        t_R_T = 0;
    }

    printf("decode_B173 over!!!!\n");
}
