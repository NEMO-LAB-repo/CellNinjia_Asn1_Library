#include <stdio.h>
#include <stdint.h>
#include "change_byte_sequence.h"
#include "LTE-ML1-GM-TX-Report-S-H-v51.h"
#include "LTE-ML1-GM-TX-Report-R-H-v51.h"
#include "LTE-ML1-GM-TX-Report-R-H-Exd-v51.h"
#include "LTE-ML1-GM-TX-Report-R-H-PUCCH-v51.h"
#include "LTE-ML1-GM-TX-Report-R-H-PUSCH-v51.h"
#include "host.h"

/* 0xB16D LTE ML1 GM TX Report, version 51.
 * Layout vs v49 (B16D_cb_dcall.c):
 *  - header bytes 1..2 are a little-endian 16-bit word: duplex mode bits 1..0, UL/DL cfg bits 5..2,
 *    new field of unknown meaning bits 15..6 (v49 read duplex mode from byte 1 bits 7..6);
 *  - each record is 8 bytes longer: 8 new bytes follow the old 24-byte PUSCH/PUCCH block
 *    (record = 56 bytes with the 14-byte ACK/NAK mask, 44 bytes with the 2-byte mask).
 * Everything else is unchanged. */

#define B16D_V51_HDR_LEN        4
#define B16D_V51_R_H_LEN        8
#define B16D_V51_R_H_EXD_LEN    2
#define B16D_V51_CH_LEN         32   /* 24 bytes as in v49 + 8 new bytes */

void convert_S_H_B16D_v51(uint8_t *hex_data, int *index)
{
    //0 version
    *index+=1;
    //1 2 : one little-endian 16-bit word
    convert_endianess(hex_data, index, 2);
    //3 number of records
    *index+=1;
}

void convert_R_H_B16D_v51(uint8_t *hex_data, int *index)
{
    *index+=4;
    //5 6 7
    convert_endianess(hex_data, index, 3);
    //8
    *index+=1;
}

void convert_R_H_Exd_B16D_v51(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 2);
}

void convert_PUSCH_B16D_v51(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 4);
    convert_endianess(hex_data, index, 4);
    convert_endianess(hex_data, index, 4);
    *index+=2;
    convert_endianess(hex_data, index, 2);
    *index+=4;
    convert_endianess(hex_data, index, 2);
    *index+=2;
    //new in v51: 8 bytes, kept raw
    *index+=8;
}
void convert_PUCCH_B16D_v51(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 4);
    convert_endianess(hex_data, index, 4);
    convert_endianess(hex_data, index, 4);
    *index+=2;
    convert_endianess(hex_data, index, 2);
    *index+=4;
    convert_endianess(hex_data, index, 2);
    *index+=2;
    //new in v51: 8 bytes, kept raw
    *index+=8;
}

void decode_B16D_v51(uint8_t *hex_data, size_t length, int *index)
{
    LTE_ML1_GM_TX_Report_S_H_v51_t  *t_S_H = 0;
    asn_dec_rval_t rval_S_H;
    LTE_ML1_GM_TX_Report_R_H_v51_t  *t_R_H = 0;
    asn_dec_rval_t rval_R_H;
    LTE_ML1_GM_TX_Report_R_H_Exd_v51_t  *t_R_H_Exd = 0;
    asn_dec_rval_t rval_R_H_Exd;
    LTE_ML1_GM_TX_Report_R_H_PUSCH_v51_t  *t_R_H_PUSCH = 0;
    asn_dec_rval_t rval_R_H_PUSCH;
    LTE_ML1_GM_TX_Report_R_H_PUCCH_v51_t  *t_R_H_PUCCH = 0;
    asn_dec_rval_t rval_R_H_PUCCH;

    if((size_t)*index + B16D_V51_HDR_LEN > length) {
        printf("rval_S_H decode error\n");
        return;
    }

    /*S_H*/
    int start_S_H = *index;
    convert_S_H_B16D_v51(hex_data, index);
    int S_H_length = *index - start_S_H;

    rval_S_H = uper_decode(0, &asn_DEF_LTE_ML1_GM_TX_Report_S_H_v51, (void **)&t_S_H, hex_data+start_S_H, S_H_length, 0, 0);
    if(rval_S_H.code != RC_OK) {
      printf("rval_S_H decode error\n");
      ASN_STRUCT_FREE(asn_DEF_LTE_ML1_GM_TX_Report_S_H_v51, t_S_H);
      return;
    }
    xer_fprint(stdout, &asn_DEF_LTE_ML1_GM_TX_Report_S_H_v51, t_S_H);
    ASN_STRUCT_FREE(asn_DEF_LTE_ML1_GM_TX_Report_S_H_v51, t_S_H);

    //num of records
    int num_of_records=hex_data[start_S_H+3];
    printf("num_of_records=%d\n",num_of_records);

    /*Record*/
    for(int i=0;i<num_of_records;i++)
    {
        printf("\n[%d] Records\n",i);
        if((size_t)*index + B16D_V51_R_H_LEN > length) {
            printf("rval_R_H decode error\n");
            return;
        }
        /*R-H*/
        int start_R_H = *index;
        convert_R_H_B16D_v51(hex_data, index);
        int R_H_length = *index - start_R_H;

        t_R_H = 0;
        rval_R_H = uper_decode(0, &asn_DEF_LTE_ML1_GM_TX_Report_R_H_v51, (void **)&t_R_H, hex_data+start_R_H, R_H_length, 0, 0);
        if(rval_R_H.code != RC_OK) {
            printf("rval_R_H decode error\n");
            ASN_STRUCT_FREE(asn_DEF_LTE_ML1_GM_TX_Report_R_H_v51, t_R_H);
            return;
        }
        xer_fprint(stdout, &asn_DEF_LTE_ML1_GM_TX_Report_R_H_v51, t_R_H);
        ASN_STRUCT_FREE(asn_DEF_LTE_ML1_GM_TX_Report_R_H_v51, t_R_H);

        //ack/nak to send mask: 14 bytes when CA mode is enabled (record byte 7 bit 1), else 2 bytes
        int mask_len=hex_data[start_R_H+7]&0x02;
        printf("mask_len=%d\n",mask_len);
        int mask_bytes = (mask_len==2) ? 14 : 2;

        if((size_t)*index + mask_bytes + B16D_V51_R_H_EXD_LEN + B16D_V51_CH_LEN > length) {
            printf("rval_R_H_Exd decode error\n");
            return;
        }
        *index+=mask_bytes;

        /*R-H-Exd*/
        int start_R_H_Exd = *index;
        printf("index=%d\n",*index);
        convert_R_H_Exd_B16D_v51(hex_data, index);
        int R_H_Exd_length = *index - start_R_H_Exd;

        //Total TX Power: signed 8 bits (bits 13..6 of the converted 16-bit word)
        int Tota_Tx_Power = ((hex_data[start_R_H_Exd]&0x3F)<<2)|((hex_data[start_R_H_Exd+1]&0xC0)>>6);
        if(Tota_Tx_Power>=128)
        {
            Tota_Tx_Power-=256;
        }
        /* flip its sign bit so that INTEGER(-128..127) decodes the two's complement value */
        hex_data[start_R_H_Exd] ^= 0x20;
        t_R_H_Exd = 0;
        rval_R_H_Exd = uper_decode(0, &asn_DEF_LTE_ML1_GM_TX_Report_R_H_Exd_v51, (void **)&t_R_H_Exd, hex_data+start_R_H_Exd, R_H_Exd_length, 0, 0);
        if(rval_R_H_Exd.code != RC_OK) {
            printf("rval_R_H_Exd decode error\n");
            ASN_STRUCT_FREE(asn_DEF_LTE_ML1_GM_TX_Report_R_H_Exd_v51, t_R_H_Exd);
            return;
        }
        xer_fprint(stdout, &asn_DEF_LTE_ML1_GM_TX_Report_R_H_Exd_v51, t_R_H_Exd);
        ASN_STRUCT_FREE(asn_DEF_LTE_ML1_GM_TX_Report_R_H_Exd_v51, t_R_H_Exd);
        printf("Tota_Tx_Power=%d\n",Tota_Tx_Power);

        /* Channel Type is bit 0 of record byte 4 (1 = PUSCH, 0 = PUCCH); after the 3-byte swap that byte sits at
           start_R_H+6. */
        int channel_is_pusch = hex_data[start_R_H+4+2] & 0x01;
        printf("channel_type=%s\n", channel_is_pusch ? "PUSCH" : "PUCCH");

        if(channel_is_pusch)
        {
            /*PUSCH*/
            int start_R_H_PUSCH = *index;
            convert_PUSCH_B16D_v51(hex_data, index);
            int R_H_PUSCH_length = *index - start_R_H_PUSCH;

            t_R_H_PUSCH = 0;
            rval_R_H_PUSCH = uper_decode(0, &asn_DEF_LTE_ML1_GM_TX_Report_R_H_PUSCH_v51, (void **)&t_R_H_PUSCH, hex_data+start_R_H_PUSCH, R_H_PUSCH_length, 0, 0);
            if(rval_R_H_PUSCH.code != RC_OK) {
                printf("rval_R_H_PUSCH decode error\n");
                ASN_STRUCT_FREE(asn_DEF_LTE_ML1_GM_TX_Report_R_H_PUSCH_v51, t_R_H_PUSCH);
                return;
            }
            xer_fprint(stdout, &asn_DEF_LTE_ML1_GM_TX_Report_R_H_PUSCH_v51, t_R_H_PUSCH);
            ASN_STRUCT_FREE(asn_DEF_LTE_ML1_GM_TX_Report_R_H_PUSCH_v51, t_R_H_PUSCH);
        }
        else
        {
            /*PUCCH*/
            int start_R_H_PUCCH = *index;
            convert_PUCCH_B16D_v51(hex_data, index);
            int R_H_PUCCH_length = *index - start_R_H_PUCCH;

            t_R_H_PUCCH = 0;
            rval_R_H_PUCCH = uper_decode(0, &asn_DEF_LTE_ML1_GM_TX_Report_R_H_PUCCH_v51, (void **)&t_R_H_PUCCH, hex_data+start_R_H_PUCCH, R_H_PUCCH_length, 0, 0);
            if(rval_R_H_PUCCH.code != RC_OK) {
                printf("rval_R_H_PUCCH decode error\n");
                ASN_STRUCT_FREE(asn_DEF_LTE_ML1_GM_TX_Report_R_H_PUCCH_v51, t_R_H_PUCCH);
                return;
            }
            xer_fprint(stdout, &asn_DEF_LTE_ML1_GM_TX_Report_R_H_PUCCH_v51, t_R_H_PUCCH);
            ASN_STRUCT_FREE(asn_DEF_LTE_ML1_GM_TX_Report_R_H_PUCCH_v51, t_R_H_PUCCH);
        }
    }
    printf("decode_B16D_v51 over!!!!\n");
}
