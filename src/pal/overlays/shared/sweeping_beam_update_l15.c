/* cflags: -fno-gcse */
#include "common.h"
#include "overlay_asset_entry.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void func_L15_004A15B8(u8 *);
extern void destructible_update(u8 *);
extern u32 line_sound_create_empty(void);
extern s32 line_sound_set_source(u32, s32, s32, s32);
extern s32 line_sound_set_radius(u32, f32);
extern s32 line_sound_set_ends(u32, OverlayAssetVector *, OverlayAssetVector *);
typedef struct Obj Obj;
extern void moby_set_state(Obj *, u8, s32);
extern void sweeping_beam_aim(u8 *);

/* Dispatch on the object's state byte: init, arm, or hand off to the sibling update. */
void sweeping_beam_update_l15(u8 *obj)
{
    u8 *state;
    u8 kind;
    u8 flag;
    s32 armed;
    Obj *target;
    s32 mode;
    u32 id;

    if (obj[0x20] == 0) {
        do {
            func_L15_004A15B8(obj);
        } while (0);
        return;
    }
    destructible_update(obj);
    kind = obj[0x20];
    state = *(u8 **)(obj + 0xAC);
    if (kind == 1)
        goto state_one;
    if (kind == 2)
        goto state_two;
    return;

state_one:
    if (state[0x1AC] != kind)
        return;
    target = (Obj *)obj;
    mode = 2;
    goto call;

state_two:
    flag = obj[0xBE];
    if (((flag ^ 1) & 1) != 0) {
        obj[0xBE] = (u8)(flag | 1);
        armed = 1;
    } else {
        armed = 0;
    }
    if (armed != 0) {
        *(s32 *)(state + 0x19C) = 0;
        *(f32 *)(state + 0x1A0) = -7.0f;
        *(f32 *)(state + 0x1A4) = -7.0f;
        id = line_sound_create_empty();
        *(u32 *)(state + 0x1A8) = id;
        line_sound_set_source(id, 1, (s32)(u32)obj, -1);
        line_sound_set_radius(*(u32 *)(state + 0x1A8), 35.0f);
        line_sound_set_ends(*(u32 *)(state + 0x1A8), (OverlayAssetVector *)(obj + 0x10),
                         (OverlayAssetVector *)(obj + 0x10));
        *(s32 *)(state + 0x19C) = 0;
    }
    if (state[0x1AC] == 0) {
        target = (Obj *)obj;
        mode = 1;
call:
        moby_set_state(target, mode, -1);
    } else {
        sweeping_beam_aim(obj);
    }
}
