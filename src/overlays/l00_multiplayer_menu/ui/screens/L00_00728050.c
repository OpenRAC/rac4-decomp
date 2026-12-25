#include "common.h"

extern u8 D_00220A20;
extern void func_L00_0070A0C8(s32);
extern void func_L00_0070A138(s32);
extern void func_L00_0071B478(u8 *);
extern void func_L00_0071BE80(u8 *);
u8 D_gp_a = 0;

/* Leaves the chat screen: unregisters the header widgets, gives the borrowed text entry widget
   its saved settings back and runs the page cleanup. */
void func_L00_00728050(u8 *screen) {
    u8 *p;

    D_00220A20 = 0;
    D_gp_a = 0;
    func_L00_0070A0C8(0);
    func_L00_0070A138(0);
    p = *(u8 **)(screen + 0x2870);
    (*(void (**)(u8 *))(*(u8 **)(p + 0x58) + 0x140))(p);
    *(u8 *)(*(u8 **)(screen + 0x2870) + 0x264) = 1;
    {
        u8 t = screen[0x2874];
        *(u8 *)(*(u8 **)(screen + 0x2870) + 0xA8) = t;
    }
    {
        u8 t = screen[0x2875];
        *(u8 *)(*(u8 **)(screen + 0x2870) + 0xA9) = t;
    }
    *(s32 *)(*(u8 **)(screen + 0x2870) + 0x250) = *(s32 *)(screen + 0x2878);
    *(s32 *)(*(u8 **)(screen + 0x2870) + 0x254) = *(s32 *)(screen + 0x287C);
    func_L00_0071B478(screen);
    func_L00_0071BE80(screen);
}
