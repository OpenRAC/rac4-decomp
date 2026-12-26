/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_05.h"
#include "names/levels.h"
/* The level05 routines traverse64pointer entries at this address. */
extern void *collision_toggle_mobys[];

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x24 - 0x14];
    f32 scale;
} MobyClass;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    MobyClass *class_data;
    u8 pad28[0x30 - 0x28];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 mode_flags;
    u8 pad36[0x70 - 0x36];
    f32 f70;
    u8 pad74[0x98 - 0x74];
    s32 f98;
    u8 pad9C[0xC0 - 0x9C];
    vu0_q basis_x;
    vu0_q basis_y;
    vu0_q basis_z;
} Moby;

typedef struct {
    u8 pad0[0x11C];
    f32 f11C;
    u8 pad120[4];
    Moby *blocker_moby;
    u8 pad128[0x134 - 0x128];
    f32 blocker_radius;
} EnergyFieldVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    EnergyFieldVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis_x;
    vu0_q basis_y;
    vu0_q basis_z;
} EnergyFieldMoby;

extern u8 *moby_spawn(s32 classId, s32 privateSize);
extern void matrix_normalize_rows_shared(vu0_q *matrix);
extern void moby_update_bounds(void *object);

/* Spawns a class 0x20BA child at self's position and basis, sized from priv->f11C (minimum 1.755), and records it in the first free slot of `collision_toggle_mobys`. */
void energy_field_spawn_blocker(EnergyFieldMoby *self)
{
    EnergyFieldVars *priv = self->vars;
    Moby *child;
    vu0_q scale;
    f32 k;
    s32 i;

    priv->blocker_moby = (Moby *)moby_spawn(0x20BA, 0x80);
    if (priv->blocker_moby == NULL) {
        return;
    }
    priv->blocker_moby->f31 = 0;
    priv->blocker_moby->f32 = 0;
    priv->blocker_moby->f30 = 0;
    priv->blocker_moby->mode_flags |= 0x107;
    priv->blocker_moby->f98 = 0;
    priv->blocker_moby->position = self->position;
    child = priv->blocker_moby;
    child->basis_x = self->basis_x;
    child->basis_y = self->basis_y;
    child->basis_z = self->basis_z;
    matrix_normalize_rows_shared(&priv->blocker_moby->basis_x);
    if (priv->f11C < 1.755f) {
        priv->blocker_radius = 1.755f;
        priv->blocker_moby->f70 = priv->blocker_moby->class_data->scale * 1.755f * 2.0f;
        k = priv->f11C / 1.755f;
        /* qmtc2 takes a 64-bit GPR: widen the bits of k to 64 bits. */
        __asm__("qmtc2.ni %2, %1\n\tvmulx.xyz %0, %0, %1x"
                : "+j"(priv->blocker_moby->basis_z), "=&j"(scale)
                : "r"((s64)*(s32 *)&k));
    } else {
        priv->blocker_radius = priv->f11C;
        priv->blocker_moby->f70 = priv->blocker_moby->class_data->scale * priv->f11C * 2.0f;
        k = 1.755f / priv->f11C;
        /* qmtc2 takes a 64-bit GPR: widen the bits of k to 64 bits. */
        __asm__("qmtc2.ni %2, %1\n\tvmulx.xyz %0, %0, %1x"
                : "+j"(priv->blocker_moby->basis_y), "=&j"(scale)
                : "r"((s64)*(s32 *)&k));
    }
    for (i = 0; i < 64; i++) {
        if (collision_toggle_mobys[i] == NULL) {
            collision_toggle_mobys[i] = priv->blocker_moby;
            break;
        }
    }
    moby_update_bounds(priv->blocker_moby);
}
