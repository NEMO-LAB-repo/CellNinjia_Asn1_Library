#include <stdio.h>
#include "nvd_host.h"

int nvd_decode(int logcode, uint32_t version, uint8_t *hex_data, size_t length, int *index)
{
    if (logcode == 0xB139 && version == 161u) { decode_NVD_B139_v161(hex_data, length, index); return 1; }
    if (logcode == 0xB16C && version == 48u) { decode_NVD_B16C_v48(hex_data, length, index); return 1; }
    if (logcode == 0xB822 && version == 131072u) { decode_NVD_B822_v131072(hex_data, length, index); return 1; }
    if (logcode == 0xB822 && version == 3u) { decode_NVD_B822_v3(hex_data, length, index); return 1; }
    if (logcode == 0xB823 && version == 196608u) { decode_NVD_B823_v196608(hex_data, length, index); return 1; }
    if (logcode == 0xB825 && version == 131072u) { decode_NVD_B825_v131072(hex_data, length, index); return 1; }
    if (logcode == 0xB825 && version == 196611u) { decode_NVD_B825_v196611(hex_data, length, index); return 1; }
    if (logcode == 0xB840 && version == 131073u) { decode_NVD_B840_v131073(hex_data, length, index); return 1; }
    if (logcode == 0xB840 && version == 196608u) { decode_NVD_B840_v196608(hex_data, length, index); return 1; }
    if (logcode == 0xB842 && version == 6u) { decode_NVD_B842_v6(hex_data, length, index); return 1; }
    if (logcode == 0xB84B && version == 131073u) { decode_NVD_B84B_v131073(hex_data, length, index); return 1; }
    if (logcode == 0xB84B && version == 196609u) { decode_NVD_B84B_v196609(hex_data, length, index); return 1; }
    if (logcode == 0xB84D && version == 4u) { decode_NVD_B84D_v4(hex_data, length, index); return 1; }
    if (logcode == 0xB860 && version == 131074u) { decode_NVD_B860_v131074(hex_data, length, index); return 1; }
    if (logcode == 0xB860 && version == 196611u) { decode_NVD_B860_v196611(hex_data, length, index); return 1; }
    if (logcode == 0xB868 && version == 131072u) { decode_NVD_B868_v131072(hex_data, length, index); return 1; }
    if (logcode == 0xB868 && version == 196609u) { decode_NVD_B868_v196609(hex_data, length, index); return 1; }
    if (logcode == 0xB871 && version == 131073u) { decode_NVD_B871_v131073(hex_data, length, index); return 1; }
    if (logcode == 0xB871 && version == 196612u) { decode_NVD_B871_v196612(hex_data, length, index); return 1; }
    if (logcode == 0xB881 && version == 131073u) { decode_NVD_B881_v131073(hex_data, length, index); return 1; }
    if (logcode == 0xB881 && version == 131074u) { decode_NVD_B881_v131074(hex_data, length, index); return 1; }
    if (logcode == 0xB883 && version == 131083u) { decode_NVD_B883_v131083(hex_data, length, index); return 1; }
    if (logcode == 0xB883 && version == 131089u) { decode_NVD_B883_v131089(hex_data, length, index); return 1; }
    if (logcode == 0xB885 && version == 131084u) { decode_NVD_B885_v131084(hex_data, length, index); return 1; }
    if (logcode == 0xB886 && version == 131075u) { decode_NVD_B886_v131075(hex_data, length, index); return 1; }
    if (logcode == 0xB886 && version == 131077u) { decode_NVD_B886_v131077(hex_data, length, index); return 1; }
    if (logcode == 0xB886 && version == 196610u) { decode_NVD_B886_v196610(hex_data, length, index); return 1; }
    if (logcode == 0xB887 && version == 131077u) { decode_NVD_B887_v131077(hex_data, length, index); return 1; }
    if (logcode == 0xB888 && version == 131074u) { decode_NVD_B888_v131074(hex_data, length, index); return 1; }
    if (logcode == 0xB889 && version == 131073u) { decode_NVD_B889_v131073(hex_data, length, index); return 1; }
    if (logcode == 0xB88A && version == 131079u) { decode_NVD_B88A_v131079(hex_data, length, index); return 1; }
    if (logcode == 0xB88A && version == 131081u) { decode_NVD_B88A_v131081(hex_data, length, index); return 1; }
    if (logcode == 0xB890 && version == 131074u) { decode_NVD_B890_v131074(hex_data, length, index); return 1; }
    if (logcode == 0xB890 && version == 196613u) { decode_NVD_B890_v196613(hex_data, length, index); return 1; }
    if (logcode == 0xB896 && version == 131072u) { decode_NVD_B896_v131072(hex_data, length, index); return 1; }
    if (logcode == 0xB89B && version == 131074u) { decode_NVD_B89B_v131074(hex_data, length, index); return 1; }
    if (logcode == 0xB89C && version == 196608u) { decode_NVD_B89C_v196608(hex_data, length, index); return 1; }
    if (logcode == 0xB8A7 && version == 131075u) { decode_NVD_B8A7_v131075(hex_data, length, index); return 1; }
    if (logcode == 0xB8DD && version == 131080u) { decode_NVD_B8DD_v131080(hex_data, length, index); return 1; }
    if (logcode == 0xB96F && version == 131073u) { decode_NVD_B96F_v131073(hex_data, length, index); return 1; }
    if (logcode == 0xB97F && version == 131079u) { decode_NVD_B97F_v131079(hex_data, length, index); return 1; }
    if (logcode == 0xB97F && version == 131080u) { decode_NVD_B97F_v131080(hex_data, length, index); return 1; }
    if (logcode == 0xB992 && version == 131074u) { decode_NVD_B992_v131074(hex_data, length, index); return 1; }
    return 0;
}
