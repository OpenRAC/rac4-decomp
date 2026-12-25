/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game.h"

s32 func_004DF0F8(void *);
s32 func_004DF2B8(void *);

extern void *D_221CF0_[];

/* Draws one sky shell, using the textured path when bit 0 of its flags is set. */
void sky_draw_shell(s32 shell) {
    void *ptr;
    void *data;
    u16 flag;

    ptr = D_221CF0_[0];
    if (shell < *(s16 *)((u8 *)ptr + 0x6)) {
        data = *(void **)((u8 *)ptr + (shell << 2) + 0x20);
        flag = *(u16 *)((u8 *)data + 0x2);
        if (flag & 1) {
            func_004DF2B8(data);
        } else {
            func_004DF0F8(data);
        }
    }
}
