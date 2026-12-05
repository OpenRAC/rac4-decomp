/* PAL SCES_532.85 near miss.
 * BYTES 48/144. The same case 0xF delay-slot scheduling as func_L01_00506E00, with four different tables.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_00509318 nonmatching/pal/l01_dreadzone_station/func_L01_00509318.c --diff
 */
#include "common.h"

s32 D_L01_002227F0 = 0;
s64 D_L01_002227F8 = 0;
extern u8 D_L01_003AC048[];
extern u8 D_L01_00223EC8[];

/* Map a station kind to its table and the table's byte size. */
void *func_L01_00509318(void *obj, s32 kind, s32 *size)
{
    if (kind == 0xE) {
        goto wide;
    }
    if (kind >= 0xF) {
        goto high;
    }
    if (kind == 0xD) {
        goto narrow;
    }
    goto none;
high:
    if (kind == 0xF) {
        goto mid;
    }
    if (kind == 0x14) {
        goto pair;
    }
    goto none;
wide:
    *size = 0x1C;
    return D_L01_003AC048;
narrow:
    *size = 4;
    return &D_L01_002227F0;
mid:
    *size = 0x10;
    return D_L01_00223EC8;
pair:
    *size = 8;
    return &D_L01_002227F8;
none:
    return NULL;
}
