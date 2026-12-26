/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0xA0];
    s32 total;
    u8 padA4[4];
    s32 count;
} SizeSource;

typedef struct Moby Moby;

typedef struct {
    f32 size;
    u8 mode;
    u8 active;
    u8 pad06[2];
    u8 shrunk[4];
    Moby *source;
    f32 amount;
    f32 divisor;
} Vars;

struct Moby {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[7];
    Moby *next;
    u8 pad2C[4];
    u8 update_dist;
    u8 pad31[0xAC - 0x31];
    void *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 entered;
};

typedef struct {
    u8 pad0000[0xA0];
    vu0_q position;
    u8 pad00B0[0x2F0 - 0xB0];
    void *f2F0;
    u8 pad02F4[0x390 - 0x2F4];
    s32 size_mode;
    u8 pad0394[0x3EC - 0x394];
    f32 scaled_value;
    u8 pad03F0[0x412 - 0x3F0];
    s16 burn_timer;
    u8 pad0414[0x2FC0 - 0x414];
    f32 size;
} Player;

extern s32 draw_callbacks;
extern s32 D_00222C50[2];
extern Moby *moby_active_list_head;
extern Player *hero_pointers[];

extern void moby_delete_pal(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 lerp_int(s32, s32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern void callback_list_append_pal(void *, void (*)(Moby *), Moby *);
extern void hero_size_effect_draw_hud(Moby *);
extern void spark_particle_spawn(vu0_q, vu0_q, f32, f32, s32, s32);

static __inline__ void add_x(vu0_q *v, f32 x) {
    *v = vu0_add_x(*v, vu0_float_x(x));
}

static __inline__ void add_y(vu0_q *v, f32 y) {
    *v = vu0_add_y(*v, vu0_float_x(y));
}

static __inline__ void add_z(vu0_q *v, f32 z) {
    *v = vu0_add_z(*v, vu0_float_x(z));
}

/* Whether an object is in its state for the first time. */
static __inline__ s32 enters(Moby *moby) {
    s32 first = !(moby->entered & 1);

    if (first) {
        moby->entered |= 1;
        return 1;
    }
    return 0;
}

/* Grows or shrinks the players: state 0 looks for the object that counts them, state 1 sets the size of every player
   from the count and throws sparks round the local ones, state 2 gives them their own size again. */
void hero_size_effect_update(Moby *moby) {
    Vars *vars = moby->vars;
    Player *player;
    s32 i;
    s32 frames;

    switch (moby->state) {
    case 0: {
        Moby *found;

        vars->size = vars->size < 2.0f ? vars->size : 2.0f;
        vars->size = vars->size > 0.15f ? vars->size : 0.15f;
        moby->update_dist = 0xFF;
        vars->divisor = 1.0f;
        vars->amount = 0.0f;
        vars->active = vars->mode;
        for (found = moby_active_list_head; found != 0; found = found->next) {
            if (found->class_id == 0x20ED) {
                vars->source = found;
            }
        }
        if (vars->source == 0) {
            moby_delete_pal(moby);
            return;
        }
        for (i = 0; i < 4; i++) {
            vars->shrunk[i] = 0;
        }
        if (vars->active) {
            func_00474368(moby, 1, -1);
        } else {
            func_00474368(moby, 2, -1);
        }
        break;
    }
    case 1: {
        SizeSource *source;

        enters(moby);
        source = vars->source->vars;
        if (source != 0 && source->total != 0) {
            vars->amount = (f32)source->count / (f32)source->total;
            vars->size = lerp_float_pal(1.0f, 2.0f, vars->amount);
            vars->divisor = lerp_float_pal(1.0f, 3.0f, vars->amount);
        }
        for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
            if (player != 0) {
                frames = 2;
                player->size_mode = frames;
                player->size = vars->size;
                if (i < 4) {
                    if (player->scaled_value == 0.0f) {
                        vars->shrunk[i] = 0;
                    } else if (vars->shrunk[i] == 0) {
                        player->scaled_value = player->scaled_value / vars->divisor;
                        vars->shrunk[i] = 1;
                    }
                }
                if (i < 4 && vars->amount >= 0.2f) {
                    f32 spark_count = lerp_float_pal(0.2f, 1.3f, vars->amount);
                    s32 spark_lifetime = lerp_int(8, 100, vars->amount);

                    while (rand_range_pal(0.0f, 1.0f) < spark_count) {
                        vu0_q spark_pos = player->position;

                        spark_count -= 1.0f;
                        add_x(&spark_pos, rand_range_pal(-0.3f, 0.3f));
                        add_y(&spark_pos, rand_range_pal(-0.3f, 0.3f));
                        add_z(&spark_pos, rand_range_pal(0.0f, 0.1f));
                        if (player->f2F0 != 0) {
                            spark_particle_spawn(spark_pos, *(vu0_q *)D_00222C50, 0.2f, 0.1f, spark_lifetime, 0);
                        }
                    }
                }
                if (vars->size > 1.5f) {
                    player->burn_timer = 2;
                }
            }
        }
        callback_list_append_pal(&draw_callbacks, hero_size_effect_draw_hud, moby);
        if (!vars->active) {
            func_00474368(moby, 2, -1);
        }
        break;
    }
    case 2:
        if (enters(moby)) {
            for (i = 0, player = hero_pointers[0]; i < 10; player = hero_pointers[++i]) {
                if (player != 0) {
                    frames = 0;
                    player->size_mode = frames;
                    player->size = 1.0f;
                }
            }
        }
        if (vars->active) {
            func_00474368(moby, 1, -1);
        }
        break;
    }
}
