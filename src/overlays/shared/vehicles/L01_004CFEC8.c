#include "common.h"
#include "names/resident_data.h"

extern void func_L00_0066CCE8(void *, s32);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern const s32 D_00220630;
extern s32 level_game_time[];

// Reset the object's flags and timers, then switch it to state 6.
void func_L01_004CFEC8(u8 *arg0) {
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
    *(s32 *)(obj + 0x200) = D_00220630;
    func_L01_00591BD8(arg0, 6, -1);
}
