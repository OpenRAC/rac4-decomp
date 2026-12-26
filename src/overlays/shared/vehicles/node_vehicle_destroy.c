#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_0066CCE8(void *, s32);
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern const s32 guber_uid_none;
extern s32 level_game_time[];

// Reset the object's flags and timers, then switch it to state 6.
void node_vehicle_destroy(u8 *arg0) {
    u8 *obj;
    u8 *sub;

    *(s32 *)(arg0 + 0x98) = 0;
    *(u16 *)(arg0 + 0x34) = (*(u16 *)(arg0 + 0x34) | 0x41) & ~0x1000;
    obj = *(u8 **)(arg0 + 0xAC);
    sub = obj + 0x200;
    func_L00_0066CCE8(arg0, 1);
    *(s32 *)(sub + 4) = 1;
    *(s32 *)(sub + 8) = level_game_time[0];
    *(s32 *)(obj + 0x20C) = 0;
    *(s32 *)(obj + 0x50) = 0;
    *(s32 *)(obj + 0x200) = guber_uid_none;
    moby_set_state_level(arg0, 6, -1);
}
