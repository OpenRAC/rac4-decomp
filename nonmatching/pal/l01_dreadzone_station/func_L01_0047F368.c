/* PAL SCES_532.85 near miss.
 * BYTES 12/136. The writes at offsets 0x18, 8, 0x1C, and 0 are interleaved differently.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_0047F368 nonmatching/pal/l01_dreadzone_station/func_L01_0047F368.c --diff
 */
#include "common.h"

s32 D_L01_00221B00 = 0x00221AF0;
s32 D_L01_00221B04 = 0x7F804020;
s32 D_L01_00221B08 = 0x00804020;
s64 D_L01_00221B10 = 0;
s64 D_L01_00221B18 = 0;
s64 D_L01_00221B20 = 0;

extern void func_L01_0058CDE8(u8 *obj);
extern void func_L01_00516098(u8 *obj);

/* Initialise a station block the first time, then always run the second update. */
void func_L01_0047F368(u8 *obj)
{
    u8 *block;

    block = *(u8 **)(obj + 0xAC);
    if (obj[0x20] == 0) {
        obj[0x20] = 1;
        *(void **)(block + 0x14) = &D_L01_00221B10;
        *(void **)(block + 0x10) = &D_L01_00221B18;
        *(s32 *)(block + 0xC) = 1;
        *(s32 *)(block + 0x4) = D_L01_00221B00;
        *(s32 *)(block + 0x18) = D_L01_00221B04;
        *(void **)(block + 0x8) = &D_L01_00221B20;
        *(s32 *)(block + 0x1C) = D_L01_00221B08;
        *(s32 *)(block + 0x0) = 0;
        *(s32 *)(block + 0x20) = D_L01_00221B04;
        func_L01_0058CDE8(obj);
    }
    func_L01_00516098(obj);
}
