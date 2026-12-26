/* cflags: @stackargs @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    f32 x, y, z, w;
} Angles;

typedef union {
    vu0_q q;
    Angles a;
} Vec;

typedef struct {
    u8 pad0[8];
    u8 count;
    u8 pad9[0x24 - 9];
    f32 scale;
    u8 pad28[0x48 - 0x28];
    s32 anims[1];
} MobyClass;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x54];
    Moby *owner;
} DropVars;

struct Moby {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[3];
    MobyClass *cls;
    u8 pad28[8];
    u8 f30;
    u8 pad31[3];
    u16 flags;
    u16 mode;
    u8 pad38[8];
    s32 anim;
    s32 f44;
    s32 f48;
    u16 f4C;
    u8 pad4E[6];
    u8 animId;
    u8 pad55[0x70 - 0x55];
    f32 scale;
    u8 pad74[0x98 - 0x74];
    s32 collision;
    u8 pad9C[0xA8 - 0x9C];
    void (*update)(void);
    DropVars *vars;
    u8 padB0[0x10];
    vu0_q rows[3];
    Vec rot;
};

extern void moby_get_bangle_mask(Moby *, s32 *, s32 *);
extern s32 moby_has_bangle(Moby *, s32);
extern Moby *moby_spawn(s32, s32);
extern void moby_copy_placement(Moby *, Moby *);
extern void moby_recenter_bounds(Moby *);
extern f32 math_sin(f32);
extern void vector_random_in_shell(vu0_q *, f32, f32);
extern void debris_moby_init_vars(Moby *, s32, s32, vu0_q *, vu0_q *, f32, s32, s32, s32);
extern void func_004144E0(void);
extern u8 moby_class_slot[];
extern MobyClass *extra_class_data[];
extern s32 joint_pool_free_count;

static __inline__ void euler_rows(Moby *moby) {
    f32 *angle = &moby->rot.a.x;
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->rows[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    moby->rows[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    moby->rows[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

Moby *moby_spawn_debris(Moby *parent, s32 kind, s32 classId, s32 part, vu0_q pos, const vu0_q *rot, vu0_q velocity, u8 sound, f32 spinSpeed, f32 gravity, s32 life, s32 unused, s32 size, s32 extra) STACK_ARGS;

/* Spawn a piece of debris that breaks off parent: it takes the parent's lights, size and draw flags, stands at pos with
   the angles rot and gets a random turn of spin_speed degrees a second. Kinds 1 and 2 give no piece when the parent's
   class lacks that part, except for class 0xCDB. */
Moby *moby_spawn_debris(Moby *parent, s32 kind, s32 class_id, s32 part, vu0_q pos, const vu0_q *rot, vu0_q velocity, u8 sound, f32 spin_speed, f32 gravity, s32 life, s32 unused, s32 size, s32 extra) {
    Vec held;
    s32 parts, shown;
    vu0_q spin;
    Moby *moby;
    f32 sine;
    Vec *angles = &held;

    held.q = *rot;
    if (class_id != 0xCDB && (u32)(kind - 1) < 2) {
        moby_get_bangle_mask(parent, &parts, &shown);
        if (((parts >> part) ^ 1) & 1) {
            return 0;
        }
        if (kind == 2 && moby_has_bangle(parent, part) == 0) {
            return 0;
        }
    }
    moby = 0;
    if (extra_class_data[moby_class_slot[class_id]]->count < joint_pool_free_count) {
        moby = moby_spawn(class_id, size);
    }
    if (moby != 0) {
        moby_copy_placement(moby, parent);
        moby->pos = pos;
        moby->f30 = 0xFF;
        moby->rot = *angles;
        euler_rows(moby);
        if (parent != 0) {
            moby->scale = moby->cls->scale * (parent->scale / parent->cls->scale);
        }
        moby_recenter_bounds(moby);
        {
            u32 flags = moby->flags & 0xABDB;

            moby->flags = flags | 0x140;
            if (parent != 0) {
                if (parent->flags & 0x800) {
                    moby->flags = flags | 0x940;
                }
                if (parent->mode & 0x8000) {
                    moby->mode = (moby->mode | 0x8000) & 0x87FF;
                    moby->mode |= parent->mode & 0x7800;
                }
            }
        }
        moby->collision = 0;
        moby->vars->owner = parent;
        sine = math_sin(spin_speed * 0.017453292f * 0.016666668f * 0.5f);
        vector_random_in_shell(&spin, sine, sine);
        spin = vu0_set_w(spin, vu0_w_float(sqrt_asm(1.0f - sine * sine)));
        if (kind == 1) {
            if (parent != 0) {
                moby->animId = parent->animId;
                moby->anim = moby->cls->anims[moby->animId];
            }
            moby->f44 = 0;
            moby->f48 = 0;
            moby->f4C = 0;
        }
        debris_moby_init_vars(moby, kind, part, &velocity, &spin, gravity, sound, life, extra);
        moby->update = func_004144E0;
        moby->flags &= 0xFFFD;
    }
    return moby;
}
