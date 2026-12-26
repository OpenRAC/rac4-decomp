#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int s128 __attribute__((mode(TI)));
extern void camera_follow_override_distance(s32 index, s32 copy_to_alt, f32 value, f32 rate);
extern void camera_follow_override_height(s32 index, f32 value, f32 rate);
extern void camera_follow_override_tilt(s32 index, f32 value);
extern void func_L00_0058E2F8(s32 index, s32 mode);
extern s32 func_L00_005F1208(s128 a, s32 b);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern void *hero_pointers_short[];

/* Walks the ten-slot object table and applies the state block's rate, angle and mode to each live entry. */
void camera_override_volume_update(u8 *object) {
    u8 *state;
    void **slot;
    void *cur;
    s32 i;
    s32 flag;
    s32 mode;

    state = *(u8 **)(object + 0xAC);
    switch (object[0x20]) {
    case 0:
        object[0x30] = 0xFF;
        moby_set_state_level(object, 1, -1);
        /* fallthrough */
    case 1:
        cur = hero_pointers_short[0];
        slot = &hero_pointers_short[0];
        for (i = 0; i < 10; i++) {
            if (cur != NULL) {
                flag = *(s32 *)state;
                if (flag != -1 && func_L00_005F1208(*(s128 *)((u8 *)cur + 0xA0), flag) != 0) {
                    camera_follow_override_distance(*(s32 *)((u8 *)cur + 0x2F10), 0, *(f32 *)(state + 4), 0.003f);
                    camera_follow_override_tilt(*(s32 *)((u8 *)cur + 0x2F10), *(f32 *)(state + 8) * 0.017453292f);
                    camera_follow_override_height(*(s32 *)((u8 *)cur + 0x2F10), 2.0f, 0.003f);
                    mode = *(s32 *)(state + 0xC);
                    if (mode == -1) {
                    } else if (mode == 1) {
                        func_L00_0058E2F8(*(s32 *)((u8 *)cur + 0x2F10), -1);
                    } else if (mode == 2) {
                        func_L00_0058E2F8(*(s32 *)((u8 *)cur + 0x2F10), 1);
                    } else if (mode == 3) {
                        func_L00_0058E2F8(*(s32 *)((u8 *)cur + 0x2F10), 2);
                    }
                }
            }
            slot++;
            cur = *slot;
        }
        return;
    }
}
