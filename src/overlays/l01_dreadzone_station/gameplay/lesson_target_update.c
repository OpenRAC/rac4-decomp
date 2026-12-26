#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void moby_set_phase(void *, s32);
extern void moby_delete(void *);
extern s32 moby_mover_hold_position(void *);
extern s32 moby_motion_update(void *);
extern s32 sound_play_class_at(s32, s32, void *, void *, s32);
extern s32 lesson_target_init(void *);
extern void lesson_target_handle_hit(void *);
extern void lesson_target_update_shield(void *);
extern s32 lesson_target_is_aimed_at(void *, void *, s32);
extern s32 moby_set_far_drawing(void *, f32, f32, f32);
extern u8 *hero_pointers[];

/* Updates the object and selects a target or disables both objects in state four. */
void lesson_target_update(u8 *a0)
{
    u8 *fAC = *(u8 **)(a0 + 0xAC);
    if (lesson_target_init(a0))
        return;
    lesson_target_handle_hit(a0);
    switch (a0[0x20]) {
    case 2: {
        u8 **p;
        u8 *target;
        s32 i;
        u8 *entry;
        moby_mover_hold_position(a0);
        target = 0;
        i = 9;
        p = hero_pointers;
        entry = *p;
        do {
            if (entry) {
                s32 result = lesson_target_is_aimed_at(entry, a0, 0);
                target = result == 0 ? target : entry;
            }
            p++;
            entry = *p;
        } while (--i >= 0);
        if (a0[0x67] == 0 && target) {
            sound_play_class_at(2, 0, a0, target + 0xA0, *(s16 *)(a0 + 0xBC));
            moby_set_phase(a0, 1);
        } else if (a0[0x67] == 1 && !target) {
            moby_set_phase(a0, 0);
        }
        break;
    }
    case 4:
        moby_mover_hold_position(a0);
        if (!a0[0x23]) {
            moby_delete(*(void **)(fAC + 0x290));
            moby_delete(a0);
            *(s32 *)(a0 + 0x98) = 0;
            *(u16 *)(*(u8 **)(fAC + 0x290) + 0x34) |= 2;
            *(u16 *)(a0 + 0x34) |= 2;
            return;
        }
        break;
    }
    lesson_target_update_shield(a0);
    moby_motion_update(a0);
    moby_set_far_drawing(a0, 32.0f, -1.0f, 0.0f);
}