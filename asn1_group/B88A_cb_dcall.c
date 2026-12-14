#include <stdio.h>
#include <stdint.h>
#include "change_byte_sequence.h"
#include "host.h"
#include "NR5G-MAC-RACH-Attempt-S-H.h"

void convert_S_H_B88A(uint8_t *hex_data, int *index)
{
    convert_endianess(hex_data, index, 4);
    *index+=48;
    convert_endianess(hex_data, index, 2);
    *index+=6;
    convert_endianess(hex_data, index, 2);
    *index+=2;
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
    *index+=2;
    convert_endianess(hex_data, index, 2);
    *index+=2;
    convert_endianess(hex_data, index, 2);
    *index+=14;
    convert_endianess(hex_data, index, 2);
    *index+=2;
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
    *index+=16;                               /* TA, 11 bytes, RAID received, 3 spare */
    /* Msg3 */
    convert_endianess(hex_data, index, 2);    /* time */
    *index+=2;
    convert_endianess(hex_data, index, 4);    /* grant raw */
    convert_endianess(hex_data, index, 2);    /* grant bytes */
    *index+=14;                               /* HARQ ID, spare, MAC PDU (12) */
    /* Msg4 */
    convert_endianess(hex_data, index, 2);
    *index+=2;
    convert_endianess(hex_data, index, 2);    /* contention resolution start */
    *index+=2;
    convert_endianess(hex_data, index, 2);    /* contention resolution end */
    *index+=2;
    convert_endianess(hex_data, index, 2);    /* C-RNTI */
    *index+=2;
}

void decode_NR5G_MAC_RACH_Attempt_v196616(uint8_t *hex_data, size_t length, int *index)
{
    NR5G_MAC_RACH_Attempt_S_H_t *t_S_H = 0;
    asn_dec_rval_t rval_S_H;

    /*S-H*/
    int start_S_H = *index;
    convert_S_H_B88A(hex_data, index);
    int S_H_length = *index - start_S_H;

    rval_S_H = uper_decode(0, &asn_DEF_NR5G_MAC_RACH_Attempt_S_H, (void **)&t_S_H, hex_data + start_S_H, S_H_length, 0, 0);
    if (rval_S_H.code != RC_OK)
    {
        printf("rval_S_H decode error\n");
        return;
    }
    /* print only the messages flagged in the RACH MSG bitmask (bit0 Msg1 .. bit3 Msg4) */
    long mask = t_S_H->header.rach_msg_bitmask;
    xer_fprint(stdout, &asn_DEF_RACH_Header_B88A, &t_S_H->header);
    if (mask & 1)
    {
        xer_fprint(stdout, &asn_DEF_RACH_Msg1, &t_S_H->rach_msg1);
        xer_fprint(stdout, &asn_DEF_RAR_Window_Start, &t_S_H->rar_window_start);
        xer_fprint(stdout, &asn_DEF_RAR_Window_End, &t_S_H->rar_window_end);
    }
    if (mask & 2) xer_fprint(stdout, &asn_DEF_RACH_Msg2, &t_S_H->rach_msg2);
    if (mask & 4) xer_fprint(stdout, &asn_DEF_RACH_Msg3_B88A, &t_S_H->rach_msg3);
    if (mask & 8) xer_fprint(stdout, &asn_DEF_RACH_Msg4_B88A, &t_S_H->rach_msg4);

    printf("decode_B88A over!!!\n");
}