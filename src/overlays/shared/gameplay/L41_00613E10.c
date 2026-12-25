#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
} Type1;

typedef struct {
    u8 pad0[0x2C];
    Type1 *f2C;
} Type2;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} Type3;

extern void func_L00_006FF428(u8 *table, s32 arg1);
extern void func_L00_006FF458(u8 *arg0, s32 arg1);
extern void entry_queue_pop(s32 arg0);
extern void func_L00_007023C8(s32 arg0);
extern u8 D_172160[];

/* Processes the head of the hero's queued-entry list once its time and player match: types 1 and
   2 run a handler and others expire after 1200 ticks, then the entry is popped. */
void func_L41_00613E10(u8 *hero) {
    Type2 *queue_owner;
    Type1 *entry;
    s32 done;
    s32 player;

    func_L00_007023C8(*(s32 *)(hero + 0x26E4));
    queue_owner = *(Type2 **)(hero + 0x26E4);
    entry = queue_owner->f2C;
    player = hero[0x2F10];
    if (entry != 0) {
        if (((Type3 *)D_172160)->f218 >= entry->f4 && player == entry->f1) {
            switch (entry->f3) {
            case 1:
                func_L00_006FF428((u8 *)queue_owner, player);
                done = 1;
                break;
            case 2:
                func_L00_006FF458((u8 *)queue_owner, player);
                done = 1;
                break;
            default:
                done = ((Type3 *)D_172160)->f218 > entry->f4 + 0x4B0;
                break;
            }
            if (done != 0) {
                entry_queue_pop(*(s32 *)(hero + 0x26E4));
            }
        }
    }
}
