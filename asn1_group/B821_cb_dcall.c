#include <stdio.h>
#include <stdint.h>
#include "change_byte_sequence.h"
#include "host.h"
#include "PCCH-Message.h"
#include "BCCH-BCH-Message.h"
#include "BCCH-DL-SCH-Message.h"
#include "DL-CCCH-Message.h"
#include "DL-DCCH-Message.h"
#include "UL-CCCH-Message.h"
#include "UL-DCCH-Message.h"
#include "RRCReconfiguration.h"
#include "RRCReconfiguration-IEs.h"
#include "RRCReconfiguration-v1530-IEs.h"
#include "CellGroupConfig.h"


void convert_S_H_B821(uint8_t *hex_data, int *index)
{
    *index+=8;
    convert_endianess(hex_data, index, 9);
    convert_endianess(hex_data, index, 3);
    convert_endianess(hex_data, index, 4);
    *index+=5;
    convert_endianess(hex_data, index, 2);
}



/* NR5G RRC OTA packet header.  The layout depends on the packet version (checked against the text logs of
   v9, v12 and v17 packets):
     all:      0-3 version, 4-5 RRC release, 7-8 physical cell id (16 bits)
     v<=9:     9-12 frequency, 13-16 SFN (32 bits), 17 PDU number, 18-21 SIB mask, 22-23 length, 24.. message
     v10-12:   9-12 frequency, 13-15 SFN (24 bits), 16 PDU number, 17-20 SIB mask, 21-22 length, 23.. message
     v>=13:    9-16 NR global cell identity (64 bits), 17-20 frequency, 21-23 SFN (24 bits), 24 PDU number,
               25-28 SIB mask, 29-30 length, 31.. message
   Values are read little-endian straight from the packet; *index is moved to the message. */
static uint64_t b821_le(const uint8_t *p, int n)
{
    uint64_t v = 0;
    for(int i = n - 1; i >= 0; i--) v = (v << 8) | p[i];
    return v;
}

static int b821_parse_header(uint8_t *hex_data, int *index, int *pdu_type, int *content_length)
{
    const uint8_t *h = hex_data + *index;
    int version = h[0];
    int has_cgi = version >= 13;
    int freq_off = has_cgi ? 17 : 9;
    int sfn_off = freq_off + 4;
    int sfn_len = (version <= 9) ? 4 : 3;
    int pdu_off = sfn_off + sfn_len;
    int len_off = pdu_off + 5;
    printf("version : %d\n", version);
    printf("RRC version : %d.%d.%d\n", h[4], (h[5] & 0xF0) >> 4, h[5] & 0x0F);
    printf("physicall_cell_id : %d\n", (int)b821_le(h + 7, 2));
    if(has_cgi)
        printf("NR Global Cell Identity : %llu\n", (unsigned long long)b821_le(h + 9, 8));
    printf("Frequency : %llu\n", (unsigned long long)b821_le(h + freq_off, 4));
    printf("Sfn : %llu\n", (unsigned long long)b821_le(h + sfn_off, sfn_len));
    *pdu_type = h[pdu_off];
    *content_length = (int)b821_le(h + len_off, 2);
    printf("pdu_type = %d\n", *pdu_type);
    printf("content_length = %d\n", *content_length);
    *index += len_off + 2;
    return version;
}

void decode_NR5G_RRC_OTA_Packet_v1660(uint8_t *hex_data, size_t length, int *index)
{
    /*S_H*/
    int pdu_type = 0, content_length = 0;
    b821_parse_header(hex_data, index, &pdu_type, &content_length);

    if(pdu_type == 1)
    {
        /*BCCH-BCH-Message*/
        BCCH_BCH_Message_t *t_BCCH = 0;
        asn_dec_rval_t rval_BCCH;

        int start_BCCH_BCH = *index;
        int BCCH_BCH_Length = content_length;

        rval_BCCH = uper_decode(0, &asn_DEF_BCCH_BCH_Message, (void **)&t_BCCH, hex_data+start_BCCH_BCH, BCCH_BCH_Length, 0, 0);
        if(rval_BCCH.code != RC_OK) {
            printf("rval_BCCH decode error\n");
            return;
        }
        xer_fprint(stdout, &asn_DEF_BCCH_BCH_Message, t_BCCH);
        *index += BCCH_BCH_Length;
    }
    else if(pdu_type == 2)
    {
        /*BCCH-DL-SCH-Message*/
        BCCH_DL_SCH_Message_t *t_BCCH_DL = 0;
        asn_dec_rval_t rval_BCCH_DL_SCH;

        int start_BCCH_DL_SCH = *index;
        int BCCH_DL_SCH_Length = content_length;

        rval_BCCH_DL_SCH = uper_decode(0, &asn_DEF_BCCH_DL_SCH_Message, (void **)&t_BCCH_DL, hex_data+start_BCCH_DL_SCH, BCCH_DL_SCH_Length, 0, 0);
        if(rval_BCCH_DL_SCH.code != RC_OK) {
            printf("rval_BCCH_DL_SCH decode error\n");
            return;
        }
        xer_fprint(stdout, &asn_DEF_BCCH_DL_SCH_Message, t_BCCH_DL);
        *index += BCCH_DL_SCH_Length;
    }
    else if(pdu_type == 3)
    {
        /*DL-CCCH-Message*/
        DL_CCCH_Message_t *t_DL_CCCH = 0;
        asn_dec_rval_t rval_DL_CCCH;

        int start_DL_CCCH = *index;
        int DL_CCCH_Length = content_length;

        rval_DL_CCCH = uper_decode(0, &asn_DEF_DL_CCCH_Message, (void **)&t_DL_CCCH, hex_data+start_DL_CCCH, DL_CCCH_Length, 0, 0);
        if(rval_DL_CCCH.code != RC_OK) {
            printf("rval_DL_CCCH decode error\n");
            return;
        }
        xer_fprint(stdout, &asn_DEF_DL_CCCH_Message, t_DL_CCCH);
        *index += DL_CCCH_Length;
    }
    else if(pdu_type == 4)
    {
        /*DL-DCCH-Message*/
        DL_DCCH_Message_t *t_DL_DCCH = 0;
        asn_dec_rval_t rval_DL_DCCH;

        int start_DL_DCCH = *index;
        int DL_DCCH_Length = content_length;

        rval_DL_DCCH = uper_decode(0, &asn_DEF_DL_DCCH_Message, (void **)&t_DL_DCCH, hex_data+start_DL_DCCH, DL_DCCH_Length, 0, 0);
        if(rval_DL_DCCH.code != RC_OK) {
            printf("rval_DL_DCCH decode error\n");
            return;
        }
        xer_fprint(stdout, &asn_DEF_DL_DCCH_Message, t_DL_DCCH);
        *index += DL_DCCH_Length;

        if(t_DL_DCCH->message.choice.c1 && t_DL_DCCH->message.choice.c1->present == DL_DCCH_MessageType__c1_PR_rrcReconfiguration)
        {
            printf("c1 checked\n");
            RRCReconfiguration_t *t_RRCReconfiguration = t_DL_DCCH->message.choice.c1->choice.rrcReconfiguration;

            if(t_RRCReconfiguration->criticalExtensions.present == RRCReconfiguration__criticalExtensions_PR_rrcReconfiguration)
            {
                printf("RRCReconfiguration_IEs\n");
                RRCReconfiguration_IEs_t *t_RRCReconfiguration_IEs = t_RRCReconfiguration->criticalExtensions.choice.rrcReconfiguration;

                if(t_RRCReconfiguration_IEs && t_RRCReconfiguration_IEs->nonCriticalExtension)
                {
                    printf("RRCReconfiguration_v1530_IEs\n");
                    RRCReconfiguration_v1530_IEs_t *t_RRCReconfiguration_v1530_IEs = t_RRCReconfiguration_IEs->nonCriticalExtension;

                    if(t_RRCReconfiguration_v1530_IEs->masterCellGroup)
                    {
                        printf("masterCellGroup present\n");
                        CellGroupConfig_t *t_CellGroupConfig = NULL;
                        asn_dec_rval_t rval_CellGroupConfig;

                        uint8_t *cellGroupData = t_RRCReconfiguration_v1530_IEs->masterCellGroup->buf;
                        size_t cellGroupSize = t_RRCReconfiguration_v1530_IEs->masterCellGroup->size;

                        printf("masterCellGroup size: %zu bytes\n", cellGroupSize);

                        printf("About to decode CellGroupConfig...\n");
                        printf("asn_DEF_CellGroupConfig: %p\n", &asn_DEF_CellGroupConfig);
                        printf("cellGroupData pointer: %p\n", cellGroupData);
                        printf("cellGroupSize: %zu\n", cellGroupSize);
                        if(&asn_DEF_CellGroupConfig == NULL) {
                            printf("asn_DEF_CellGroupConfig is NULL!\n");
                            return;
                        }


                        rval_CellGroupConfig = uper_decode(0, &asn_DEF_CellGroupConfig, (void **)&t_CellGroupConfig, cellGroupData, cellGroupSize, 0, 0);
                        if(rval_CellGroupConfig.code != RC_OK) {
                            printf("rval_CellGroupConfig decode error\n");
                            
                        }
                        xer_fprint(stdout, &asn_DEF_CellGroupConfig, t_CellGroupConfig);


                    }
                }
            }

        }
    }
    else if(pdu_type == 5)
    {
        /*PCCH-Message*/
        // printf("pcch confirm\n");
        PCCH_Message_t *t_PCCH = 0;
        asn_dec_rval_t rval_PCCH;

        int start_PCCH = *index;
        int PCCH_Length = content_length;

        rval_PCCH = uper_decode(0, &asn_DEF_PCCH_Message, (void **)&t_PCCH, hex_data+start_PCCH, PCCH_Length, 0, 0);
        if(rval_PCCH.code != RC_OK) {
            printf("rval_PCCH decode error\n");
            return;
        }
        xer_fprint(stdout, &asn_DEF_PCCH_Message, t_PCCH);
        *index += PCCH_Length; 
    }
    else if(pdu_type == 6)
    {
        /*UL-CCCH-Message*/
        UL_CCCH_Message_t *t_UL_CCCH = 0;
        asn_dec_rval_t rval_UL_CCCH;
        
        int start_UL_CCCH = *index;
        int UL_CCCH_Length = content_length;

        rval_UL_CCCH = uper_decode(0, &asn_DEF_UL_CCCH_Message, (void **)&t_UL_CCCH, hex_data+start_UL_CCCH, UL_CCCH_Length, 0, 0);
        if(rval_UL_CCCH.code != RC_OK) {
            printf("rval_UL_CCCH decode error\n");
            return;
        }
        xer_fprint(stdout, &asn_DEF_UL_CCCH_Message, t_UL_CCCH);
        *index += UL_CCCH_Length;
    }
    else if(pdu_type == 8)
    {
        /*UL-DCCH-Message*/
        UL_DCCH_Message_t *t_UL_DCCH = 0;
        asn_dec_rval_t rval_UL_DCCH;

        int start_UL_DCCH = *index;
        int UL_DCCH_Length = content_length;

        rval_UL_DCCH = uper_decode(0, &asn_DEF_UL_DCCH_Message, (void **)&t_UL_DCCH, hex_data+start_UL_DCCH, UL_DCCH_Length, 0, 0);
        if(rval_UL_DCCH.code != RC_OK) {
            printf("rval_UL_DCCH decode error\n");
            return;
        }
        xer_fprint(stdout, &asn_DEF_UL_DCCH_Message, t_UL_DCCH);
        *index += UL_DCCH_Length;
    }
    else
    {
        printf("current pdu type: %d, please contact the author ASAP!\n", pdu_type);
    }
    printf("decode_B821 over!!!\n");

}