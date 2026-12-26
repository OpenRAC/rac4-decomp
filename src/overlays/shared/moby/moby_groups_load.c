#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 moby_group_lists[];
extern u8 D_004C8F48[];
extern void func_L00_005BCCA8(s32, void *, s32);
s32 moby_group_index_limit = 0;

/* Copies the level's moby group lists and remaps each member to its moby index, dropping missing
   ones, flagging the last kept entry and recording used group slots. */
void moby_groups_load(s32 *source, s32 *arena_pos, s32 *index_map) {
    s32 group_count;
    s32 extra;
    s32 *cur;
    s32 *src;
    s32 base;
    s32 i;
    s32 val;
    u16 *p;
    s16 *dst;
    s32 w;
    s32 end;
    s32 e;

    cur = source + 4;
    extra = source[1];
    base = arena_pos[0];
    group_count = source[0];
    src = cur + group_count;
    arena_pos[0] = (base + extra + 0x3F) & 0xFFFFFFC0;
    if (extra != 0) {
        func_L00_005BCCA8(base, src, extra);
    }
    for (i = 0; i < group_count; i++, cur++) {
        if (cur[0] >= 0 && D_004C8F48[i] == 0) {
            val = base + cur[0];
            moby_group_lists[i] = val;
            if (moby_group_index_limit < i + 1) {
                moby_group_index_limit = i + 1;
            }
            p = (u16 *)val;
            dst = (s16 *)val;
            for (;;) {
                e = *(s16 *)p;
                w = ((s16 *)*index_map)[*p & 0x7FFF];
                end = e & 0x8000;
                if (w >= 0) {
                    *dst++ = w;
                }
                if (end) {
                    if (moby_group_lists[i] < (s32)dst) {
                        dst[-1] |= 0x8000;
                    } else {
                        moby_group_lists[i] = 0;
                    }
                    goto next;
                }
                p++;
            }
        next:;
        }
    }
}
