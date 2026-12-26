#include "common.h"
#include "names/game.h"

extern void *local_hero_get(s32);
extern u8 D_0021EE18;

/* Check a flag; if set, return 0; if clear, call function and check a field's bit. */
s32 ui_player_pad_is_ready(s32 arg0) {
    void *temp;
    void *ptr;
    u8 byte;

    if (D_0021EE18 != 0) {
        return 0;
    }

    temp = local_hero_get(arg0);
    ptr = *(void **)((char *)temp + 0x2F00);
    byte = *(u8 *)((char *)ptr + 0x551);
    byte ^= 1;
    return byte != 0;
}
