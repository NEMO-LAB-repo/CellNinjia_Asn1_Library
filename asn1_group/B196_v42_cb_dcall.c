#include <stdio.h>
#include <stdint.h>
#include "change_byte_sequence.h"
#include "LTE-ML1-Cell-Measurement-Results-S-H-v42.h"
#include "LTE-ML1-Cell-Measurement-Results-cell-measurement-v42.h"
#include "host.h"

/* 0xB196 LTE ML1 Cell Measurement Results, version 42.
 * Same 4-byte header + num_cells x 40-byte cell layout as v41 (decode_B196); the only change found is that header
 * bytes 2-3 (v41: is-1rx-mode byte, always 0, and a 0 byte) now carry an unknown 16-bit value, printed raw.
 * Cell record: EARFCN, PCI, valid Rx, RSRP/RSRQ/RSSI Rx0/Rx1 at the v41 bit positions. */

#define B196_V42_HDR_LEN 4
#define B196_V42_CELL_LEN 40
#define B196_LOGCODE 0xB196

static void convert_S_H_B196_v42(uint8_t *hex_data, int *index)
{
    *index+=4;
}

static void convert_cell_B196_v42(uint8_t *hex_data, int *index)
{
    //1-4
    convert_endianess(hex_data, index, 4);
    //5-6
    convert_endianess(hex_data, index, 2);
    //7-12
    *index+=6;
    //13-16
    convert_endianess(hex_data, index, 4);
    //17-20
    convert_endianess(hex_data, index, 4);
    //21-24
    *index+=4;
    //25-28
    convert_endianess(hex_data, index, 4);
    //29-32
    convert_endianess(hex_data, index, 4);
    //33-36
    convert_endianess(hex_data, index, 4);
    //37-40
    convert_endianess(hex_data, index, 4);
}

/* Payload length from the log header that precedes the payload (len(2) | logcode(2) | timestamp(8) | payload),
 * used only if the log code found there is 0xB196; otherwise -1 (no length check, as in decode_B196). */
static int payload_length_B196_v42(const uint8_t *hex_data, int payload_start)
{
    if (payload_start < 12)
        return -1;
    int msg_len = hex_data[payload_start - 12] | (hex_data[payload_start - 11] << 8);
    int code = hex_data[payload_start - 10] | (hex_data[payload_start - 9] << 8);
    if (code != B196_LOGCODE || msg_len < 12 + B196_V42_HDR_LEN)
        return -1;
    return msg_len - 12;
}

void decode_B196_v42(uint8_t *hex_data, size_t length, int *index)
{
    LTE_ML1_Cell_Measurement_Results_S_H_v42_t  *t_S_H = 0;
    asn_dec_rval_t rval_S_H;
    LTE_ML1_Cell_Measurement_Results_cell_measurement_v42_t   *t_cell = 0;
    asn_dec_rval_t rval_cell;
    (void)length;

    /*S_H*/
    int start_S_H = *index;
    int payload_len = payload_length_B196_v42(hex_data, start_S_H);
    convert_S_H_B196_v42(hex_data, index);
    int S_H_length = *index - start_S_H;

    rval_S_H = uper_decode(0, &asn_DEF_LTE_ML1_Cell_Measurement_Results_S_H_v42, (void **)&t_S_H, hex_data+start_S_H, S_H_length, 0, 0);
    if(rval_S_H.code != RC_OK) {
      printf("rval_S_H decode error\n");
      ASN_STRUCT_FREE(asn_DEF_LTE_ML1_Cell_Measurement_Results_S_H_v42, t_S_H);
      return;
    }
    xer_fprint(stdout, &asn_DEF_LTE_ML1_Cell_Measurement_Results_S_H_v42, t_S_H);
    ASN_STRUCT_FREE(asn_DEF_LTE_ML1_Cell_Measurement_Results_S_H_v42, t_S_H);

    //get cell num
    int num_cell = hex_data[start_S_H+1];
    printf("num_cell=%d\n",num_cell);
    if (payload_len >= 0 && B196_V42_HDR_LEN + num_cell * B196_V42_CELL_LEN > payload_len)
    {
        int fit = (payload_len - B196_V42_HDR_LEN) / B196_V42_CELL_LEN;
        printf("rval_cell decode error: %d cells do not fit in %d payload bytes, decoding %d\n", num_cell, payload_len, fit);
        num_cell = fit;
    }

    for(int i=0;i<num_cell;i++)
    {
        int start_cell = *index;
        convert_cell_B196_v42(hex_data, index);
        int cell_length = *index - start_cell;

        rval_cell = uper_decode(0, &asn_DEF_LTE_ML1_Cell_Measurement_Results_cell_measurement_v42, (void **)&t_cell, hex_data+start_cell, cell_length, 0, 0);
        if(rval_cell.code != RC_OK) {
            printf("rval_cell decode error\n");
            ASN_STRUCT_FREE(asn_DEF_LTE_ML1_Cell_Measurement_Results_cell_measurement_v42, t_cell);
            return;
        }
        xer_fprint(stdout, &asn_DEF_LTE_ML1_Cell_Measurement_Results_cell_measurement_v42, t_cell);
        ASN_STRUCT_FREE(asn_DEF_LTE_ML1_Cell_Measurement_Results_cell_measurement_v42, t_cell);
        t_cell = 0;

        double inst_rsrp_rx_0_data = ((hex_data[start_cell+14]&0x0f)<<8)|(hex_data[start_cell+15]);
        inst_rsrp_rx_0_data = (inst_rsrp_rx_0_data*0.0625-180);
        printf("inst_rsrp_rx_0_data=%f\n",inst_rsrp_rx_0_data);
        double inst_rsrp_rx_1_data = ((hex_data[start_cell+18]&0x0f)<<8)|(hex_data[start_cell+19]);
        inst_rsrp_rx_1_data = (inst_rsrp_rx_1_data*0.0625-180);
        printf("inst_rsrp_rx_1_data=%f\n",inst_rsrp_rx_1_data);

        double inst_rsrq_rx_0_data = ((hex_data[start_cell+26]&0x03)<<8)|(hex_data[start_cell+27]);
        inst_rsrq_rx_0_data = (inst_rsrq_rx_0_data*0.0625-30);
        printf("inst_rsrq_rx_0_data=%f\n",inst_rsrq_rx_0_data);
        double inst_rsrq_rx_1_data = ((hex_data[start_cell+30]&0x03)<<8)|(hex_data[start_cell+31]);
        inst_rsrq_rx_1_data = (inst_rsrq_rx_1_data*0.0625-30);
        printf("inst_rsrq_rx_1_data=%f\n",inst_rsrq_rx_1_data);

        double inst_rssi_rx_0_data = ((hex_data[start_cell+34]&0x07)<<8)|(hex_data[start_cell+35]);
        inst_rssi_rx_0_data = (inst_rssi_rx_0_data*0.0625-110);
        printf("inst_rssi_rx_0_data=%f\n",inst_rssi_rx_0_data);
        double inst_rssi_rx_1_data = ((hex_data[start_cell+33]&0x3f)<<5)|((hex_data[start_cell+34]&0xf8)>>3);
        inst_rssi_rx_1_data = (inst_rssi_rx_1_data*0.0625-110);
        printf("inst_rssi_rx_1_data=%f\n",inst_rssi_rx_1_data);
    }
    printf("decode_B196 over!!!!\n");
}
