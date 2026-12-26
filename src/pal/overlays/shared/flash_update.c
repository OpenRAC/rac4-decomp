#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 D_00222B98;

extern void moby_delete_pal(void *);
extern s32 timer_tick_byte(void *);
extern s32 rand_int_pal(s32, s32);
extern void callback_list_append_pal(void *, void (*)(), s32);
extern void flash_draw();

void flash_update(u8 *arg0) {
    u8 *v;
    u8 *t;

    v = *(u8 **)(arg0 + 0xAC);
    *(u16 *)(arg0 + 0x6A) += 1;
    if (arg0 == NULL || arg0[0x20] == 0xFE || arg0[0x20] == 0xFD
        || (t = *(u8 **)(arg0 + 0xB8)) == NULL || t[0x20] == 0xFE || t[0x20] == 0xFD
        || *(u16 *)(arg0 + 0x6A) >= *(s16 *)(v + 0xC)) {
        moby_delete_pal(arg0);
        return;
    }
    if (timer_tick_byte(v + 0xF) != 0) {
        v[0xE] ^= 1;
        v[0xF] = rand_int_pal(2, 3);
    }
    callback_list_append_pal(&D_00222B98, flash_draw, (s32)arg0);
}
