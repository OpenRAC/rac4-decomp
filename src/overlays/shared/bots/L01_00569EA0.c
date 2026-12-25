/* cflags: -fno-schedule-insns */
#include "common.h"
/* Resets a small record: its first float to pi/2 and the rest to zero. */
void func_L01_00569EA0(void *record) {
    if (record != NULL) {
        (*(s32 *)((u8 *)(record) + 4)) = 0;
        (*(f32 *)((u8 *)(record) + 0)) = 1.5707964f;
        (*(s8 *)((u8 *)(record) + 0x12)) = 0;
        (*(s8 *)((u8 *)(record) + 0x13)) = 0;
        (*(s16 *)((u8 *)(record) + 0x10)) = 0;
        (*(s32 *)((u8 *)(record) + 8)) = 0;
    }
}
