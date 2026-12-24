#include "decode_fail.h"
#include <stdio.h>
#include <stdint.h>
#include "change_byte_sequence.h"
#include "LTE-ML1-Serving-Cell-Measurements-And-Evaluation-S-H.h"
#include "host.h"

void convert_S_H_B17F(uint8_t *hex_data, int *index)
{
    //1 2 3 4
    *index+=4;
    //5-8
    convert_endianess(hex_data, index, 4);
    //9-10
    convert_endianess(hex_data, index, 2);
    //11 12
    *index+=2;
    //13 14 15 16
    convert_endianess(hex_data, index, 4);
    //17-20
    convert_endianess(hex_data, index, 4);
    //21-24
    convert_endianess(hex_data, index, 4);
    //25-28
    convert_endianess(hex_data, index, 4);
    //29-33: Qrxlevmin / P Max / Max UE Tx Power / Srxlev / search params (one 40-bit little-endian word)
    convert_endianess(hex_data, index, 5);
    //34-35
    convert_endianess(hex_data, index, 2);
    //36
    *index+=1;
    //37-39
    convert_endianess(hex_data, index, 3);
    //40
    *index+=1;
}

void decode_B17F(uint8_t *hex_data, size_t length, int *index)
{
    LTE_ML1_Serving_Cell_Measurements_And_Evaluation_S_H_t  *t_S_H = 0;
    asn_dec_rval_t rval_S_H;

    /*S_H*/
    int start_S_H = *index;
    convert_S_H_B17F(hex_data, index);
    int S_H_length = *index - start_S_H;

    rval_S_H = uper_decode(0, &asn_DEF_LTE_ML1_Serving_Cell_Measurements_And_Evaluation_S_H, (void **)&t_S_H, hex_data+start_S_H, S_H_length, 0, 0);
    if(rval_S_H.code != RC_OK) {
      printf("rval_S_H decode error\n");
      decode_fail();
    }
    xer_fprint(stdout, &asn_DEF_LTE_ML1_Serving_Cell_Measurements_And_Evaluation_S_H, t_S_H); 

    /* physical values from the decoded raw fields */
    double Measured_RSRP = t_S_H->measured_rsrp*0.0625-180;
    printf("Measured_RSRP=%f\n",Measured_RSRP);
    double Average_RSRP = t_S_H->average_rsrp*0.0625-180;
    printf("Average_RSRP=%f\n",Average_RSRP);
    double Measured_RSRQ = t_S_H->measured_eseq*0.0625-30;
    printf("Measured_RSRQ=%f\n",Measured_RSRQ);
    double Averaged_RSRQ = t_S_H->average_rsrq*0.0625-30;
    printf("Average_RSRQ=%f\n",Averaged_RSRQ);
    double Averaged_RSSI = t_S_H->measured_rssi*0.0625-110;
    printf("Measured_RSSI=%f\n",Averaged_RSSI);
    double Srxlev = t_S_H->srxlev-30;
    printf("Srxlev=%f\n",Srxlev);
    printf("P_Max=%ld\n", t_S_H->p_max-30);
    printf("Max_UE_Tx_Power=%ld\n", t_S_H->max_ue_tx_power-30);
    printf("Qrxlevmin=%ld\n", (t_S_H->qrxlevmin-70)*2);

    printf("decode_B17F over!!!!\n");
}