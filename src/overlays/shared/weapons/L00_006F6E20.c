#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern void (*D_0036C6F0[])(void *, u128, s32);

/* Calls the handler for the shot's kind, if there is one, with the shot, a 16-byte position and
   an extra argument. */
void func_L00_006F6E20(u128 *position, u8 *shot, s32 target) {
    void (*handler)(void *, u128, s32) = D_0036C6F0[*(s16 *)(shot + 0xC)];
    if (handler != 0) {
        handler(shot, *position, target);
    }
}
