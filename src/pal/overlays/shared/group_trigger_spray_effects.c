#include "common.h"
#include "pal/object_data.h"
#include "pal/moby_class.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *D_002227A0;
typedef struct { u8 pad0[0x17C]; u8 *palette; } Effects;
extern Effects D_00295418;
extern s32 D_L08_002233D0;
extern f32 rand_range(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern u128 vector_from_angles_pal(void *, f32, f32, f32);
extern u8 *particle_spawn_trail(u128 *, u128 *, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 sound_play_class_at(s32, s32, void *, u8 *, s32);

/* Spray 45 effects from a record chosen by the object's data, then submit the object. */
void group_trigger_spray_effects(PalObject *object)
{
    void *data;
    s32 index;
    u8 *slot;
    s32 i;
    f32 six;
    f32 speed;
    f32 multiplier;
    f32 scale;
    f32 minimum;
    f32 angleA;
    f32 angleB;
    u128 direction;
    u8 *spawn;

    data = object->data;
    index = *(s32 *)((u8 *)data + 0x18);
    if (index == -1) {
        return;
    }
    slot = D_002227A0 + (index << 7);
    for (i = 0x2C; i >= 0; i--) {
        angleA = angle_add_pal(*(f32 *)(slot + 0x78), rand_range(-30.0f, 30.0f) * 0.017453292f);
        angleB = angle_add_pal(*(f32 *)(slot + 0x74), rand_range(-10.0f, 45.0f) * 0.017453292f);
        minimum = 2.0f;
        scale = 1.0f;
        speed = 0.020000001f;
        direction = vector_from_angles_pal(&D_L08_002233D0, rand_range(minimum, 7.0f) * speed, angleA, angleB);
        multiplier = 5.0f;
        six = 6.0f;
        spawn = particle_spawn_trail((u128 *)(slot + 0x30), &direction, 0.025f, scale, 0.6f, scale,
            (s32)((rand_range(15.0f, 45.0f) * multiplier + minimum) / six), 0x7F0050FF, 0x500050FF, 5, 0);
        if (spawn != 0) {
            spawn[2] = *D_00295418.palette;
        }
    }
    sound_play_class_at(1, 4, object, slot + 0x30, ((PalMobyClassView *)object)->classId);
}
