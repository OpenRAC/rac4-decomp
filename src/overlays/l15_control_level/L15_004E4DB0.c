/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    char _p0[0x10];
    s32 f10;
    char _p14[0x10];
    f32 f24;
    char _p28[0x1C];
    u16 f44;
} Class;
typedef struct {
    char _p0[0x50];
    f32 f50;
    s32 f54;
    char _p58[0x198];
    vu0_q f1F0;
    char _p200[0x10];
    s32 f210;
    s32 f214;
    char _p218[4];
    s32 f21C;
    s32 f220;
} Vars;
typedef struct {
    char _p0[0x10];
    vu0_q pos;
    u8 state;
    char _p21[3];
    Class *cls;
    char _p28[0xC];
    u16 flags;
    char _p36[0x3A];
    f32 f70;
    char _p74[0x24];
    s32 f98;
    char _p9C[0x10];
    Vars *vars;
    char _pB0[8];
    void *owner;
    char _pBC[0x34];
    vu0_q fF0;
} Moby;

extern u8 *D_00222694;
extern s32 D_002226E0;
extern s16 *D_00288B20[];
extern f32 func_00474E20(vu0_q, vu0_q, void *, f32, f32);
extern void moby_set_anim_frame(Moby *, s32, f32);
extern void moby_set_state(Moby *, s32, s32);

/* The length of v on the ground plane. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Activate the first state-6 entry at pos, moving towards target. */
Moby *func_L15_004E4DB0(void *owner, s32 index, const vu0_q *pos, const vu0_q *target)
{
    s16 *p;
    u8 *base;

    if (index < 0) return NULL;
    p = D_00288B20[index];
    if ((index & 0xFF) == 0xFF) goto done;
    if (D_002226E0 < index) goto done;
    if (p == NULL) goto done;
    base = D_00222694;
    do {
        Moby *ent = (Moby *)((u32)base + (((u16)*p & 0x7FFFU) << 8));
        if (!ent)
            break;
        if (ent->state == 6) {
            Vars *vars = ent->vars;
            vu0_q delta = vu0_sub_xyz(*target, *pos);
            f32 length;

            vars->f1F0 = delta;
            length = flat_length(delta);
            length = length > 45.0f ? 45.0f : length;
            length = length < 5.0f ? 5.0f : length;
            vars->f1F0 = vu0_resize_copy_xy(vars->f1F0, length * 0.016666668f);
            {
                f32 z = func_00474E20(*pos, *target, NULL, length * 0.016666668f, -0.0027777778f);
                vars->f1F0 = vu0_set_z(vars->f1F0, vu0_float_x(z));
            }
            vars->f210 = index;
            vars->f50 = (f32)vars->f54;
            vars->f21C = 0;
            vars->f220 = 0;
            vars->f214 = 0;
            ent->owner = owner;
            ent->fF0 = 0;
            ent->f70 = ent->cls->f24 * 1.5f;
            ent->pos = *pos;
            ent->flags &= 0xFFBE;
            ent->flags |= ent->cls->f44 & 0x1000;
            ent->f98 = ent->cls->f10;
            moby_set_anim_frame(ent, 0, 0.0f);
            moby_set_state(ent, 1, -1);
            return ent;
        }
        ++p;
        if ((index & 0xFF) == 0xFF) break;
        if (D_002226E0 < index) goto done;
        if (!p) goto done;
    } while (p[-1] >= 0 || p == D_00288B20[index]);
done:
    return NULL;
}
