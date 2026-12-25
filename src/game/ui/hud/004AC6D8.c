#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    u8 pad8[0x14];
} Type1;

typedef struct {
    u8 pad0[0xC];
    u8 fC;
    u8 padD[3];
} Type2;

extern Type1 map_marks[];
extern Type2 D_003D1848[];
extern s32 is_online_game;
extern u8 *match_setup_l00;

extern s32 gui_context_current(void);
extern void *local_hero_get(s32 arg0);
extern s32 func_00512748(u8 *arg0);

/* Returns 0 if entry arg0 of `map_marks` is -1 or its D_003D1848 record lacks bit 0x10, 1 unless `is_online_game` and byte 0x1A9 of `match_setup_l00` are both 1, else id 0x13/id 2 per the +4 word and object word 0x2EE8. */
s64 func_004AC6D8(s32 arg0) {
    s64 mode;
    s64 ret;
    s32 byte1A9;
    u8 *hero;

    if (map_marks[arg0].f0 == -1 || !((D_003D1848 + map_marks[arg0].f0)->fC & 0x10)) {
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
                s32 t = map_marks[arg0].f0 == 0x13;
                ret = t;
            }
        } else {
            if (map_marks[arg0].f4 != func_00512748(hero)) {
                s32 t = map_marks[arg0].f0 == 2;
                ret = t;
            }
        }
        return ret;
    }
    return 1;
}
