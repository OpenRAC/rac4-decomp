/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"

typedef struct {
    char _p0[0x10];
    s32 collision;
    char _p14[0x10];
    f32 scale;
    char _p28[0x1C];
    u16 moby_flags;
} Class;
typedef struct {
    char _p0[0x50];
    f32 health;
    s32 max_health;
    char _p58[0x198];
    vu0_q velocity;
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
    f32 scale;
    char _p74[0x24];
    s32 collision;
    char _p9C[0x10];
    Vars *vars;
    char _pB0[8];
    void *owner;
    char _pBC[0x34];
    vu0_q fF0;
} Moby;

extern u8 *moby_array;
extern s32 moby_group_max;
extern s16 *moby_group_lists[];
extern f32 ballistic_launch_speed(vu0_q, vu0_q, void *, f32, f32);
extern void moby_set_anim_frame_pal(Moby *, s32, f32);
extern void func_00474368(Moby *, s32, s32);

/* The length of v on the ground plane. */
static __inline__ f32 flat_length(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Activate the first state-6 entry at pos, moving towards target. */
Moby *func_L15_004E6A90(void *owner, s32 index, const vu0_q *pos, const vu0_q *target)
{
    s16 *p;
    u8 *base;

    if (index < 0) return NULL;
    p = moby_group_lists[index];
    if ((index & 0xFF) == 0xFF) goto done;
    if (moby_group_max < index) goto done;
    if (p == NULL) goto done;
    base = moby_array;
    do {
        Moby *ent = (Moby *)((u32)base + (((u16)*p & 0x7FFFU) << 8));
        if (!ent)
            break;
        if (ent->state == 6) {
            Vars *vars = ent->vars;
            vu0_q delta = vu0_sub_xyz(*target, *pos);
            f32 length;

            vars->velocity = delta;
            length = flat_length(delta);
            length = length > 45.0f ? 45.0f : length;
            length = length < 5.0f ? 5.0f : length;
            vars->velocity = vu0_resize_copy_xy(vars->velocity, length * 0.020000001f);
            {
                f32 z = ballistic_launch_speed(*pos, *target, NULL, length * 0.020000001f, -0.004f);
                vars->velocity = vu0_set_z(vars->velocity, vu0_float_x(z));
            }
            vars->f210 = index;
            vars->health = (f32)vars->max_health;
            vars->f21C = 0;
            vars->f220 = 0;
            vars->f214 = 0;
            ent->owner = owner;
            ent->fF0 = 0;
            ent->scale = ent->cls->scale * 1.5f;
            ent->pos = *pos;
            ent->flags &= 0xFFBE;
            ent->flags |= ent->cls->moby_flags & 0x1000;
            ent->collision = ent->cls->collision;
            moby_set_anim_frame_pal(ent, 0, 0.0f);
            func_00474368(ent, 1, -1);
            return ent;
        }
        ++p;
        if ((index & 0xFF) == 0xFF) break;
        if (moby_group_max < index) goto done;
        if (!p) goto done;
    } while (p[-1] >= 0 || p == moby_group_lists[index]);
done:
    return NULL;
}
