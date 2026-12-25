#include "common.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 unknown0[0x40];
    s32 phase;
    s32 changed;
    u8 unknown48[4];
    f32 fade;
} State;
extern State hud_health[];
extern s32 func_00506BB8(void);
extern s32 func_0049B418(f32 *, f32);
extern void func_00502520(void *);
extern void func_004A63F8(void);
extern void func_004A6490(void);
extern void func_004A66E8(void);
extern void func_004A6C78(void);

/* Updates the health HUD for a frame: fades it in or out, reads the values, animates and draws;
   closes the screen once faded out. */
void func_004A62F8(void *object)
{
    State *state = (State *)((u32)hud_health + (u32)func_00506BB8() * 0x50);

    switch (state->phase) {
    case 0:
        if (!(u8)func_0049B418(&state->fade, 1.0f)) {
            state->phase = 1;
        }
        func_004A63F8();
        break;
    case 1:
        break;
    case 2:
        if (!(u8)func_0049B418(&state->fade, 0.0f)) {
            func_00502520(object);
        }
        func_004A63F8();
        break;
    }
    func_004A6490();
    if (state->changed) {
        func_004A66E8();
    }
    func_004A6C78();
}
