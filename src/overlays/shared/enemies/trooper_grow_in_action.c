#include "common.h"
#include "names/game.h"
#include "names/levels.h"
typedef struct TrooperVars {
    char _p0[0xF0]; s32 fF0; s32 fF4; char _p1[0x13C - 0xF8]; s32 f13C;
    char _p2[0x2B1 - 0x140];
    u8 f2B1;
} TrooperVars;
typedef struct MobyClass { char _p[0x10]; s32 collision; char _q[0x10]; f32 scale; } MobyClass;
typedef struct Moby {
    char _p0[0x24]; MobyClass *class_data; char _p1[0x70 - 0x28]; f32 scale; char _p2[0x98 - 0x74]; s32 collision;
    char _p3[0xAC - 0x9C]; TrooperVars *vars;
} Moby;
extern s32 timer_tick_short(void *);
extern void moby_jump_sync_anim(void *, f32, f32, f32);
/* Action handler for appearing: turns collision off for 5 frames and grows the moby towards 0.85
   of its class scale; the end restores both. */
s32 trooper_grow_in_action(Moby *moby, s32 event) {
    TrooperVars *pvars = moby->vars;
    f32 full_scale;
    switch (event) {
    case 0:
        moby->collision = 0;
        *(s16 *)((u8 *)pvars + 0x4A6) = 5;
        pvars->fF0 |= 0x80;
        pvars->f2B1 = 0;
        break;
    case 1:
        if (timer_tick_short((u8 *)pvars + 0x4A6)) {
            moby->collision = moby->class_data->collision;
        }
        full_scale = moby->class_data->scale * 0.85f;
        if (moby->scale < full_scale) {
            moby->scale += 0.005f;
        } else {
            moby->scale = full_scale;
        }
        moby_jump_sync_anim(moby, 0.0f, 20.0f, 32.0f);
        break;
    case 4:
        moby->collision = moby->class_data->collision;
        moby->scale = moby->class_data->scale * 0.85f;
        pvars->f2B1 = 1;
        pvars->fF4 |= 0x800;
        pvars->f13C = 0;
        pvars->fF0 &= ~0x80;
        break;
    }
    return 1;
}
