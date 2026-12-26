#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
    u8 pad40[0x24];
    f32 f64[3];
    u8 pad70[0x1C];
    s16 type;
    u8 pad8E[0x22];
} Camera;

typedef struct {
    u8 pad0[0xC];
    void (*update)(Camera *);
    void (*f10)(Camera *);
} CameraTypeHandlers;

typedef struct {
    u8 pad0[0x50];
    Camera *current_camera;
    u8 pad54[0x470 - 0x54];
} PlayerCamera;

extern PlayerCamera cameras[];
extern Camera camera_object_slots[][0x30];
extern u8 camera_candidate_flags[][0x30];
extern CameraTypeHandlers camera_type_handlers[];
extern void camera_run_pre_handler(Camera *o);
extern s32 camera_test_transition(s32 idx, Camera *cand, Camera *cur);
extern void camera_switch_to(Camera *o, s32 arg1);
extern void func_0043A908(s32 arg0, void *arg1);
extern void camera_view_callbacks_run(s32 a);

/* Lets `camera_test_transition` pick the best flagged object of slot idx, runs its type's +0xC handler, copies its +0x30 xyz to +0x64. */
s32 camera_select_and_run(s32 idx)
{
    Camera *best = ((PlayerCamera *)((u32)idx * 0x470 + (u32)cameras))->current_camera;
    void (*fn)(Camera *);
    s32 changed;
    s32 i;

    changed = 0;
    camera_run_pre_handler(best);
    for (i = 0; i < 0x30; i++) {
        if (camera_candidate_flags[idx][i] != 0) {
            Camera *obj = &camera_object_slots[idx][i];

            if (obj != best && camera_test_transition(idx, obj, best) != 0) {
                best = obj;
                changed = 1;
            }
        }
    }
    if (changed) {
        camera_switch_to(best, 0);
    }
    fn = camera_type_handlers[best->type].update;
    func_0043A908(idx, best);
    if (fn != 0) {
        fn(best);
    }
    vec_unpack(best->f64, best->position);
    camera_view_callbacks_run(idx);
    return -1;
}
