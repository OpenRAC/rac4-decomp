#include "common.h"
#include "pal/object_callback.h"
#include "pal/l01_callback_head.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct Mat3 {
    u128 r[3];
} Mat3;

typedef struct AttachmentState {
    u8 flags;
    char pad1[3];
    s16 ray_frames;
    s16 f6;
    s8 positionBone;
    s8 rotationBone;
} AttachmentState;

typedef struct Obj {
    char pad0[0x10];
    u128 position;
    u8 state;
    char pad21[0x49];
    u16 age;
    char pad6C[0x40];
    AttachmentState *attachment;
    char padB0[0x8];
    struct Obj *parent;
    char padBC[0x4];
    Mat3 rotation;
    Mat3 offset;
} Obj;

static inline void mat3_copy(Mat3 *dst, Mat3 *src)
{
    dst->r[0] = src->r[0];
    dst->r[1] = src->r[1];
    dst->r[2] = src->r[2];
}

extern void moby_set_state(Obj *, u8, s32);
extern void moby_joint_world_matrix_pal(Obj *, s32, void *);
extern void matrix_get_euler_angles_pal(void *, void *);
extern void moby_joint_world_position_pal(Obj *, s32, void *);
extern void ray_flash_throw_muzzle_sparks(Obj *);
extern s32 timer_tick_short(s16 *);
extern void moby_delete(Obj *);
extern void ray_flash_draw(void *);

#define OBJECT_ACTIVE(obj) ((obj) != NULL && (obj)->state != 0xFE && (obj)->state != 0xFD)

/* Follow the parent's transform while attached. Recheck the parent after the matrix update. */
void ray_flash_update(Obj *moby)
{
    AttachmentState *vars = moby->attachment;
    struct {
        Mat3 rotation;
        u128 position;
    } transform;
    s32 a, b;

    if (++moby->age > 0x96) {
        moby_set_state(moby, 3, -1);
    }
    if (!OBJECT_ACTIVE(moby->parent)) {
        moby->parent = NULL;
    }
    if (moby->state != 3) {
        if (OBJECT_ACTIVE(moby->parent) && vars->rotationBone >= 0) {
            moby_joint_world_matrix_pal(moby->parent, vars->rotationBone, &transform);
            matrix_get_euler_angles_pal(&transform, &moby->offset);
            mat3_copy(&moby->rotation, &transform.rotation);
        }
        if (OBJECT_ACTIVE(moby->parent) && vars->positionBone >= 0) {
            moby_joint_world_position_pal(moby->parent, (u8)vars->positionBone, &moby->position);
        }
    }

    switch (moby->state) {
    case 0:
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        if ((vars->flags ^ 1) & 1) {
            ray_flash_throw_muzzle_sparks(moby);
        }
        vars->ray_frames = 0xC;
        vars->f6 = 0x10;
        moby_set_state(moby, 2, -1);
        break;
    case 2:
        a = timer_tick_short(&vars->f6) != 0;
        b = timer_tick_short(&vars->ray_frames) != 0;
        if (a && b) {
            moby_set_state(moby, 3, -1);
        } else {
            callback_list_append(&draw_callbacks, ray_flash_draw, moby);
        }
        break;
    case 3:
        moby_delete(moby);
        break;
    }
}
