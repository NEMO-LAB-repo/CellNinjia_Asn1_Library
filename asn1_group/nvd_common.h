#ifndef NVD_COMMON_H
#define NVD_COMMON_H
#include <stdint.h>
#include <stddef.h>
#include "asn_application.h"
#include "per_decoder.h"

/* Read a little-endian bitfield (LSB-first numbering) from an unconverted buffer. */
uint64_t nvd_get_le_bits(const uint8_t *buf, int bit_off, int width);
/* uper_decode one converted chunk, print it as XER, free it. Returns 0 on success. */
int nvd_decode_print(asn_TYPE_descriptor_t *td, const uint8_t *buf, size_t len);
#endif
