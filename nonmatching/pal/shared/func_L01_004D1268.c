/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 -fno-schedule-insns */
/* PAL SCES_532.85 near miss. BYTES 87/640 (44 words differ).
 * First differing words at +0x94, +0xA4, +0xAC, +0xB0.
 * Review register allocation.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_004D1268 nonmatching/pal/shared/func_L01_004D1268.c --diff
 */
#include "vu0.h"
typedef struct Moby Moby;
typedef struct {
    u8 pad[0xC];
    Moby *obj;
    u8 p10[6];
    u16 f16;
    u8 p18[8];
    Moby *a, *b;
    u8 p28[0x2C];
    f32 z;
    u8 p58[0x260];
    s32 first;
    u8 p2BC[0x38];
    s32 index, last;
} Vars;
typedef struct {
    u8 pad[0x10];
    s32 value;
    u8 p14[0x30];
    u16 flags;
} Model;
struct Moby {
    u8 pad[16];
    vu0_q pos;
    s32 f20;
    Model *model;
    u8 p28[12];
    u16 flags;
    u8 p36[0x62];
    s32 value;
    u8 p9C[16];
    Vars *vars;
    u8 pB0[12];
    s16 id;
    u8 pBE[0x42];
};
typedef struct {
    u8 pad[12];
    s32 active;
    void (*call)(Moby *, s32);
} Api;
extern u8 *D_L01_00222E14;
extern Api *D_L01_002220CC;
extern u8 *D_0021E078;
extern vu0_q D_L01_00242460;
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, Moby *, s32);

void func_L01_004D1268(Moby *m, s32 all) {
    Vars *v = m->vars;
    Moby *obj;
    s32 i, idx;
    vu0_q buf[2];
    if (v->obj) {
        v->obj->flags &= 0xFFBE;
        {
            Model *model = v->obj->model;
            u16 flags = v->obj->flags;
            v->obj->flags = flags | (model->flags & 0x1000);
        }
        v->obj->value = v->obj->model->value;
    }
    if (v->a) {
        if (v->a->vars)
            v->a->vars->f16 = 0;
        v->a->flags &= 0xFFBE;
    }
    if (v->b)
        v->b->flags &= 0xFFBE;
    idx = v->index;
    if (idx != -1) {
        obj = (Moby *)(D_L01_00222E14 + (idx << 8));
        if (obj && obj->id == 0x261E && D_L01_002220CC && D_L01_002220CC->active) {
            D_L01_002220CC->call(obj, 0x2554);
            if (*(s8 *)(D_0021E078 + 0x2F))
                D_L01_002220CC->call(obj, 0x261F);
        }
    }
    if (all) {
        for (i = 0; i < 2; i++) {
            idx = i == 0 ? v->first : v->last;
            if (idx != -1) {
                Moby *p = (Moby *)(D_L01_00222E14 + (idx << 8));
                if (p) {
                    p->flags &= 0xFFBE;
                    p->flags |= p->model->flags & 0x1000;
                    *(s32 *)((u8 *)p + 0x98) = p->model->value;
                }
            }
        }
    }
    m->flags &= 0xFFBE;
    m->flags |= m->model->flags & 0x1000;
    m->value = m->model->value;
    obj = v->obj;
    if (obj && !D_0021E078[0x2A] && obj->id == 0x1A27) {
        vu0_q x = obj->pos;
        vu0_q y;
        buf[0] = x;
        buf[0] = vu0_add_z(x, vu0_scalar(0x3F800000));
        y = v->obj->pos;
        buf[1] = y;
        buf[1] = vu0_sub_z(y, vu0_scalar(0x3F000000));
        if (func_004416B0(&buf[0], &buf[1], 0x1002, v->obj, 0)) {
            v->obj->pos = D_L01_00242460;
            v->obj->pos = vu0_sub_z(v->obj->pos, vu0_scalar(0x3E99999A));
        }
        v->obj->vars->z = ((vu0_f4 *)&v->obj->pos)->z;
    }
}
