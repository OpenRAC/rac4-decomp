#include "common.h"
#include "names/level_01.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern u8 *moby_array;
extern u8 *moby_array_end;
extern u8 *D_0026A4F8[];

// Collects every 0x100-byte object whose type has a table-0x15 callback into D_0026A4F8.
void func_L01_00586160(void) {
    u8 *obj = moby_array;
    u8 **out;

    if (obj < moby_array_end) {
        out = D_0026A4F8;
        do {
            if (func_L00_005DEBD0(*(s16 *)(obj + 0xBC), 0x15, 4) != 0) {
                *out++ = obj;
            }
            obj += 0x100;
        } while (obj < moby_array_end);
    }
}
