/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "pal/callback_queue.h"
#include "pal/profile_001721E0.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"
void func_L00_007031C0(u8 *, s32);
void func_L00_007031F0(u8 *, s32);
void func_L00_00706160(s32);
/* Processes the head of the hero's queued-entry list once its time and player match: types 1 and
   2 run a handler and others expire after 1200 ticks, then the entry is popped. */
void hero_entry_queue_update(void *hero) {
    u8 *p;
    void *entry;
    u8 result;
    u8 index, kind;
    func_L00_00706160((s32)*(void **)((u8 *)hero + 0x26e4));
    p = *(void **)((u8 *)hero + 0x26e4);
    entry = *(void **)((u8 *)p + 0x2c);
    index = *(u8 *)((u8 *)hero + 0x2f10);
    if (entry != 0) {

        if ((s32)online_session_state_pal.region20.words.f218 >= *(s32 *)((u8 *)entry + 4) && index == *(u8 *)((u8 *)entry + 1)) {
            kind = *(u8 *)((u8 *)entry + 3);
            switch (kind) {
            case 1: func_L00_007031C0(p, index); result = 1; break;
            case 2: func_L00_007031F0(p, index); result = 1; break;
            default: result = (s32)((u32)*(s32 *)((u8 *)entry + 4) + 0x4b0U) < (s32)online_session_state_pal.region20.words.f218; break;
            }
            if (result) entry_queue_pop(*(void **)((u8 *)hero + 0x26e4));
        }
    }
}
