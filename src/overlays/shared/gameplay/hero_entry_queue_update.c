#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0;
    u8 player;
    u8 f2;
    u8 type;
    s32 start_time;
} HeroQueueEntry;

typedef struct {
    u8 pad0[0x2C];
    HeroQueueEntry *head_entry;
} Type2;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} Type3;

extern void func_L00_006FF428(u8 *table, s32 arg1);
extern void func_L00_006FF458(u8 *arg0, s32 arg1);
extern void entry_queue_pop(s32 arg0);
extern void func_L00_007023C8(s32 arg0);
extern u8 online_session_state_short[];

/* Processes the head of the hero's queued-entry list once its time and player match: types 1 and
   2 run a handler and others expire after 1200 ticks, then the entry is popped. */
void hero_entry_queue_update(u8 *hero) {
    Type2 *queue_owner;
    HeroQueueEntry *entry;
    s32 done;
    s32 player;

    func_L00_007023C8(*(s32 *)(hero + 0x26E4));
    queue_owner = *(Type2 **)(hero + 0x26E4);
    entry = queue_owner->head_entry;
    player = hero[0x2F10];
    if (entry != 0) {
        if (((Type3 *)online_session_state_short)->f218 >= entry->start_time && player == entry->player) {
            switch (entry->type) {
            case 1:
                func_L00_006FF428((u8 *)queue_owner, player);
                done = 1;
                break;
            case 2:
                func_L00_006FF458((u8 *)queue_owner, player);
                done = 1;
                break;
            default:
                done = ((Type3 *)online_session_state_short)->f218 > entry->start_time + 0x4B0;
                break;
            }
            if (done != 0) {
                entry_queue_pop(*(s32 *)(hero + 0x26E4));
            }
        }
    }
}
