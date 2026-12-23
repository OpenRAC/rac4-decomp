/* Not matching yet: BYTES 43/388 (17 words differ) (tools/try_func.py func_L00_00613038 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 */
#include "vu0.h"

typedef struct {
    vu0_q velocity;
    f32 level;
} Vars;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    s32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern u8 *D_00276820[];
extern Particle *func_00490968(s32);
extern s32 func_00472560(s32);
extern s32 func_001633D0(void);
extern f32 func_004725D8(f32, f32);
extern f32 func_00472690(void);

/* The x, y and z of other with the w of v. */
static __inline__ vu0_q vu0_set_xyz(vu0_q v, vu0_q other) {
    __asm__("vmove.xyz %0, %1" : "+j"(v) : "j"(other));
    return v;
}

/* The resident VU0 microprogram's cosine (x) and sine (y) of an angle: vu0.h's vu0_mp_c60, its transfer apart. */
static __inline__ vu0_q vu0_cos_sin(f32 angle) {
    vu0_q pair;
    s32 bits = vu0_bits(angle);
    __asm__("qmtc2.ni %1, $vf15" : "=r"(bits) : "r"(bits) : "vf15");
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(pair) : "r"(bits) : "vf15");
    return pair;
}

/* Spawns a grey puff drifting level in a random direction, with one of two textures. */
Particle *func_L00_00613038(vu0_q *position, s32 color, f32 size, f32 level) {
    Particle *p = func_00490968(0x42);

    if (p != 0) {
        Vars *vars;
        vu0_q unit;
        f32 direction[4];
        f32 angle;
        f32 speed;
        f32 x, y;

        p->position = *position;
        p->color = color == -1 ? ((func_00472560(6) + 20) << 24) | 0x808080 : color;
        p->kind = 0x21;
        p->render = 0x48;
        p->blend = 1;
        if (func_00472560(256) & 1) {
            p->texture = D_00276820[0][0];
        } else {
            p->texture = D_00276820[0][1];
        }
        p->angle = func_001633D0();
        vars = &p->vars;
        p->life = 4;
        p->size = size * 210000.0f;
        angle = func_00472690();
        speed = func_004725D8(0.0015f, 0.0025f);
        unit = vu0_cos_sin(angle);
        direction[0] = vec_x(unit);
        direction[1] = vec_y(unit);
        x = direction[0] * speed;
        y = direction[1] * speed;
        p->vars.velocity = vu0_set_xyz(p->vars.velocity, vu0_pack(vu0_pair(vu0_bits(y), vu0_bits(x)), vu0_xy_zero()));
        vars->level = level;
    }
    return p;
}
