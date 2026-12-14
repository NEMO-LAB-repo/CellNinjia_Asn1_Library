#include <stdio.h>
#include <stdint.h>
#include "change_byte_sequence.h"
#include "LTE-ML1-AdvRx-IC-Cell-List-S-H-v57.h"
#include "LTE-ML1-AdvRx-IC-Cell-List-Neighbor-v57.h"
#include "host.h"

/* 0xB18F LTE ML1 AdvRx IC Cell List, version 57.
 * payload = 20-byte header + 28-byte serving record + num_neighbors * 28-byte neighbor records.
 * Same header/record byte layout as v54, but without the 12 trailing bytes of v54. */

/* one 28-byte cell record (serving or neighbor) */
static void convert_Record_B18F_v57(uint8_t *hex_data, int *index)
{
    //1 2 cell id
    convert_endianess(hex_data, index, 2);
    //3 4 dl bandwidth
    convert_endianess(hex_data, index, 2);
    //5 num antennas, 6 7 8
    *index+=4;
    //9 10 filt rsrp
    convert_endianess(hex_data, index, 2);
    //11 .. 28
    *index+=18;
}

static void convert_S_H_B18F_v57(uint8_t *hex_data, int *index)
{
    //1 2 3 4 version, carrier index, eNB type, fw mode
    *index+=4;
    //5 6 7 8 earfcn
    convert_endianess(hex_data, index, 4);
    //9 10 num neighbors
    *index+=2;
    //11 12 panic escape mask
    convert_endianess(hex_data, index, 2);
    //13 14 valid sched rate, is carrier cfg fw
    *index+=2;
    //15 16 subfn
    convert_endianess(hex_data, index, 2);
    //17 18 19 20 tm mode, unknown, reserved
    *index+=4;
    //21 - 48 serving record
    convert_Record_B18F_v57(hex_data, index);
}

void decode_B18F_v57(uint8_t *hex_data, size_t length, int *index)
{
    LTE_ML1_AdvRx_IC_Cell_List_S_H_v57_t  *t_S_H = 0;
    asn_dec_rval_t rval_S_H;
    LTE_ML1_AdvRx_IC_Cell_List_Neighbor_v57_t  *t_Neighbor = 0;
    asn_dec_rval_t rval_Neighbor;

    /*S_H*/
    int start_S_H = *index;
    int num_neighbors = hex_data[start_S_H+9];
    convert_S_H_B18F_v57(hex_data, index);
    int S_H_length = *index - start_S_H;

    rval_S_H = uper_decode(0, &asn_DEF_LTE_ML1_AdvRx_IC_Cell_List_S_H_v57, (void **)&t_S_H, hex_data+start_S_H, S_H_length, 0, 0);
    if(rval_S_H.code != RC_OK) {
      printf("rval_S_H decode error\n");
      ASN_STRUCT_FREE(asn_DEF_LTE_ML1_AdvRx_IC_Cell_List_S_H_v57, t_S_H);
      return;
    }
    xer_fprint(stdout, &asn_DEF_LTE_ML1_AdvRx_IC_Cell_List_S_H_v57, t_S_H);
    ASN_STRUCT_FREE(asn_DEF_LTE_ML1_AdvRx_IC_Cell_List_S_H_v57, t_S_H);

    //num neighbors
    printf("num_neighbors= %d\n",num_neighbors);

    for(int i=0;i<num_neighbors;i++)
    {
        printf("[%d]\n",i);
        int start_neighbor = *index;
        convert_Record_B18F_v57(hex_data, index);
        int neighbor_length = *index - start_neighbor;
        t_Neighbor = 0;
        rval_Neighbor = uper_decode(0, &asn_DEF_LTE_ML1_AdvRx_IC_Cell_List_Neighbor_v57, (void **)&t_Neighbor, hex_data+start_neighbor, neighbor_length, 0, 0);
        if(rval_Neighbor.code != RC_OK) {
            printf("rval_Neighbor decode error\n");
            ASN_STRUCT_FREE(asn_DEF_LTE_ML1_AdvRx_IC_Cell_List_Neighbor_v57, t_Neighbor);
            return;
        }
        xer_fprint(stdout, &asn_DEF_LTE_ML1_AdvRx_IC_Cell_List_Neighbor_v57, t_Neighbor);
        ASN_STRUCT_FREE(asn_DEF_LTE_ML1_AdvRx_IC_Cell_List_Neighbor_v57, t_Neighbor);
    }
    /* v57 has no trailing bytes after the neighbor records (v54 had 12) */
    printf("decode_B18F over!!!!\n");
}
