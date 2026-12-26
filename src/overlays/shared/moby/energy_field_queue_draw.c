/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct { u8 pad0[0x10]; s32 collision; u8 pad14[0x10]; f32 scale; } Type4;
typedef struct { u8 pad0[0x24]; Type4 *model_class; u8 pad28[0x48]; f32 scale; u8 pad74[0x24]; s32 collision; u8 pad9C[0x24]; vu0_q axis_x, axis_y, axis_z; } Type3;
typedef struct { u8 pad0[0x11C]; f32 max_size; u8 pad120[4]; Type3 *child; u8 pad128[8]; f32 strength; f32 size; } Type2;
typedef struct { u8 pad0[0xAC]; Type2 *pvars; u8 padB0[0x10]; vu0_q axis_x, axis_y, axis_z; } Type1;

extern s32 D_00222898;
extern void callback_list_append(s32 *, void (*)(void *), void *);
extern void matrix_normalize_rows_shared(vu0_q *);
extern void moby_update_bounds(void *);
extern void energy_field_draw(void *);

/* Sizes an object's child from its owner's scale and basis and queues it for drawing. */
void energy_field_queue_draw(Type1 *self)
{
    Type2 *priv = self->pvars;
    Type3 *child;
    f32 size;
    f32 k;
    vu0_q factor;

    size = priv->strength * priv->max_size;
    child = priv->child;
    child->axis_x = self->axis_x;
    child->axis_y = self->axis_y;
    child->axis_z = self->axis_z;
    matrix_normalize_rows_shared(&priv->child->axis_x);
    if (size < 1.755f) {
        priv->size = 1.755f;
        k = size / 1.755f;
        factor = vu0_float_x(k);
        priv->child->scale = priv->child->model_class->scale * 1.755f * 2.0f;
        priv->child->axis_z = vu0_scale_xyz(priv->child->axis_z, factor);
    } else {
        priv->size = size;
        k = 1.755f / size;
        factor = vu0_float_x(k);
        priv->child->scale = priv->child->model_class->scale * size * 2.0f;
        priv->child->axis_y = vu0_scale_xyz(priv->child->axis_y, factor);
    }
    if (priv->strength > 0.0f) {
        callback_list_append(&D_00222898, energy_field_draw, self);
    }
    priv->child->collision = priv->child->model_class->collision;
    moby_update_bounds(priv->child);
    priv->child->collision = 0;
}
