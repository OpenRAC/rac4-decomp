#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct Type2 {
    u16 hold_frames;
    s16 frames_left;
    u8 segment_count;
    u8 _p5;
    u8 delete_when_done;
    u8 _p7[0x9];
    s32 style;
    u8 _p14[0x2C];
    u8 ribbon[1];
} Type2;

typedef struct Type1 {
    u8 _p0[0x20];
    u8 state;
    u8 _p21[0x8B];
    Type2 *vars;
    u8 _pB0[0xE];
    u8 fBE;
} Type1;

extern s32 draw_camera;
extern s32 draw_callbacks;

extern s32 func_L01_004340D0(u8 *moby, u8 *p, s32 arg2);
extern void moby_set_state(void *o, u8 state, s32 type);
extern void func_L01_0055B6A8(s32 arg0, u8 *list, s32 reverse);
extern s32 timer_tick_short(s16 *);
extern void func_L01_00558B80(void *context, u8 *state, s32 propagate);
extern void func_L01_00433E50(void *arg0);
extern void func_00452FB8(s32 arg0, void *state, s32 arg2);
extern s32 func_L01_0055B760(void *, const void *);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void moby_delete(void *);
extern void func_L01_00434608(void *object);


/* Per-frame state machine of an object driven by its state byte f20. */
void func_L01_00433EC0(Type1 *moby) {
    Type2 *vars = moby->vars;
    u8 segments;

    switch (moby->state) {
    case 0:
        segments = vars->segment_count;
        segments = segments < 8 ? segments : 7;
        vars->segment_count = segments > 1 ? segments : 1;
        func_L01_004340D0((u8 *)moby, (u8 *)vars, 0);
        return;
    case 2:
        if (!(moby->fBE & 4)) {
            return;
        }
        moby_set_state(moby, 1, -1);
    case 1:
        func_L01_0055B6A8((s32)&draw_camera, vars->ribbon, 0);
        vars->frames_left = vars->hold_frames;
        moby_set_state(moby, 3, -1);
    case 3:
        if (vars->frames_left != 0 && timer_tick_short(&vars->frames_left)) {
            moby->fBE &= ~4;
        }
        if (!(moby->fBE & 4)) {
            func_L01_00558B80(&draw_camera, vars->ribbon, 0);
            moby_set_state(moby, 4, -1);
        }
        func_L01_00433E50(moby);
        func_00452FB8((s32)&draw_camera, vars->ribbon, vars->style);
        callback_list_append(&draw_callbacks, func_L01_00434608, moby);
        return;
    case 4:
        if (moby->fBE & 4) {
            func_L01_0055B6A8((s32)&draw_camera, vars->ribbon, 0);
            vars->frames_left = vars->hold_frames;
            moby_set_state(moby, 3, -1);
        }
        func_L01_00433E50(moby);
        func_00452FB8((s32)&draw_camera, vars->ribbon, vars->style);
        if (func_L01_0055B760(&draw_camera, vars->ribbon)) {
            callback_list_append(&draw_callbacks, func_L01_00434608, moby);
            return;
        }
        if (vars->delete_when_done) {
            moby_delete(moby);
        } else {
            moby_set_state(moby, 2, -1);
        }
        return;
    }
}
