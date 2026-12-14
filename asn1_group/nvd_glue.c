#include "nvd_glue.h"

/* Return value S_D_V_decode uses for each log code (same as the existing case in host.c). */
static int nvd_return_code(int logcode)
{
    switch (logcode)
    {
    case 0xB822: return 822;
    case 0xB823: return 823;
    case 0xB825: return 825;
    case 0xB840: return 840;
    case 0xB842: return 842;
    case 0xB84B: return 2123;
    case 0xB84D: return 2125;
    case 0xB860: return 2144;
    case 0xB868: return 2168;
    case 0xB871: return 2171;
    case 0xB881: return 2181;
    case 0xB883: return 883;
    case 0xB885: return 2181;
    case 0xB886: return 2182;
    case 0xB887: return 2183;
    case 0xB888: return 2184;
    case 0xB889: return 2185;
    case 0xB88A: return 2186;
    case 0xB890: return 2186;
    case 0xB896: return 896;
    case 0xB89B: return 2187;
    case 0xB89C: return 2188;
    case 0xB8A7: return 2186;
    case 0xB8DD: return 8;
    case 0xB96F: return 969;
    case 0xB97F: return 999;
    case 0xB992: return 992;
    default: return -1;
    }
}

int nvd_glue_decode(int logcode, int version_4B, uint8_t *hex_data, size_t file_size, int *index)
{
    int rc = nvd_return_code(logcode);
    if (rc == -1)
        return 0;   /* log codes dispatched in host.c itself (e.g. 0xB16C) */
    if (!nvd_decode(logcode, (uint32_t)version_4B, hex_data, file_size, index))
        return 0;
    return rc;
}
