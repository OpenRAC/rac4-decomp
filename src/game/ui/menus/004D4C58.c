#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 mode;
    u32 flags;
    char pad8[0x1304];
    char context[0x6C];
    char pad1378[0x3A];
} State;
extern State shop_menu;
extern u32 frame_counter;
extern void func_005014B0(void *);
extern void func_004D5950(void);
extern void func_004D51C0(void);
extern s32 ui_list_update(void *);
extern void func_004D52D0(void);
extern void func_004D5550(void);
extern void *func_0046D820(s32);
extern f32 math_sin(f32);
extern void func_0046E728(void *);
extern void moby_update_pose(void *);
extern void moby_update_bounds(void *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
/* Per-frame update of the shop screen: runs its state, redraws the dirty parts and, for two
   objects, pulses the color and a rotation-like value with sines of the frame counter. */
void func_004D4C58(void *arg0)
{
    void *first;
    void *second;
    u32 packed;
    s32 phase;
    s32 shade;
    f32 volume;
    switch (shop_menu.mode) {
    case 0:
        shop_menu.mode = 2;
        break;
    case 2:
        func_004D5950();
        break;
    case 1:
        func_005014B0(arg0);
        break;
    }
    {
        State *state = &shop_menu;
        if (state->flags & 1) {
            func_004D51C0();
        }
        ui_list_update(state->context);
        if (state->flags & 2) {
            func_004D52D0();
        }
        if (state->flags & 4) {
            func_004D5550();
        }
        first = func_0046D820(0);
        second = func_0046D820(1);
        if (first == NULL || second == NULL) {
            return;
        }
        phase = ((s32)frame_counter & 0x3F) - 0x20;
        shade = (s32)(math_sin((f32)phase * 0.09817477315664291f) * 32.0f + 96.0f);
        packed = (u32)shade;
        packed = (packed << 24) | (packed << 16) | (packed << 8) | 0x80;
        *(u32 *)((u32)first + 0x60) = packed;
        volume = (f32)((s32)(frame_counter & 0x1FF) - 0x100) * 0.012271846644580364f;
        volume = math_sin(volume) * 0.5f;
        *(f32 *)((u32)first + 0xF8) = volume;
        func_0046E728(first);
        moby_update_pose(first);
        moby_update_bounds(first);
        *(u32 *)((u32)second + 0x60) = packed;
        volume = (f32)((s32)(frame_counter & 0x1FF) - 0x100) * 0.012271846644580364f;
        volume = math_sin(volume) * 0.5f;
        *(f32 *)((u32)second + 0xF8) = volume;
        func_0046E728(second);
        moby_update_pose(second);
        moby_update_bounds(second);
        moby_attach_to_joint(first, second, 5, 0);
    }
}
