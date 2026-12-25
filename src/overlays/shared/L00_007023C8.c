#include "common.h"
#include "names/level_00.h"
extern s32 is_multiplayer;
extern s32 D_0022318C;
extern u8 D_0036D330[];
extern s32 D_00223194;
s32 func_L00_005BC980(void *);
void func_L00_006FF348(s32);
void func_L00_0061E540(s32, void *);
void func_L00_007009A0(s32, s32, s32, s32);
void func_L00_007022E8(s32);
/* Ticks the message countdown, then either promotes the queued message or keeps showing the
   current one. Outside multiplayer it refreshes the weapon stats, then clears any of ten flags
   whose matching 16-bit value is above 500. */
void func_L00_007023C8(s32 arg0) {
    s32 state;
    s32 expired = func_L00_005BC980(&D_0022318C);
    s32 message_value = D_00223194;
    if (expired != 0) {
        func_L00_006FF348(message_value);
        state = is_multiplayer;
    } else {
        func_L00_0061E540(message_value, D_0036D330);
        func_L00_007009A0(-1, -1, 0, -1);
        state = is_multiplayer;
    }
    if (state != 1) {
        func_L00_007022E8(arg0);
    }
    {
        s16 *values = (s16 *)(arg0 + 0xC);
        u8 *flags = (u8 *)(arg0 + 2);
        s32 i = 9;
        do {
            i--;
            if (*flags != 0 && *values >= 0x1F5) *flags = 0;
            values++;
            flags++;
        } while (i >= 0);
    }
}
