#include "common.h"
#include "pal/moby_hit_lookup.h"
#include "names/game.h"
#include "names/level_06.h"
#include "names/levels.h"
extern PalMobyHitRecord damage_queue[];
extern u8 *moby_damage_get(u8 *moby, s32 mask, s32 preserve);

typedef struct Part {
    u8 pad00[0x70];
    f32 scale;
} Part;

typedef struct Source {
    u8 pad00[0xBC];
    s16 class_id;
} Source;

typedef struct Hit {
    u8 pad00[0x20];
    Source *source_moby;
} Hit;

typedef struct Vars {
    u8 pad00[0xE0];
    Part *rings[3];
    u8 fEC;
    u8 fED;
    u8 hit_steps;
    u8 padEF[9];
    s16 current_ring;
} Vars;

typedef struct Moby {
    u8 pad00[0x2C];
    u8 hit_slot;
    u8 pad2D[0x43];
    f32 scale;
    u8 pad74[0x38];
    Vars *pvars;
} Moby;

extern void moby_resolve_hit_damage(s32, s32, s32);
extern s32 func_L00_0061FCC0(void);
extern void score_objective_add_points(void *, s32, s32);
extern s32 sound_play_moby(s32, s32, void *);
extern void moby_set_tint(u8 *object, s32 kind, s32 color, void *tint);
extern void moby_update_tint(u8 *, s32);

// Clears the moby's hit slot; on a positive `moby_resolve_hit_damage` result, steps fEE up to the hitter's
// limit (scaling +0x70 by 0.97), then calls `sound_play_moby` and returns 1 at fEE >= 6, else tints
// and refreshes the three parts and returns 0.
s32 ring_target_handle_hit(Moby *moby) {
    Vars *vars = moby->pvars;
    Hit *hit;
    f32 out[4];
    Source *src;
    s32 n;
    s32 i;

    if (moby->hit_slot == 0xFF || (&damage_queue[0] + moby->hit_slot)->moby != (u8 *)moby) {
        hit = NULL;
    } else {
        hit = (Hit *)moby_damage_get((u8 *)moby, 0x0FFFFFFF, 0);
    }
    moby->hit_slot = 0xFF;
    moby_resolve_hit_damage((s32)moby, (s32)out, (s32)hit);
    if (0.0f < out[0]) {
        src = hit->source_moby;
        n = 0;
        if (src != NULL) {
            if (src->class_id == 0x2052 || src->class_id == 0x210D) {
                n = 6;
            } else if (src->class_id == 0x2038) {
                n = vars->hit_steps + 1;
            }
        }
        while (vars->hit_steps < n) {
            vars->rings[vars->current_ring]->scale *= 0.97f;
            moby->scale *= 0.97f;
            if (vars->fEC == 0) {
                score_objective_add_points((void *)func_L00_0061FCC0(), vars->current_ring, vars->hit_steps);
            }
            vars->hit_steps++;
        }
        if (vars->hit_steps >= 6) {
            if (vars->fEC == 1) {
                sound_play_moby(4, 0, moby);
            } else if (vars->fEC == 2) {
                sound_play_moby(2, 0, moby);
            } else if (vars->fED == 0) {
                sound_play_moby(3, 0, moby);
            } else if (vars->fED == 1) {
                sound_play_moby(1, 0, moby);
            } else if (vars->fED == 2) {
                sound_play_moby(0, 0, moby);
            }
            return 1;
        }
        for (n = 0; n < 3; n++) {
            if (vars->rings[n] != NULL) {
                moby_set_tint((u8 *)vars->rings[n], 1, 0x80, NULL);
            }
        }
    }
    for (i = 0; i < 3; i++) {
        if (vars->rings[i] != NULL) {
            moby_update_tint((u8 *)vars->rings[i], 0);
        }
    }
    return 0;
}
