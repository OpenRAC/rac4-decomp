#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x10];
    u128 position;
} Target00493190;

typedef struct {
    u8 pad000[0x50];
    u128 f50;
    s32 f60;
    u8 pad064[0x74 - 0x64];
    s32 target_index;
    u8 pad078[0xA0 - 0x78];
    Target00493190 *targets[1];
    u8 pad0A4[0x38F - 0xA4];
    u8 f38F;
    u8 pad390[0x48A - 0x390];
    u8 f48A;
    u8 pad48B[0x498 - 0x48B];
    s32 has_look_point;
    u8 pad49C[0x4B0 - 0x49C];
    s32 f4B0;
    u8 pad4B4[0x4E0 - 0x4B4];
    u128 f4E0;
} Data00493190;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Data00493190 *pvars;
} Obj00493190;

extern void moby_set_far_drawing(void *, f32, f32, f32);
extern s32 moby_handle_hit(void *);
extern void frame_queue_push_ntsc(s32 arg0);
extern s32 target_list_update(void *);
extern s32 timer_tick_pal(s32 *);

/* Returns 0 in states 10, 12 and 13; else runs the update calls, copies f50 or the f74 target's f10 into f4E0, and polls the 0x4B0 timer. */
s32 creature_23ff_update_targeting(Obj00493190 *obj)
{
    Data00493190 *data = obj->pvars;
    Target00493190 *target;

    data->f48A = 0;
    if ((u32)(obj->state - 12) < 2) {
        return 0;
    }
    if (obj->state == 10) {
        return 0;
    }
    data->has_look_point = 0;
    moby_set_far_drawing(obj, 32.0f, -1.0f, 0.0f);
    moby_handle_hit(obj);
    frame_queue_push_ntsc((s32)obj);
    target_list_update(obj);
    if (data->f60 != 0) {
        data->f4E0 = data->f50;
        data->has_look_point = 1;
    } else if (data->target_index >= 0 && (target = data->targets[data->target_index]) != NULL) {
        data->f4E0 = target->position;
        data->has_look_point = 1;
    }
    if (data->f4B0 >= 0) {
        if (timer_tick_pal(&data->f4B0) != 0) {
            data->f38F = 0;
            data->f4B0 = -1;
        }
    }
    return 1;
}
