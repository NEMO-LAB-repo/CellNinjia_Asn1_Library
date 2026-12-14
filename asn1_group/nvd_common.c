#include <stdio.h>
#include "nvd_common.h"

uint64_t nvd_get_le_bits(const uint8_t *buf, int bit_off, int width)
{
    uint64_t v = 0;
    for (int i = 0; i < width; i++) {
        int b = bit_off + i;
        if (buf[b >> 3] & (1u << (b & 7)))
            v |= (uint64_t)1 << i;
    }
    return v;
}

int nvd_decode_print(asn_TYPE_descriptor_t *td, const uint8_t *buf, size_t len)
{
    void *t = 0;
    asn_dec_rval_t rv = uper_decode(0, td, &t, buf, len, 0, 0);
    if (rv.code != RC_OK) {
        printf("uper decode error in %s\n", td->name);
        ASN_STRUCT_FREE(*td, t);
        return -1;
    }
    xer_fprint(stdout, td, t);
    ASN_STRUCT_FREE(*td, t);
    return 0;
}
