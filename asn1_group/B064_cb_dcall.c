#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "change_byte_sequence.h"
#include "LTE-MAC-Ul-Transport-Block-S-H.h"
#include "LTE-MAC-Ul-Transport-Block-Subpkt-H.h"
#include "LTE-MAC-Ul-Transport-Block-Sample-H.h"
#include "LTE-MAC-Ul-Transport-Block-Sample-H-v7.h"
#include "B064_cb_dcall.h"

void convert_S_H_B064(uint8_t *hex_data, int *index)
{
    *index += 4;
}

void convert_Subpkt_H_B064(uint8_t *hex_data, int *index)
{
    *index += 2;
    convert_endianess(hex_data, index, 2);
    *index += 1;
}

void convert_Sample_H_B064(uint8_t *hex_data, int *index)
{
    *index += 4;
    convert_endianess(hex_data, index, 2);
    convert_endianess(hex_data, index, 2);
    *index += 1;
    convert_endianess(hex_data, index, 2);
    *index += 3;
}

void getBsrEventString(int num, char *output) {
    switch (num) {
        case 0:
            strcpy(output, "none");
            break;
        case 1:
            strcpy(output, "periodic");
            break;
        case 2:
            strcpy(output, "high-data-arrival");
            break;
        case 3:
            strcpy(output, "robustness-bsr");
            break;
        default:
            strcpy(output, "invalid");
            break;
    }
}
void getBsrTrigString(int num, char *output) {
    switch (num) {
        case 0:
            strcpy(output, "no-bsr");
            break;
        case 1:
            strcpy(output, "cacelled");
            break;
        case 2:
            strcpy(output, "l-bsr");
            break;
        case 3:
            strcpy(output, "s-bsr");
            break;
        case 4:
            strcpy(output, "pad-l-bsr");
            break;
        case 5:
            strcpy(output, "pad-s-bsr");
            break;
        case 6:
            strcpy(output, "pad-t-bsr");
            break;
        default:
            strcpy(output, "invalid");
            break;
    }
}

/* Print the MAC sub-headers of one UL transport block (LTE MAC, 36.321 6.1.2) the way the text log shows them:
 * one entry per sub-header (E bit, LCID, fixed-size flag; for a variable-size SDU that is not the last one also the
 * F bit and the length: F=0 -> 7-bit length; F=1 -> the text log prints the 15-bit length split as "7BitsLen" =
 * upper 7 bits and "15BitsLen" = lower 8 bits, and we print both the same way plus the combined length), then the
 * remaining header bytes (MAC control element contents) as "un-decoded fields". */
static void print_mac_subheaders_B064(const uint8_t *h, int hdrlen)
{
    int i = 0;
    printf("<LTE-MAC-Ul-Transport-Block-Processed-Hdr>\n");
    while (i < hdrlen)
    {
        int e = (h[i] >> 5) & 1;
        int lcid = h[i] & 31;
        int fixed = lcid <= 10 ? 0 : 1;
        i++;
        printf("    <subheader>\n");
        printf("        <ebit>%d</ebit>\n", e);
        printf("        <lcid-data>%d</lcid-data>\n", lcid);
        printf("        <lc-fixedid-type>%d</lc-fixedid-type>\n", fixed);
        if (!fixed && e == 1 && i < hdrlen)
        {
            int f = (h[i] >> 7) & 1;
            printf("        <fbit>%d</fbit>\n", f);
            if (f == 0)
            {
                printf("        <len-7bits>%d</len-7bits>\n", h[i] & 127);
                i += 1;
            }
            else if (i + 1 < hdrlen)
            {
                printf("        <len-7bits>%d</len-7bits>\n", h[i] & 127);
                printf("        <len-15bits>%d</len-15bits>\n", h[i + 1]);
                printf("        <length>%d</length>\n", ((h[i] & 127) << 8) | h[i + 1]);
                i += 2;
            }
            else
            {
                i = hdrlen;
            }
        }
        printf("    </subheader>\n");
        if (e == 0)
            break;
    }
    if (i < hdrlen)
    {
        printf("    <un-decoded-fields>");
        for (int k = i; k < hdrlen; k++)
            printf("%02X", h[k]);
        printf("</un-decoded-fields>\n");
    }
    printf("</LTE-MAC-Ul-Transport-Block-Processed-Hdr>\n");
}

/* UL Transport Block samples of subpacket version 7: 13-byte sample header followed by hdr-len bytes of MAC header.
 * Every read is bounded by the end of the subpacket; a bad sample stops this subpacket only. */
static void decode_samples_v7_B064(uint8_t *hex_data, int *index, int end, int num_samples)
{
    for (int j = 0; j < num_samples; j++)
    {
        int start = *index;
        LTE_MAC_Ul_Transport_Block_Sample_H_v7_t *t = 0;
        asn_dec_rval_t rval;
        if (start + 13 > end || start + 13 + hex_data[start + 12] > end)
        {
            printf("decode error: B064 sample %d out of the subpacket\n", j);
            return;
        }
        printf("Samples [%d]\n", j);
        *index += 3;
        convert_endianess(hex_data, index, 2);   /* SFN, sub-FN */
        convert_endianess(hex_data, index, 2);   /* grant */
        *index += 1;
        convert_endianess(hex_data, index, 2);   /* padding */
        *index += 3;
        rval = uper_decode(0, &asn_DEF_LTE_MAC_Ul_Transport_Block_Sample_H_v7, (void **)&t, hex_data + start, 13, 0, 0);
        if (rval.code != RC_OK)
        {
            printf("decode error: B064 sample %d\n", j);
            ASN_STRUCT_FREE(asn_DEF_LTE_MAC_Ul_Transport_Block_Sample_H_v7, t);
            return;
        }
        xer_fprint(stdout, &asn_DEF_LTE_MAC_Ul_Transport_Block_Sample_H_v7, t);
        print_mac_subheaders_B064(hex_data + *index, (int)t->hdr_len);
        *index += (int)t->hdr_len;
        ASN_STRUCT_FREE(asn_DEF_LTE_MAC_Ul_Transport_Block_Sample_H_v7, t);
    }
}

void decode_B064(uint8_t *hex_data, size_t length, int *index, uint64_t time_in_us_total, uint16_t logcode)
{
    LTE_MAC_Ul_Transport_Block_S_H_t *t_S_H = 0;
    asn_dec_rval_t rval_S_H;
    LTE_MAC_Ul_Transport_Block_Subpkt_H_t *t_Subpkt_H = 0;
    asn_dec_rval_t rval_Subpkt_H;
    LTE_MAC_Ul_Transport_Block_Sample_H_t *t_Sample_H = 0;
    asn_dec_rval_t rval_Sample_H;
    (void)time_in_us_total; (void)logcode;

    /*S_H*/
    int start_S_H = *index;
    if ((size_t)start_S_H + 4 > length)
    {
        printf("decode error: B064 packet too short\n");
        return;
    }
    convert_S_H_B064(hex_data, index);
    int S_H_length = *index - start_S_H;

    rval_S_H = uper_decode(0, &asn_DEF_LTE_MAC_Ul_Transport_Block_S_H, (void **)&t_S_H, hex_data + start_S_H, S_H_length, 0, 0);
    if (rval_S_H.code != RC_OK)
    {
        printf("rval_S_H decode error\n");
        return;
    }
    xer_fprint(stdout, &asn_DEF_LTE_MAC_Ul_Transport_Block_S_H, t_S_H);

    for (int i = 0; i < t_S_H->num_subpkt; i++)
    {
        /* Subpacket header: id, version, size (whole subpacket incl. header and alignment padding), num samples */
        int start_Subpkt_H = *index;
        if ((size_t)start_Subpkt_H + 5 > length)
        {
            printf("decode error: B064 subpacket header out of range\n");
            break;
        }
        convert_Subpkt_H_B064(hex_data, index);
        int Subpkt_H_length = *index - start_Subpkt_H;

        rval_Subpkt_H = uper_decode(0, &asn_DEF_LTE_MAC_Ul_Transport_Block_Subpkt_H, (void **)&t_Subpkt_H, hex_data + start_Subpkt_H, Subpkt_H_length, 0, 0);
        if (rval_Subpkt_H.code != RC_OK)
        {
            printf("rval_Subpkt_H decode error\n");
            break;
        }
        xer_fprint(stdout, &asn_DEF_LTE_MAC_Ul_Transport_Block_Subpkt_H, t_Subpkt_H);
        int subpkt_size = t_Subpkt_H->subpacket_size;
        int num_samples = t_Subpkt_H->num_samples;

        if (t_Subpkt_H->subpacket_version == 7)
        {
            int end = start_Subpkt_H + subpkt_size;
            if (subpkt_size < 5 || (size_t)end > length)
            {
                printf("decode error: B064 subpacket size out of range\n");
                break;
            }
            decode_samples_v7_B064(hex_data, index, end, num_samples);
            *index = end;
            continue;
        }

        for (int j = 0; j < num_samples; j++)
        {
            printf("Samples [%d]\n", j);
            int start_Sample_H = *index;
            if ((size_t)start_Sample_H + 14 > length || (size_t)start_Sample_H + 14 + hex_data[start_Sample_H + 13] > length)
            {
                printf("decode error: B064 sample out of range\n");
                return;
            }
            convert_Sample_H_B064(hex_data, index);
            int Sample_H_length = *index - start_Sample_H;

            rval_Sample_H = uper_decode(0, &asn_DEF_LTE_MAC_Ul_Transport_Block_Sample_H, (void **)&t_Sample_H, hex_data + start_Sample_H, Sample_H_length, 0, 0);
            if (rval_Sample_H.code != RC_OK)
            {
                printf("rval_Sample_H decode error\n");
                break;   /* unknown subpacket layout: go on with the next subpacket */
            }
            xer_fprint(stdout, &asn_DEF_LTE_MAC_Ul_Transport_Block_Sample_H, t_Sample_H);

            /* MAC header of the transport block (hdr-len bytes) */
            int hdrlen = t_Sample_H->hdr_len;
            print_mac_subheaders_B064(hex_data + *index, hdrlen);
            *index += hdrlen;
        }
        /* skip the alignment padding at the end of the subpacket */
        if (subpkt_size >= *index - start_Subpkt_H && (size_t)start_Subpkt_H + subpkt_size <= length)
            *index = start_Subpkt_H + subpkt_size;
    }
    printf("B064 over!!!!\n");
}
