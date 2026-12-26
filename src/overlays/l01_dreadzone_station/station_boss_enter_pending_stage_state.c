#include "common.h"
#include "names/levels.h"

extern void func_L00_005FE4A8(u8 *obj, f32 a, f32 b, f32 c);
extern s32 station_boss_get_stage_state(u8 *obj);
extern void station_boss_enter_state(void *arg0, s32 arg1, s32 arg2, s32 arg3);

// Select a value from the object's state and pass it on to `station_boss_enter_state`.
void station_boss_enter_pending_stage_state(u8 *obj) {
    u8 *p;
    s32 v;
    p = *(u8 **)(obj + 0xAC);
    func_L00_005FE4A8(obj, 0.00775701925f, 0.00775701925f, 0.418879062f);
    v = *(s32 *)(p + 0x798);
    if (v > 0) {
        station_boss_enter_state(obj, v, -1, 0);
    } else {
        station_boss_enter_state(obj, station_boss_get_stage_state(obj), -1, 0);
    }
}
