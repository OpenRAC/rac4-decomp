/* cflags: -mvu0-use-vf0-vf13 @divpad */
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Moby Moby;

typedef struct {
    u8 pad00[0x40];
    vu0_q *(*f40)(Moby *);
} Hook;

typedef struct {
    vu0_q row[4];
} Matrix;

typedef struct {
    u8 pad000[0x40];
    u8 f40;
    u8 pad041[0xB];
    Hook *f4C;
    u8 pad050[0x80];
    Moby *plates[4];
    Matrix fE0[4];
    u8 pad1E0[0x110];
    Matrix f2F0[4];
} WalkerShieldVars;

struct Moby {
    u8 pad00[0x38];
    u64 light_word;
    u8 pad40[0x27];
    u8 f67;
    u8 pad68[0x44];
    WalkerShieldVars *pvars;
    u8 padB0[8];
    Moby *parent;
};

extern Moby *moby_array_end;

extern void moby_spawn_particles_pal(Moby *, s32, vu0_q, s32, s32, f32, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void moby_remove_joint_modifier_pal(void *owner, void *entry);
extern void moby_delete_pal(Moby *);
extern s32 moby_pool_release_pal(void *object);

/* Stores a vector as a quadword. */
static __inline__ void store_quad(vu0_q *to, vu0_q v) {
    *to = vu0_to_quad(v);
}

/* Removes a shield and its four plates; with burst set they break into debris first. */
void walker_remove_shield(Moby *moby, s32 burst) {
    WalkerShieldVars *vars = moby->pvars;
    vu0_q speed, first;
    s32 i;

    if (burst) {
        Hook *hook = vars->f4C;
        moby->light_word = moby->parent->light_word;
        store_quad(&first, vu0_resize_copy(*hook->f40(moby->parent), 0.10000001f));
        speed = first;
        if (moby->parent->f67 != 11 && vars->f40 == 0) {
            moby_spawn_particles_pal(moby, 0x3FF, first, 1, 0x23, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
        } else {
            moby_break_into_pieces(moby, 0x3FF, first, 1.0f, 1.5f, 0.5f, 0.75f, 0xFF, 1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        }
    }
    for (i = 0; i < 4; i++) {
        if (vars->plates[i] != 0) {
            if (burst) {
                vars->plates[i]->light_word = moby->parent->light_word;
                if (moby->parent->f67 != 11 && vars->f40 == 0) {
                    moby_spawn_particles_pal(vars->plates[i], 0x3FF, speed, 1, 0x23, -1.0f, 3.0f, 6.0f, 5.0f, 15.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0);
                } else {
                    moby_break_into_pieces(vars->plates[i], 0x3FF, speed, 1.0f, 1.5f, 0.5f, 0.75f, 0xFF, 1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
                }
            }
            moby_remove_joint_modifier_pal(vars->plates[i], &vars->fE0[i]);
            moby_remove_joint_modifier_pal(vars->plates[i], &vars->f2F0[i]);
            moby_delete_pal(vars->plates[i]);
            vars->plates[i] = 0;
        }
    }
    if (moby_array_end < moby) {
        moby_delete_pal(moby);
    } else if (moby_pool_release_pal(moby) == 0) {
        moby_delete_pal(moby);
    }
}
