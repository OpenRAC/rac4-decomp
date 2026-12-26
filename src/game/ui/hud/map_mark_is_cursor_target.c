#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s16 kind;
    s16 f2;
    s32 f4;
    u8 pad8[0x14];
} MapMark;

typedef struct {
    u8 pad0[0xC];
    u8 flags;
    u8 padD[3];
} Type2;

extern MapMark map_marks[];
extern Type2 map_mark_kinds[];
extern s32 is_online_game;
extern u8 *match_setup_l00;

extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 func_00512748(u8 *arg0);

/* Returns 0 if entry arg0 of `map_marks` is -1 or its `map_mark_kinds` record lacks bit 0x10, 1 unless `is_online_game` and byte 0x1A9 of `match_setup_l00` are both 1, else id 0x13/id 2 per the +4 word and object word 0x2EE8. */
s64 map_mark_is_cursor_target(s32 arg0) {
    s64 mode;
    s64 ret;
    s32 byte1A9;
    u8 *hero;

    if (map_marks[arg0].kind == -1 || !((map_mark_kinds + map_marks[arg0].kind)->flags & 0x10)) {
        return 0;
    }
    mode = is_online_game;
    if (mode != 1) {
        return 1;
    }
    byte1A9 = match_setup_l00[0x1A9];
    hero = local_hero_get(gui_context_current());
    if (byte1A9 == mode) {
        ret = 0;
        if (*(s32 *)(hero + 0x2EE8) != 0) {
            if (map_marks[arg0].f4 == func_00512748(hero)) {
                s32 t = map_marks[arg0].kind == 0x13;
                ret = t;
            }
        } else {
            if (map_marks[arg0].f4 != func_00512748(hero)) {
                s32 t = map_marks[arg0].kind == 2;
                ret = t;
            }
        }
        return ret;
    }
    return 1;
}
