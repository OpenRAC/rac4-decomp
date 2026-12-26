#include "common.h"
#include "names/level_04.h"
#include "names/levels.h"

extern void func_L00_005BCAE0(void *, s32, s32);
extern void func_L00_005DD4A0(void *);
extern void func_L00_005DDDE8(void *, s32, void *);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern s32 door_spawn_flat_part();
extern s32 moby_array_short;

/* Builds two entries from table ids, then enters state one. */
void door_init_flat_parts(u8 *object) {
    u8 *state = *(u8 **)(object + 0xAC);
    s32 *ids;
    s32 *out;
    u8 *buf;
    u8 *e;
    s32 i;
    if (*(s32 *)state == -1 || (out = (s32 *)(state + 8), *(s32 *)(state + 4) == -1)) {
        func_L00_005DD4A0(object);
        return;
    }
    buf = state + 0x10;
    ids = (s32 *)state;
    i = 1;
    do {
        e = (u8 *)(moby_array_short + (*ids << 8));
        ids++;
        func_L00_005BCAE0(buf, 0, 0x40);
        i--;
        func_L00_005DDDE8(e, 0, buf);
        buf += 0x40;
        *out = door_spawn_flat_part(e);
        out++;
    } while (i >= 0);
    *(s32 *)(state + 0x94) = 1;
    moby_set_state_level(object, 1, -1);
}
