#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 online_session_state_short[];
extern u8 *hero_by_player[];
extern void func_L00_005DD4A0(void *);
extern void func_L00_006D2070(void *);
extern void func_L00_006A9748(void *);
extern void vehicle_release_hero(void *p, s32 a1);
extern void guber_reassign_departed_owner(s32, s32);
extern void message_queue_add(void *);

/* Scan up to ten slots for the entry owned by arg0 and release it, forwarding arg0's data. */
void hero_net_remove_remote(u8 *arg0) {
    u8 *s0;
    s32 i;
    s32 owner;

    i = 0;
    while (i < 10) {
        s0 = hero_by_player[i];
        if (s0 != 0) {
            owner = *(s32 *)(s0 + 0x2F28);
            if (owner != 0 && owner == (s32)arg0 && s0[0x266D] == 0) {
                if (online_session_state_short[0x7F9 + i] != 2) {
                    online_session_state_short[0x7F9 + i] = 2;
                    message_queue_add(arg0 + 0x18);
                }
                func_L00_006D2070(s0);
                func_L00_006A9748(*(void **)(s0 + 0x2EF0));
                func_L00_005DD4A0(*(void **)(s0 + 0x2EF0));
                *(void **)(s0 + 0x2EF0) = 0;
                *(s32 *)(s0 + 0x2F28) = 0;
                hero_by_player[i] = 0;
                vehicle_release_hero(s0, *(s32 *)arg0);
                guber_reassign_departed_owner(i, *(s32 *)arg0);
                return;
            }
        }
        i++;
    }
}
