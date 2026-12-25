#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void net_control_shutdown(s32);
extern void net_config_shutdown(void);
extern void func_00131A08(s32, s32);
extern void sceGsSyncVCallback(s32);
extern void func_00127600(s32);
extern void func_0013B810(s32, s32);
extern void func_0013B088(s32);
extern void pad_end(void);
extern void func_0013AFF8(void);
extern void mc_sync(s32, s32, s32);
extern void func_0013A0F0(void);

/* Shuts the hardware drivers down, stops the eight ports and blanks the display. */
void func_00159D00(void)
{
    s32 i;

    net_control_shutdown(0);
    net_config_shutdown();
    func_00131A08(0, 0);
    sceGsSyncVCallback(0);
    func_00127600(2);
    for (i = 0; i < 8; i++) {
        func_0013B810(i >= 4, i % 4);
    }
    func_0013B088(0);
    func_0013B088(1);
    pad_end();
    func_0013AFF8();
    mc_sync(0, 0, 0);
    func_0013A0F0();
    *(volatile s64 *)0x12000000 = 4;
    *(volatile s64 *)0x120000E0 = 0;
}
