#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_08.h"
#include "names/levels.h"

/* Partial object layout used by the object data accessors. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x34 - 0x20];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    u32 *data;
} Object;

s32 moby_pvar_header_word0c(Object *object);

typedef struct {
    u8 pad00[0xBC];
    s16 classId;
    u8 padBE[0x42];
} MobyClassView;

typedef int u128 __attribute__((mode(TI)));

extern u8 *level_cuboids;
typedef struct { u8 pad0[0x17C]; u8 *palette; } Effects;
extern Effects D_00295398;
extern s32 D_L08_00223350;
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern u128 vector_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_trail(u128 *, u128 *, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 sound_play_class_at(s32, s32, void *, u8 *, s32);

/* Spray 45 effects from a record chosen by the object's data, then submit the object. */
void group_trigger_spray_effects(Object *object)
{
    void *data;
    s32 index;
    u8 *slot;
    s32 i;
    f32 speed;
    f32 scale;
    f32 angleA;
    f32 angleB;
    u128 direction;
    u8 *spawn;

    data = object->data;
    index = *(s32 *)((u8 *)data + 0x18);
    if (index == -1) {
        return;
    }
    slot = level_cuboids + (index << 7);
    for (i = 0x2C; i >= 0; i--) {
        angleA = angle_add(*(f32 *)(slot + 0x78), rand_range(-30.0f, 30.0f) * 0.017453292f);
        angleB = angle_add(*(f32 *)(slot + 0x74), rand_range(-10.0f, 45.0f) * 0.017453292f);
        scale = 1.0f;
        speed = 0.0166666675f;
        direction = vector_from_angles(&D_L08_00223350, rand_range(2.0f, 7.0f) * speed, angleA, angleB);
        spawn = particle_spawn_trail((u128 *)(slot + 0x30), &direction, 0.025f, scale, 0.6f, scale,
            (s32)rand_range(15.0f, 45.0f), 0x7F0050FF, 0x500050FF, 5, 0);
        if (spawn != 0) {
            spawn[2] = *D_00295398.palette;
        }
    }
    sound_play_class_at(1, 4, object, slot + 0x30, ((MobyClassView *)object)->classId);
}
