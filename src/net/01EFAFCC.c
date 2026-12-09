/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern void func_01EFAA2C(void *p, s32 a1);
extern void func_01F0C090(char *arg0, s32 arg1);
extern void func_01EFA118(void *arg0, s8 arg1, s32 arg2);

extern char D_0019D240[];

/* Updates cursor column from saved offset and advances or scrolls down a line if past line end. */
void func_01EFAFCC(u8 *arg0) {
    s32 temp_v0;
    s32 temp_a1;

    temp_v0 = *(s32 *)(arg0 + 0xE0);
    *(s32 *)(arg0 + 0xD4) = temp_v0;
    if (temp_v0 < 0) {
        func_01F0C090(D_0019D240, 0x60F);
    }
    temp_a1 = *(s32 *)(arg0 + 0xF4);
    if (*(s16 *)(*(s32 *)(arg0 + 0x118) + temp_a1 * 0xC + 2) < *(s32 *)(arg0 + 0xE0)) {
        if (temp_a1 == *(s32 *)(arg0 + 0xF0) + *(s32 *)(arg0 + 0x100) - 1) {
            func_01EFA118(arg0, 0x7F, 1);
            return;
        }
        *(s32 *)(arg0 + 0xF4) = temp_a1 + 1;
        if (*(s32 *)(arg0 + 0xF4) >= *(s32 *)(arg0 + 0xBC)) {
            func_01F0C090(D_0019D240, 0x61A);
        }
        func_01EFAA2C(arg0, **(s32 **)(arg0 + 0x80));
    }
}
