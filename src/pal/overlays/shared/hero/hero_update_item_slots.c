#include "common.h"
#include "pal/callback_queue.h"
#include "pal/profile_001721E0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef void (*Update)(u8 *);
typedef void (*SlotMethod)(u8 *, s32);

extern s32 game_frame_count, D_0022228C, D_0021E734;
extern u8 D_L00_00220574[8];
extern void moby_set_anim_ntsc(u8 *, s32, s32, f32);
extern void moby_set_anim_flags_ntsc(u8 *, s32, s32, s32, f32);
extern void hero_cancel_weapon_action(u8 *);
extern void hero_release_item_slot(u8 *, s32, s32);
extern void hero_update_item_switch(u8 *, s32);
extern s64 hero_weapon_is_usable_ntsc(u8 *, s32);
extern s32 hero_peek_weapon_event(u8 *, u8, s32, void *);
extern void func_L00_006FF428(u8 *, s32);
extern void func_L00_006FF458(u8 *, s32);
extern void func_L00_007023C8(s32);

#define F(p, T, o) (*(T *)((u8 *)(p) + (o)))

static inline s32 timed_out(Type4 *profile, u32 start)
{
    s32 result = 0;
    if ((s32)(start + 1200) < (s32)profile->region20.words.f218) result = 1;
    return result;
}

static inline s32 now(Type4 *profile)
{
    return (s32)profile->region20.words.f218;
}

static inline void update_queue(u8 *p)
{
    u8 *queue, *entry;
    u8 index;
    s32 result;

    func_L00_007023C8(F(p, s32, 0x26E4));
    queue = F(p, u8 *, 0x26E4);
    entry = F(queue, u8 *, 0x2C);
    index = p[0x2F10];
    if (entry && now(&online_session_state_pal) >= F(entry, s32, 4) && index == entry[1]) {
        switch (entry[3]) {
        case 1:
            func_L00_006FF428(queue, index);
            result = 1;
            break;
        case 2:
            func_L00_006FF458(queue, index);
            result = 1;
            break;
        default:
            result = timed_out(&online_session_state_pal, F(entry, u32, 4));
            break;
        }
        if (result) entry_queue_pop(F(p, PalCallbackQueue *, 0x26E4));
    }
}

static inline void update_slot(u8 *p, u8 *obj)
{
    u8 deferred = 0;
    D_L00_00220574[7] = deferred;
    if (!D_L00_00220574[2] || (F(p, s32, 0x2F10) & 7) == (game_frame_count & 7) || p[0x266D] ||
        hero_peek_weapon_event(p, 0, 1, 0) || hero_weapon_is_usable_ntsc(p, 0) || F(obj, s16, 0xBC) == 0x18DF) {
        F(obj, Update, 0xA8)(obj);
    } else {
        deferred = 1;
        D_L00_00220574[7] = deferred;
    }
    if (D_L00_00220574[7]) {
        if (F(p, s32, 0x38C) >= 18) hero_cancel_weapon_action(p);
        if (obj[0x55] & 2) {
            if (obj[0x54] != 1 && F(obj, u8 *, 0x24)[0xC] >= 2)
                moby_set_anim_flags_ntsc(obj, 1, 2, 0, 0.0f);
            else if (D_0021E734 == 1)
                F(obj, s32, 0x48) = 0;
        }
    }
}

/* Updates the hero's six item slots: advances their timers and animations, handles the queued
   weapon event of the first slot and calls each item moby's update. */
void hero_update_item_slots(u8 *hero)
{
    s32 i;
    for (i = 0; i < 6; i++) {
        u8 *slot = hero + i * 0x50;
        u8 *item = F(slot, u8 *, 0x22F0);
        if (item) {
            switch (F(slot, s32, 0x2314)) {
            case 2:
                F(slot, s32, 0x2310)++;
                hero_update_item_switch(hero, i);
                if (((item[0x55] & 2) || game_frame_count < 10) && !item[0x54] && F(item, u8 *, 0x24)[0xC] >= 2) {
                    moby_set_anim_ntsc(item, 1, 2, 0.0f);
                    item[0x55] &= 0xEF;
                    if (i == 0 && F(hero, s32, 0x2318) == 2 && F(hero, u8 *, 0x22F4)) {
                        moby_set_anim_ntsc(F(hero, u8 *, 0x22F4), 1, 2, 0.0f);
                        F(hero, u8 *, 0x22F4)[0x55] &= 0xEF;
                    }
                }
                break;
            case 3:
                slot[0x230B]++;
                if ((item[0x55] & 2) || i == 1 || i == 0)
                    hero_release_item_slot(hero, i, D_0022228C + 2);
                break;
            }
            F(F(hero, u8 *, 0x14), SlotMethod, 0x44)(hero, i);
            if (!i) update_queue(hero);
            if (F(hero, s32, 0x1AE0) == 2 && hero[0x266D] && !i && F(hero, s32, 0x2318) != 1)
                continue;
            if (item && item[0x20] != 0xFE && item[0x20] != 0xFD && i != 5 && F(item, Update, 0xA8)) {
                update_slot(hero, item);
                if (!i && F(hero, s32, 0x2318) == 2) {
                    item = F(hero, u8 *, 0x22F4);
                    if (item) update_slot(hero, item);
                }
            }
        } else {
            hero_update_item_switch(hero, i);
        }
    }
}
