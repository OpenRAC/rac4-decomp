/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 a;
    s32 pad[3];
} Ent16_46B918;

typedef struct {
    Ent16_46B918 e[64];
    s32 x400;
    s32 x404;
} Tbl_46B918;

typedef struct {
    s32 a;
    s32 pad[2];
} Ent12_46B918;

typedef struct {
    Ent12_46B918 e[64];
    s32 pad;
} Row_46B918;

extern s32 current_level;
s32 current_challenge_index = 0;
extern Tbl_46B918 D_002423A0;
extern Row_46B918 level_progress[];
extern s32 func_0045D348(void);
extern s32 reward_apply_falloff(s32, f32, f32, f32, f32);

/* Returns the experience an object is worth: its value at +0xB6, reduced once the current
   challenge has already paid out, and adds it to that challenge's total. In challenge mode
   returns the full value. */
s32 func_0046B918(u8 *moby) {
    s32 r;
    s32 earned;

    if (func_0045D348() != 0) {
        return *(u16 *)(moby + 0xB6);
    }
    earned = level_progress[(current_level - 1) % 20].e[current_challenge_index].a;
    r = reward_apply_falloff(*(u16 *)(moby + 0xB6), (f32)earned, (f32)D_002423A0.e[current_challenge_index].a,
                      (f32)D_002423A0.x400 / 100.0f, (f32)D_002423A0.x404 / 100.0f);
    level_progress[(current_level - 1) % 20].e[current_challenge_index].a += r;
    return r;
}
