#ifndef NVD_HOST_H
#define NVD_HOST_H
#include <stdint.h>
#include <stddef.h>
int decode_NVD_B139_v161(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B16C_v48(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B822_v131072(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B822_v3(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B823_v196608(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B825_v131072(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B825_v196611(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B840_v131073(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B840_v196608(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B842_v6(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B84B_v131073(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B84B_v196609(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B84D_v4(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B860_v131074(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B860_v196611(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B868_v131072(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B868_v196609(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B871_v131073(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B871_v196612(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B881_v131073(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B881_v131074(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B883_v131083(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B883_v131089(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B885_v131084(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B886_v131075(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B886_v131077(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B886_v196610(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B887_v131077(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B888_v131074(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B889_v131073(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B88A_v131079(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B88A_v131081(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B890_v131074(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B890_v196613(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B896_v131072(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B89B_v131074(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B89C_v196608(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B8A7_v131075(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B8DD_v131080(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B96F_v131073(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B97F_v131079(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B97F_v131080(uint8_t *hex_data, size_t length, int *index);
int decode_NVD_B992_v131074(uint8_t *hex_data, size_t length, int *index);
/* returns 1 if (logcode, version) has a new-version decoder here, 0 otherwise */
int nvd_decode(int logcode, uint32_t version, uint8_t *hex_data, size_t length, int *index);
#endif
