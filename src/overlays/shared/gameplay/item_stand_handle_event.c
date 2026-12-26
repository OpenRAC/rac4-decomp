#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 level_game_time_view[];
#define D_00172378 (D_00172378_[0])
extern void func_L00_005DD4A0(void *);
extern void func_L00_005E77D0(void *, s32, s32);
extern s32 func_L00_006A91D0(s32);
extern void func_L00_006EC390(s32 *, void *, s32);
extern void item_stand_spawn_model(void *);
extern void item_stand_remove_model(void *object);
extern void item_stand_reset_model(void *, s32, s32);
extern void item_stand_give_to_player(void *, s32);
extern void item_stand_release_effects(void *object);
extern s16 sound_play_level_sound(s32 index, s32 arg1, s32 arg2, s32 arg3);

// Handle an incoming message by its type nibble: sync state, update target, or destroy.
void item_stand_handle_event(void *object, s32 *msg) {
    s32 value;
    s32 r;
    char *linked = *(char **)((char *)object + 0xAC);
    switch ((u32)*msg & 0xF) {
    case 0:
        func_L00_006EC390(msg, linked, 4);
        if (*(s32 *)linked == 0) {
            func_L00_005DD4A0(object);
            return;
        }
        item_stand_remove_model(object);
        item_stand_spawn_model(object);
        return;
    case 1:
        func_L00_006EC390(msg, &value, 4);
        r = func_L00_006A91D0(value);
        *(s32 *)(linked + 0x14) = value;
        if ((u32)(*(u8 *)((char *)object + 0x20) - 1) < 2) {
            item_stand_give_to_player(object, r);
        }
        item_stand_remove_model(object);
        item_stand_release_effects(object);
        *(s32 *)(linked + 0x10) = level_game_time;
        func_L00_005E77D0(object, 3, -1);
        return;
    case 2:
        item_stand_reset_model(object, -1, 0);
        sound_play_level_sound(0x15, 0, (s32)object, 0);
        return;
    }
}
