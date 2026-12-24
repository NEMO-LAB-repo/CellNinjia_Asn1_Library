#include "decode_fail.h"
#include <stdio.h>
#include <stdint.h>
#include "change_byte_sequence.h"
#include "NR5G-PDCP-DL-Rbs-Stats-S-H.h"
#include "NR5G-PDCP-DL-Rbs-Stats-RB.h"
#include "host.h"

void convert_S_H_B842(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 4);
    convert_endianess(hex_data, index, 4);
    *index += 10;
}

void convert_RB_B842(uint8_t *hex_data, int *index)
{
    *index += 6;
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
    *index += 4;
    convert_endianess(hex_data, index, 4);
    convert_endianess(hex_data, index, 4);
    *index += 20;
    convert_endianess(hex_data, index, 2);
    *index += 26;
    convert_endianess(hex_data, index, 4);
    convert_endianess(hex_data, index, 4);
    *index += 8;
    convert_endianess(hex_data, index, 4);
    convert_endianess(hex_data, index, 4);
    convert_endianess(hex_data, index, 4);
    *index += 16;
}

void decode_NR5G_PDCP_DL_Rbs_Stats_v5(uint8_t *hex_data, size_t length, int *index)
{
    NR5G_PDCP_DL_Rbs_Stats_S_H_t *t_S_H = 0;
    NR5G_PDCP_DL_Rbs_Stats_RB_t *t_RB = 0;
    asn_dec_rval_t rval_S_H;
    asn_dec_rval_t rval_RB;

    /*S_H*/
    int start_S_H = *index;
    convert_S_H_B842(hex_data, index);
    int S_H_length = *index - start_S_H;

    rval_S_H = uper_decode(0, &asn_DEF_NR5G_PDCP_DL_Rbs_Stats_S_H, (void **)&t_S_H, hex_data + start_S_H, S_H_length, 0, 0);
    if (rval_S_H.code != RC_OK)
    {
        printf("rval_S_H decode error\n");
        decode_fail();
    }
    xer_fprint(stdout, &asn_DEF_NR5G_PDCP_DL_Rbs_Stats_S_H, t_S_H);



    int num_rb = (hex_data[start_S_H+4]<<24) | (hex_data[start_S_H+5]<<16) | (hex_data[start_S_H+6]<<8) | (hex_data[start_S_H+7]);

    /*RB*/
    for(int i=0;i<num_rb;i++)
    {
        int start_RB = *index;
        convert_RB_B842(hex_data, index);
        int RB_length = *index - start_RB;
    
        rval_RB = uper_decode(0, &asn_DEF_NR5G_PDCP_DL_Rbs_Stats_RB, (void **)&t_RB, hex_data + start_RB, RB_length, 0, 0);
        if (rval_RB.code != RC_OK)
        {
            printf("rval_RB decode error\n");
            decode_fail();
        }
        xer_fprint(stdout, &asn_DEF_NR5G_PDCP_DL_Rbs_Stats_RB, t_RB);
    }

    printf("decode over!!!!\n");
}