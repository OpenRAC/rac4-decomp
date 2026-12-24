/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"

typedef struct {
    u8 pad0[0x80];
    s32 *f80;
} Type1;

extern f32 func_01EFB224(u8 *a0, s32 a1, u8 *a2, s32 a3, s32 a4);
extern void func_01F0C090(char *arg0, s32 arg1);
extern char D_0019D2C0[];

/* Steps the end index back until the measured chunk fits under the limit; returns that index. */
s32 func_01EFB540__pal(Type1 *o, u8 *s, s32 start, s32 end, f32 limit) {
    while (limit < func_01EFB224((u8 *)o, *o->f80, s, start, end)) {
        end--;
        if (end < start) {
            func_01F0C090(D_0019D2C0, 0x7C9);
        }
    }
    return end;
}
