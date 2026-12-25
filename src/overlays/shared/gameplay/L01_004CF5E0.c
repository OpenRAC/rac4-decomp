#include "common.h"
#include "names/level_01.h"

extern u8 *moby_array;
extern u8 *D_00222D30;
void func_L01_004CF658(u8 *entry, s32 arg);

// Run func_L01_004CF658 on every 0x100-byte entry of `moby_array`..D_00222D30 of type 0x2075.
void func_L01_004CF5E0(u8 arg0) {
    u8 *entry = moby_array;
    while (entry != D_00222D30) {
        if (*(s16 *)(entry + 0xBC) == 0x2075) {
            func_L01_004CF658(entry, arg0);
        }
        entry += 0x100;
    }
}
