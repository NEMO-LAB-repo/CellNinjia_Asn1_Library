#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "change_byte_sequence.h"
#include "host.h"
#include "RRC_V16_1_0_PCCH-Message.h"
#include "RRC_V16_1_0_DL-CCCH-Message.h"
#include "RRC_V16_1_0_DL-DCCH-Message.h"
#include "RRC_V16_1_0_UL-CCCH-Message.h"
#include "RRC_V16_1_0_UL-DCCH-Message.h"
#include "RRC_V16_1_0_BCCH-DL-SCH-Message.h"

/* internal channel code for BCCH-DL-SCH (raw channel byte 3 in packet versions 26/27/30) */
#define B0C0_PDU_BCCH_DL_SCH 100


void convert_S_H_B0C0_RRC_V16_1_0(uint8_t *hex_data, int *index)
{
    *index+=6;
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 4);
    convert_endianess(hex_data, index, 2);
    *index+=5;
    convert_endianess(hex_data, index, 2);
}

/* Decode one LTE RRC message (content, content_length) of the given channel type.
   Returns 1 on success. Split out of decode_LTE_RRC_OTA_Packet_v16_1_0 so that a message
   joined from several v30 segments can be decoded too. */
static int decode_LTE_RRC_content_v16_1_0(int pdu_type, uint8_t *content, int content_length)
{
    if(pdu_type == B0C0_PDU_BCCH_DL_SCH)
    {
        /*BCCH-DL-SCH-Message (SIB1 / SystemInformation)*/
        RRC_V16_1_0_BCCH_DL_SCH_Message_t *t_BCCH = 0;
        asn_dec_rval_t rval_BCCH;
        rval_BCCH = uper_decode(0, &asn_DEF_RRC_V16_1_0_BCCH_DL_SCH_Message, (void **)&t_BCCH, content, content_length, 0, 0);
        if(rval_BCCH.code != RC_OK) {
            printf("rval_BCCH_DL_SCH decode error\n");
            return 0;
        }
        xer_fprint(stdout, &asn_DEF_RRC_V16_1_0_BCCH_DL_SCH_Message, t_BCCH);
    }
    else if(pdu_type == 4)
    {
        /*PCCH-Message*/
        RRC_V16_1_0_PCCH_Message_t *t_PCCH = 0;
        asn_dec_rval_t rval_PCCH;
        int PCCH_Length = content_length;
    
        rval_PCCH = uper_decode(0, &asn_DEF_RRC_V16_1_0_PCCH_Message, (void **)&t_PCCH, content, PCCH_Length, 0, 0);
        if(rval_PCCH.code != RC_OK) {
            printf("rval_PCCH decode error\n");
            return 0;
        }
        xer_fprint(stdout, &asn_DEF_RRC_V16_1_0_PCCH_Message, t_PCCH);
    }
    else if(pdu_type == 5)
    {
        /*DL-CCCH-Message*/
        RRC_V16_1_0_DL_CCCH_Message_t *t_DL_CCCH = 0;
        asn_dec_rval_t rval_DL_CCCH;
        int DL_CCCH_Length = content_length;
    
        rval_DL_CCCH = uper_decode(0, &asn_DEF_RRC_V16_1_0_DL_CCCH_Message, (void **)&t_DL_CCCH, content, DL_CCCH_Length, 0, 0);
        if(rval_DL_CCCH.code != RC_OK) {
            printf("rval_DL_CCCH decode error\n");
            return 0;
        }
        xer_fprint(stdout, &asn_DEF_RRC_V16_1_0_DL_CCCH_Message, t_DL_CCCH);
    }
    else if(pdu_type == 6)
    {
        /*DL-DCCH-Message*/
        RRC_V16_1_0_DL_DCCH_Message_t *t_DL_DCCH = 0;
        asn_dec_rval_t rval_DL_DCCH;
        int DL_DCCH_Length = content_length;
    
        rval_DL_DCCH = uper_decode(0, &asn_DEF_RRC_V16_1_0_DL_DCCH_Message, (void **)&t_DL_DCCH, content, DL_DCCH_Length, 0, 0);
        if(rval_DL_DCCH.code != RC_OK) {
            printf("rval_DL_DCCH decode error\n");
            return 0;
        }
        xer_fprint(stdout, &asn_DEF_RRC_V16_1_0_DL_DCCH_Message, t_DL_DCCH);
    }
    else if(pdu_type == 7)
    {
        /*UL_CCCH-Message*/
        RRC_V16_1_0_UL_CCCH_Message_t *t_UL_CCCH = 0;
        asn_dec_rval_t rval_UL_CCCH;
        int UL_CCCH_Length = content_length;
    
        rval_UL_CCCH = uper_decode(0, &asn_DEF_RRC_V16_1_0_UL_CCCH_Message, (void **)&t_UL_CCCH, content, UL_CCCH_Length, 0, 0);
        if(rval_UL_CCCH.code != RC_OK) {
            printf("rval_UL_CCCH decode error\n");
            return 0;
        }
        xer_fprint(stdout, &asn_DEF_RRC_V16_1_0_UL_CCCH_Message, t_UL_CCCH);
    }
    else if(pdu_type==8)
    {
        /*UL-DCCH-Message*/
        RRC_V16_1_0_UL_DCCH_Message_t *t_UL_DCCH = 0;
        asn_dec_rval_t rval_UL_DCCH;
        int UL_DCCH_Length = content_length;
    
        rval_UL_DCCH = uper_decode(0, &asn_DEF_RRC_V16_1_0_UL_DCCH_Message, (void **)&t_UL_DCCH, content, UL_DCCH_Length, 0, 0);
        if(rval_UL_DCCH.code != RC_OK) {
            printf("rval_UL_DCCH decode error\n");
            return 0;
        }
        xer_fprint(stdout, &asn_DEF_RRC_V16_1_0_UL_DCCH_Message, t_UL_DCCH);
    }
    else
    {
        printf("Unknown pdu_type: %d\n", pdu_type);
        return 0;
    }
    printf("Decoded LTE OTA packet V16_1_0 successfully.\n");
    return 1;
}


void decode_LTE_RRC_OTA_Packet_v16_1_0(uint8_t *hex_data, size_t length, int *index)
{
    /*S_H*/
    int start_S_H = *index;
    convert_S_H_B0C0_RRC_V16_1_0(hex_data, index);
    int S_H_length = *index - start_S_H;
    int version = hex_data[start_S_H];

    int LTE_ver1 = hex_data[start_S_H+1];
    int LTE_ver2 = (hex_data[start_S_H+2] & 0xF0) >> 4;
    int LTE_ver3 = (hex_data[start_S_H+2] & 0x0F);

    int NR_ver1 = hex_data[start_S_H+3];
    int NR_ver2 = (hex_data[start_S_H+4] & 0xF0) >> 4;
    int NR_ver3 = (hex_data[start_S_H+4] & 0x0F);

    int physicall_cell_id = (hex_data[start_S_H+6]<<8) | (hex_data[start_S_H+7]);
    long long Frequency = hex_data[start_S_H+8]<<24 | hex_data[start_S_H+9]<<16 | hex_data[start_S_H+10]<<8 | hex_data[start_S_H+11];
    int Sfn = (hex_data[start_S_H+12]<<8) | (hex_data[start_S_H+13]);   /* 16-bit (converted to big-endian above) */
    int pdu_type = hex_data[start_S_H+14];
    /* packet versions 26/27 number the channels 3 higher (7 = PCCH ... 11 = UL-DCCH), checked against the text logs */
    /* version 30 uses the same channel numbering (checked: PCCH content starts with the paging c1 bits) */
    int pdu_type_dec;   /* channel code used for decoding; pdu_type itself is printed unchanged */
    if(version == 26 || version == 27 || version == 30)
        pdu_type -= 3;
    /* raw channel byte 3 (printed pdu_type 0) = BCCH-DL-SCH: all 118 such v30 packets in the Canada logs decode
       as SIB1/SystemInformation with a standard 3GPP 36.331 decoder (pycrate), and SIB1 freqBandIndicator matches
       the header EARFCN.  Checked only on v30. */
    pdu_type_dec = ((version == 26 || version == 27 || version == 30) && pdu_type == 0) ? B0C0_PDU_BCCH_DL_SCH : pdu_type;
    int content_length = (hex_data[start_S_H+19]<<8) | (hex_data[start_S_H+20]);
    /* version 30: 3 more header bytes after the length field, before the RRC message
       (payload = 24 + content_length in all 1,274 Canada v30 packets).  They are segmentation info:
       0x000000 = whole message, 0x000001 = first segment, 0x000007 = final segment (see below). */
    uint32_t v30_unknown = 0;
    if(version == 30)
    {
        /* read in packet byte order: bytes 00 00 01 -> 0x000001 */
        v30_unknown = (uint32_t)hex_data[*index]<<16 | (uint32_t)hex_data[*index+1]<<8 |
                      (uint32_t)hex_data[*index+2];
        *index += 3;
    }


    printf("version : %d\n", version);
    printf("LTE RRC version : %d.%d.%d\n", LTE_ver1, LTE_ver2, LTE_ver3);
    printf("NR RRC version : %d.%d.%d\n", NR_ver1, NR_ver2, NR_ver3);
    printf("physicall_cell_id : %d\n", physicall_cell_id);
    printf("Frequency : %lld\n", Frequency);
    printf("Sfn : %d\n", Sfn);
    printf("pdu_type : %d\n", pdu_type);
    printf("content_length : %d\n", content_length);
    if(version == 30)
        printf("v30_segment_info : 0x%06X\n", v30_unknown);

    /* version 30: a large RRC message (e.g. ueCapabilityInformation) is logged in several packets.
       Header bytes 21..23: 0x000001 = first segment, 0x000007 = final segment (the only values seen besides 0,
       in 9 of 9 segmented messages of the Canada logs); any other non-zero value is treated as a middle segment. */
    static uint8_t *seg_buf = NULL;
    static int seg_len = 0, seg_pdu_type = -1;
    uint8_t *content = hex_data + *index;
    *index += content_length;
    if(version == 30 && v30_unknown != 0)
    {
        if(v30_unknown == 0x000001)
        {
            free(seg_buf);
            seg_buf = (uint8_t *)malloc(content_length > 0 ? content_length : 1);
            seg_len = 0; seg_pdu_type = pdu_type;
            if(seg_buf) { memcpy(seg_buf, content, content_length); seg_len = content_length; }
            printf("RRC message first segment (%d bytes) stored, decoded together with its final segment\n", content_length);
            return;
        }
        if(seg_buf == NULL || seg_pdu_type != pdu_type)
        {
            printf("RRC message segment 0x%06X without a stored first segment, not decoded\n", v30_unknown);
            return;
        }
        uint8_t *joined = (uint8_t *)realloc(seg_buf, seg_len + content_length);
        if(joined == NULL) { free(seg_buf); seg_buf = NULL; seg_len = 0; printf("RRC segment join: out of memory\n"); return; }
        memcpy(joined + seg_len, content, content_length);
        seg_buf = joined; seg_len += content_length;
        if(v30_unknown != 0x000007)
        {
            printf("RRC message middle segment (%d bytes) stored\n", content_length);
            return;
        }
        printf("RRC message final segment (%d bytes) joined with the stored segment(s): %d bytes total\n", content_length, seg_len);
        uint8_t *msg = seg_buf; int msg_len = seg_len;
        seg_buf = NULL; seg_len = 0; seg_pdu_type = -1;
        decode_LTE_RRC_content_v16_1_0(pdu_type_dec, msg, msg_len);
        free(msg);
        return;
    }
    decode_LTE_RRC_content_v16_1_0(pdu_type_dec, content, content_length);
}
