/* cflags: -mvu0-use-vf0-vf3 */
/* PAL near miss. MATCH, only with the code marked FAKEMATCH.
 * Check: python3 tools/check_func.py --version pal func_L01_003EF9E0 nonmatching/pal/shared/func_L01_003EF9E0.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0xC];
    f32 scale;
    s16 kind;
    u8 pad12[2];
    s16 delay;
    u8 pad16[0x2C - 0x16];
    s32 puffs;
    u8 pad30[2];
    s16 sparks;
    u8 pad34[4];
    void *parent;
    u8 pad3C[0x58 - 0x3C];
    s32 color;
} Vars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    Vars *vars;
    u8 padB0[0xF0 - 0xB0];
    vu0_q offset;
} Moby;

typedef struct {
    u8 pad0[2];
    u8 texture;
    u8 style;
    u8 pad4[5];
    u8 layer;
    u16 count;
    u8 padC[0x20 - 0xC];
    u8 pad20[4];
    s32 kind;
    u8 pad28[2];
    u8 alpha;
    u8 fade;
    u8 pad2C[4];
    vu0_q spin;
} Particle;

typedef struct {
    vu0_q position;
    u8 pad010[0x460];
} Camera;

extern Camera D_00230380[];
extern s32 D_0021DE24;
extern f32 D_003CD570[];
extern s32 D_00223220;
extern s32 D_00222B9C;

extern void func_00478940(Moby *, void *, vu0_q, vu0_q *, vu0_q *, vu0_q *);
extern s32 func_00453D20(s16 *);
extern f32 func_00454208(f32, f32);
extern void func_00478E90(Moby *, void *, vu0_q *, vu0_q *);
extern void func_00473078(vu0_q *, f32, f32);
extern s32 func_00472E70(s32, s32);
extern u8 *func_L01_005D2EA0(vu0_q *, vu0_q *, s32, f32);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00472F10(f32, f32);
extern f32 func_00454328(f32, f32);
extern vu0_q func_004FF8C0(void *, f32, f32, f32);
extern Particle *func_00492E68(vu0_q *, f32, f32, f32, f32, s32, vu0_q *, s32, s32);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern void func_L01_003F0B88(Moby *);
extern void func_0046C6B0(Moby *);

typedef struct {
    s32 index;
} JitterState;
JitterState D_0021E4F0 = { 0 };

static __inline__ f32 jitter(void) {
    D_0021E4F0.index = (D_0021E4F0.index + 1) % 44;
    return D_003CD570[D_0021E4F0.index];
}

static __inline__ void set_vector(vu0_q *v, vu0_q value) {
    *v = value;
}

static __inline__ void add_to(vu0_q *v, const vu0_q *by) {
    *v = vu0_add_xyz(*v, *by);
}

/* Runs an emitter: it follows its parent and gives off sparks (kind 0x30) or puffs of smoke (kind 0x2F) until its time
 * is over. The offset of a puff has three lanes written; its w is what the stack held. */
void func_L01_003EF9E0(Moby *moby) {
    Vars *vars = moby->vars;
    vu0_q velocity[1];
    vu0_q offset;
    f32 heading;
    s32 i, j;

    if (vars->parent != 0) {
        func_00478940(moby, vars->parent, moby->position, &moby->offset, &moby->position, &moby->offset);
    }
    if (func_00453D20(&vars->kind) == 0) {
        vu0_q here = moby->position;
        vu0_q camera = D_00230380[D_0021DE24].position;

        heading = func_00454208(vec_x(camera) - vec_x(here), vec_y(camera) - vec_y(here));
        velocity[0] = vu0_zero_q();
        if (vars->parent != 0) {
            func_00478E90(moby, vars->parent, &moby->position, velocity);
        }
        if (vars->kind == 0x30) {
            for (i = 0; i < vars->sparks; i++) {
                vu0_q point[1];

                func_00473078(point, vars->scale * 0.3f, vars->scale * 0.40000004f);
                point[0] = vu0_add_xyz(point[0], velocity[0]);
                func_L01_005D2EA0(&moby->position, point, (func_00472E70(25, 40) * 5 + 2) / 6, 0.00584f);
            }
        } else if (vars->kind == 0x2F) {
            s32 sign = 1;

            for (j = 0; j < vars->puffs; j++) {
                vu0_q place[3];
                Particle *particle;
                f32 rate, tilt, yaw;

                sign = -sign;
                offset = vu0_set_x(offset, vu0_float_x(jitter() * vars->scale));
                offset = vu0_set_y(offset, vu0_float_x(jitter() * vars->scale));
                offset = vu0_set_z(offset, vu0_float_x(jitter() * vars->scale));
                place[0] = vu0_add_xyz(moby->position, offset);
                rate = func_00472EB8(0.020000001f, 0.040000003f) * vars->scale;
                tilt = func_00472F10(0.0f, 1.3962634f);
                yaw = func_00454328(heading, func_00472F10(0.0f, 1.5707964f));
                place[1] = func_004FF8C0(&D_00223220, rate, yaw, tilt);
                add_to(&place[1], velocity);
                particle = func_00492E68(&place[0], 0.0f, 1.0f, 1.01f, vars->scale * 1.5f * 210000.0f, sign, &place[1],
                                         vars->color, 0);
                if (particle != 0) {
                    u8 *data = (u8 *)particle + 0x20;
                    f32 size;
                    s32 life = func_00472E70(0x28, 0x46);

                    particle->layer = 0x44;
                    particle->count = (life * 5 + 2) / 6;
                    *(s32 *)(data + 4) = 3;
                    size = (func_00472E70(1, 10) * 5 + 2) / 6;
                    particle->spin = vu0_set_w(particle->spin, vu0_w_float(size));
                    data[0xA] = 0x40;
                    data[0xB] = ((u8 *)particle)[0xA];
                }
            }
        } else if (vars->kind == 0x31) {
            /* FAKEMATCH: the disc shows that a third branch stood here (gcse puts a copy of &vars->delay into its block) but
               it left no code; the value compared is a stand-in */
        }
        func_00453D20(&vars->delay);
        func_00449A28(&D_00222B9C, func_L01_003F0B88, moby);
    } else {
        func_0046C6B0(moby);
    }
}
