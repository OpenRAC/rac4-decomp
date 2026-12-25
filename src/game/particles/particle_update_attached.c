/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 p0[0x10];
    vu0_q f10;
    s8 f20;
    u8 p21[0xC0 - 0x21];
    vu0_q fC0[3];
} Moby;

typedef struct {
    Moby *f0;
    s32 f4;
    f32 f8;
    u8 fC;
    u8 fD;
    u8 fE;
    u8 fF;
    vu0_q f10;
} Vars;

typedef struct {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 f9;
    s16 fA;
    f32 fC;
    vu0_q f10;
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

    moby_joint_world_matrix(moby, vars->f4, m);
    p->f10 = vu0_turn(vars->f10, m);
    p->f10 = vu0_add_xyz(p->f10, m[3]);
    p->f10 = vu0_set_w(p->f10, vu0_w_bits(0));
}

/* Updates a particle that hangs on an object: keeps it at a joint or an offset, fades it by how far its axis faces the camera, and moves it toward the camera.
   For a kind outside the six the axis is read before it is set, as on the disc (the saved vector register of the first call). */
void particle_update_attached(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q axis;
    f32 facing;

    if (p->fA >= 0 && timer_tick_short(&p->fA) != 0) {
        particle_free(p);
        return;
    }
    if (vars->f0 != 0) {
        Moby *moby = vars->f0;
        if (moby->f20 < 0) {
            particle_free(p);
            return;
        }
        if (vars->f4 >= 0) {
            attach(p, vars, moby);
        } else {
            vu0_q *basis;
            vu0_q pos, *m;
            do { /* FAKEMATCH: the loop note keeps regmove from putting the row pointer into the argument's $5 at once. */
                pos = moby->f10;
                m = moby->fC0;
            } while (0);
            __asm__(""); /* FAKEMATCH: a barrier; gcse puts its copy of the row pointer at the end of the block, which has to be here. */
            p->f10 = pos;
            p->f10 = pos = vu0_add_xyz(p->f10, vu0_turn(vars->f10, m));
            if (vars->fE != 0) {
                p->f8 = (s32)(dot(vu0_sub_xyz(p->f10, camera_position.f0[0]), camera_position.f0[2]) * 6.0f);
            }
            if (vars->fC != 0) {
                vu0_q away, view;
                basis = moby->fC0;
                switch (vars->fC) {
                case 1:
                    axis = vu0_sub_xyz(p->f10, moby->f10);
                    away = axis;
                    vu0_normalize(&away);
                    axis = away;
                    break;
                case 2:
                    axis = moby->fC0[0];
                    break;
                case 3:
                    axis = vu0_neg_xyz(moby->fC0[0]);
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
                    vu0_q look = vu0_sub_xyz(p->f10, camera_position.f0[0]);
                    view = look;
                    vu0_normalize(&view);
                    look = view;
                    facing = -dot(look, axis);
                }
                facing = facing * 1.25f + 0.05f;
                if (facing < 0.0f) {
                    p->f4 = p->f4 & 0x05FFFFFF;
                    goto tail;
                }
                if (1.0f < facing) {
                    facing = 1.0f;
                }
                if (vars->fF != 0) {
                    s32 alpha = (s32)((f32)((u32)(p->f4 & 0xFF000000) >> 24) * facing) << 24;
                    p->f4 = (p->f4 & 0xFFFFFF) | alpha;
                } else {
                    register s32 alpha __asm__("$3") = (s32)(facing * 255.0f) << 24; /* FAKEMATCH: a pin; the mask and the alpha tie in local-alloc and the mask would get $3. */
                    p->f4 = (p->f4 & 0xFFFFFF) | alpha;
                }
            }
        }
    } else {
        p->f10 = vars->f10;
    }
tail:
    p->fC *= vu0_load_f(&((f32 *)&vars->f10)[3]);
    p->f8 = p->f8 + vars->fD;
    if (split_screen_mode == 0) {
        vu0_q step = vu0_sub_xyz(camera_position.f0[0], p->f10);
        step = vu0_resize_at(&step, vars->f8);
        p->f10 = vu0_add_xyz(p->f10, step);
    }
}
