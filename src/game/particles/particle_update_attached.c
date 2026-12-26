/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 p0[0x10];
    vu0_q position;
    s8 state;
    u8 p21[0xC0 - 0x21];
    vu0_q basis[3];
} Moby;

typedef struct {
    Moby *moby;
    s32 joint;
    f32 camera_pull;
    u8 fade_axis;
    u8 fD;
    u8 fE;
    u8 fF;
    vu0_q offset;
} Vars;

typedef struct {
    s32 f0;
    s32 color;
    u8 angle;
    u8 f9;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

typedef struct { vu0_q f0[3]; } Camera;

extern Camera camera_position;
extern s32 split_screen_mode;
extern s32 timer_tick_short(s16 *);
extern void particle_free(Particle *);
extern void moby_joint_world_matrix(Moby *, s32, vu0_q *);

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    saved[0] = vu0_sum_lo_xyz(vu0_mul(a, b), vu0_ones());
    return vu0_read_x(saved[0]);
}

static __inline__ void attach(Particle *p, Vars *vars, Moby *moby) {
    vu0_q m[4];

    moby_joint_world_matrix(moby, vars->joint, m);
    p->position = vu0_turn(vars->offset, m);
    p->position = vu0_add_xyz(p->position, m[3]);
    p->position = vu0_set_w(p->position, vu0_w_bits(0));
}

/* Updates a particle that hangs on an object: keeps it at a joint or an offset, fades it by how far its axis faces the camera, and moves it toward the camera.
   For a kind outside the six the axis is read before it is set, as on the disc (the saved vector register of the first call). */
void particle_update_attached(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q axis;
    f32 facing;

    if (p->life >= 0 && timer_tick_short(&p->life) != 0) {
        particle_free(p);
        return;
    }
    if (vars->moby != 0) {
        Moby *moby = vars->moby;
        if (moby->state < 0) {
            particle_free(p);
            return;
        }
        if (vars->joint >= 0) {
            attach(p, vars, moby);
        } else {
            vu0_q *basis;
            vu0_q pos, *m;
            do { /* FAKEMATCH: the loop note keeps regmove from putting the row pointer into the argument's $5 at once. */
                pos = moby->position;
                m = moby->basis;
            } while (0);
            __asm__(""); /* FAKEMATCH: a barrier; gcse puts its copy of the row pointer at the end of the block, which has to be here. */
            p->position = pos;
            p->position = pos = vu0_add_xyz(p->position, vu0_turn(vars->offset, m));
            if (vars->fE != 0) {
                p->angle = (s32)(dot(vu0_sub_xyz(p->position, camera_position.f0[0]), camera_position.f0[2]) * 6.0f);
            }
            if (vars->fade_axis != 0) {
                vu0_q away, view;
                basis = moby->basis;
                switch (vars->fade_axis) {
                case 1:
                    axis = vu0_sub_xyz(p->position, moby->position);
                    away = axis;
                    vu0_normalize(&away);
                    axis = away;
                    break;
                case 2:
                    axis = moby->basis[0];
                    break;
                case 3:
                    axis = vu0_neg_xyz(moby->basis[0]);
                    break;
                case 4:
                    axis = basis[1];
                    break;
                case 5:
                    axis = vu0_neg_xyz(basis[1]);
                    break;
                case 6:
                    axis = basis[2];
                    break;
                case 7:
                    axis = vu0_neg_xyz(basis[2]);
                    break;
                }
                {
                    vu0_q look = vu0_sub_xyz(p->position, camera_position.f0[0]);
                    view = look;
                    vu0_normalize(&view);
                    look = view;
                    facing = -dot(look, axis);
                }
                facing = facing * 1.25f + 0.05f;
                if (facing < 0.0f) {
                    p->color = p->color & 0x05FFFFFF;
                    goto tail;
                }
                if (1.0f < facing) {
                    facing = 1.0f;
                }
                if (vars->fF != 0) {
                    s32 alpha = (s32)((f32)((u32)(p->color & 0xFF000000) >> 24) * facing) << 24;
                    p->color = (p->color & 0xFFFFFF) | alpha;
                } else {
                    register s32 alpha __asm__("$3") = (s32)(facing * 255.0f) << 24; /* FAKEMATCH: a pin; the mask and the alpha tie in local-alloc and the mask would get $3. */
                    p->color = (p->color & 0xFFFFFF) | alpha;
                }
            }
        }
    } else {
        p->position = vars->offset;
    }
tail:
    p->size *= vu0_load_f(&((f32 *)&vars->offset)[3]);
    p->angle = p->angle + vars->fD;
    if (split_screen_mode == 0) {
        vu0_q step = vu0_sub_xyz(camera_position.f0[0], p->position);
        step = vu0_resize_at(&step, vars->camera_pull);
        p->position = vu0_add_xyz(p->position, step);
    }
}
