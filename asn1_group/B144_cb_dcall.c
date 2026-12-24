#include "decode_fail.h"
#include <stdio.h>
#include <stdint.h>
#include "change_byte_sequence.h"
#include "LTE-LL1-RACH-Tx-Report-S-H.h"
#include "host.h"

void convert_S_H_B144(uint8_t *hex_data, int *index)
{
    //version + skip0
    *index+=2;
    //current sfn sf
    convert_endianess(hex_data, index, 2);
    // preamble sequence / PRACH transmit power (signed 8 bits) / UL carrier index
    convert_endianess(hex_data, index, 2);
    hex_data[*index - 2] ^= 0x02; /* sign bit of prach transmit power: two's complement -> UPER offset */
    // DL carrier index / preamble format / cycle shift
    convert_endianess(hex_data, index, 2);
    // logical root / start RB / first RB
    convert_endianess(hex_data, index, 4);
    // Tx resampler data (signed 32 bits)
    convert_endianess(hex_data, index, 4);
    hex_data[*index - 4] ^= 0x80;
}

void decode_B144(uint8_t *hex_data, size_t length, int *index)
{
    LTE_LL1_RACH_Tx_Report_S_H_t  *t_S_H = 0;
    asn_dec_rval_t rval_S_H;

    /*S_H*/
    int start_S_H = *index;
    convert_S_H_B144(hex_data, index);
    int S_H_length = *index - start_S_H;

    rval_S_H = uper_decode(0, &asn_DEF_LTE_LL1_RACH_Tx_Report_S_H, (void **)&t_S_H, hex_data+start_S_H, S_H_length, 0, 0);
    if(rval_S_H.code != RC_OK) {
      printf("rval_S_H decode error\n");
      decode_fail();
    }
    xer_fprint(stdout, &asn_DEF_LTE_LL1_RACH_Tx_Report_S_H, t_S_H); 
    printf("decode_B144 over!!!!\n");
    printf("index=%d\n",*index);
}