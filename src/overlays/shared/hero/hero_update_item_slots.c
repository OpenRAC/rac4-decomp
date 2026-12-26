#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct PalCallbackQueue PalCallbackQueue;
typedef struct PalCallbackQueueEntry PalCallbackQueueEntry;

PalCallbackQueueEntry *entry_queue_pop(PalCallbackQueue *queue);

/* The byte member is an object-representation view of the existing opaque region. */
union Type4Region20 {
    u8 bytes[0x208];
    struct {
        u8 opaque20[8];
        s32 f28;
        u8 opaque2C[8];
        s32 f34;
        u8 opaque38[0xA0];
        s32 fD8;
        u8 fDC;
        u8 opaqueDD[0x20];
        u8 fFD, fFE;
        u8 opaqueFF[0x1D];
        s32 f11C;
        u8 f120;
        u8 opaque121[3];
        s32 f124, f128;
        u8 opaque12c[0xEC];
        u32 f218;
        u8 opaque21c[0xC];
    } words;
};
typedef struct OnlineSessionProfile {
    s32 f0;
    u8 opaque04[8];
    u32 fC;
    s32 f10, f14;
    u8 opaque18[4];
    s32 f1C;
    union Type4Region20 region20;
    s32 f228;
    u8 pad22C[0x258 - 0x22C];
    s32 f258, f25C;
    u8 f260;
    u8 pad261[0x2D5 - 0x261];
    u8 f2D5, f2D6;
    u8 pad2D7[0x6A0 - 0x2D7];
    s32 f6A0[10];
    u8 pad6C8;
    u8 f6C9[16];
    u8 pad6D9[0x120];
    u8 slotState[10];
    u8 slotNames[10][16];
    u8 slotTeams[10];
} OnlineSessionProfile;
typedef char Type4RegionSizeCheck[(sizeof(union Type4Region20) == 0x208) ? 1 : -1];
typedef char Type4ViewSizeCheck[(sizeof(OnlineSessionProfile) == 0x8B0) ? 1 : -1];
extern OnlineSessionProfile online_session_state;

typedef void (*Update)(u8 *);
typedef void (*SlotMethod)(u8 *, s32);

extern s32 game_frame_count, level_frame_count, is_multiplayer;
extern u8 D_L00_002204C4[8];
extern void moby_set_anim(u8 *, s32, s32, f32);
extern void moby_set_anim_flags(u8 *, s32, s32, s32, f32);
extern void hero_cancel_weapon_action(u8 *);
extern void hero_release_item_slot(u8 *, s32, s32);
extern void hero_update_item_switch(u8 *, s32);
extern s64 hero_weapon_is_usable(u8 *, s32);
extern s32 hero_peek_weapon_event(u8 *, u8, s32, void *);
extern void func_L00_006FF428(u8 *, s32);
extern void func_L00_006FF458(u8 *, s32);
extern void func_L00_007023C8(s32);

#define F(p, T, o) (*(T *)((u8 *)(p) + (o)))

/* True when more than 1200 ticks of network time have passed since start. */
static inline s32 timed_out(OnlineSessionProfile *profile, u32 start)
{
    s32 result = 0;
    if ((s32)(start + 1200) < (s32)profile->region20.words.f218) result = 1;
    return result;
}

/* Returns the network state's current time. */
static inline s32 now(OnlineSessionProfile *profile)
{
    return (s32)profile->region20.words.f218;
}

/* Handles the first entry of the player's event queue when it is due for this weapon, and
   removes it once done or timed out. */
static inline void update_queue(u8 *p)
{
    u8 *queue, *entry;
    u8 index;
    s32 result;

    func_L00_007023C8(F(p, s32, 0x26E4));
    queue = F(p, u8 *, 0x26E4);
    entry = F(queue, u8 *, 0x2C);
    index = p[0x2F10];
    if (entry && now(&online_session_state) >= F(entry, s32, 4) && index == entry[1]) {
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
            result = timed_out(&online_session_state, F(entry, u32, 4));
            break;
        }
        if (result) entry_queue_pop(F(p, PalCallbackQueue *, 0x26E4));
    }
}

/* Calls an item moby's update, or on most frames skips it for a remote hero's item and only
   keeps its animation going. */
static inline void update_slot(u8 *hero, u8 *item)
{
    u8 deferred = 0;
    D_L00_002204C4[7] = deferred;
    if (!D_L00_002204C4[2] || (F(hero, s32, 0x2F10) & 7) == (game_frame_count & 7) || hero[0x266D] ||
        hero_peek_weapon_event(hero, 0, 1, 0) || hero_weapon_is_usable(hero, 0) || F(item, s16, 0xBC) == 0x18DF) {
        F(item, Update, 0xA8)(item);
    } else {
        deferred = 1;
        D_L00_002204C4[7] = deferred;
    }
    if (D_L00_002204C4[7]) {
        if (F(hero, s32, 0x38C) >= 21) hero_cancel_weapon_action(hero);
        if (item[0x55] & 2) {
            if (item[0x54] != 1 && F(item, u8 *, 0x24)[0xC] >= 2)
                moby_set_anim_flags(item, 1, 2, 0, 0.0f);
            else if (is_multiplayer == 1)
                F(item, s32, 0x48) = 0;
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
                    moby_set_anim(item, 1, 2, 0.0f);
                    item[0x55] &= 0xEF;
                    if (i == 0 && F(hero, s32, 0x2318) == 2 && F(hero, u8 *, 0x22F4)) {
                        moby_set_anim(F(hero, u8 *, 0x22F4), 1, 2, 0.0f);
                        F(hero, u8 *, 0x22F4)[0x55] &= 0xEF;
                    }
                }
                break;
            case 3:
                slot[0x230B]++;
                if ((item[0x55] & 2) || i == 1 || i == 0)
                    hero_release_item_slot(hero, i, level_frame_count + 2);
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
