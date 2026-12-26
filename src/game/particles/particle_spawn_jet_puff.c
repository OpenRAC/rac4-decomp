/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[4];
} Moby;

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    s32 color;
    u8 pad04[8];
    u16 life;
} JetConfig;

typedef struct {
    f32 velocity[3];
    Moby *owner;
    f32 offset[3];
    JetConfig *config;
} Vars;

typedef struct {
    u8 type;
    u8 blend;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    s32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern Particle *particle_alloc(s32);
extern s32 random_next_int(void);
extern u8 *jet_puff_particle_textures[];

static __inline__ void set_offset(Vars *vars, vu0_q v) {
    f32 *offset = vars->offset;

    vars->offset[0] = vec_x(v);
    offset[1] = vec_y(v);
    offset[2] = vec_z(v);
}
static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = vu0_axis_w();
}

/* Makes one puff of a jet: where it is, how it moves, and its place in the frame of the object it belongs to. */
Particle *particle_spawn_jet_puff(Moby *owner, vu0_q *position, vu0_q *velocity, JetConfig *config, s32 additive) {
    Particle *p = particle_alloc(0x4A);

    if (p != 0) {
        Vars *vars;

        p->kind = 0xA0;
        if (additive) {
            p->render = 0x48;
        } else {
            p->render = 0x44;
        }
        p->blend = 0;
        p->texture = jet_puff_particle_textures[0][0];
        p->angle = random_next_int();
        vars = &p->vars;
        p->size = 0;
        p->position = *position;
        vec_unpack(vars->velocity, *velocity);
        if (owner != 0) {
            vu0_q inverse[4];
            vu0_q offset, result[1];

            offset = vu0_sub_xyz(*position, owner->position);
            inverse[0] = inverse[1] = inverse[2] = inverse[3] = vu0_zero_q();
            copy_rows(inverse, owner->basis);
            vu0_transpose(inverse, inverse);
            result[0] = vu0_turn4(offset, inverse);
            set_offset(vars, result[0]);
        }
        vars->owner = owner;
        vars->config = config;
        p->life = config->life;
        p->color = config->color;
    }
    return p;
}
