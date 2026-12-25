/* cflags: */
/* C from the PAL source src/pal/game/system/system_shutdown_and_exec.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Stat {
    u8 pad0[0x30];
    s32 x30;
    u8 pad34[0xC];
} Stat;

extern s32 is_online_game;
extern u8 network_enabled[];
extern u8 D_0021EF00[];

void func_004494E8(s32, s32);
void func_001638E8(void);
void func_004E4C50(s32);
void func_001634A8(s32);
void ez_net_ctl_get_status(Stat *, u8 *, s32);
void ez_net_ctl_down_interface(void);
void func_0015A050(void);
void func_00127A08(s32);
void net_control_shutdown(s32);
void net_config_shutdown(void);
void func_00131A08(s32, s32);
void sceGsSyncVCallback(s32);
void func_00127600(s32);
void func_0013B810(s32, s32);
void func_0013B088(s32);
void pad_end(void);
void func_0013AFF8(void);
void mc_sync(s32, s32, s32);
s32 func_0013A0F0(void);
void func_00159F78(void);
s32 func_001376B0(s32);
void func_0045F460(u8 *);
void func_00155BF0(void);
void sceSifExitCmd(void);
s32 sce_gs_sync_v(s32);
void load_exec_ps2(s32, s32, s32);

/* Shuts the game down, including the network, pads, memory card and sound, then executes another
   program with the given arguments. */
void system_shutdown_and_exec(s32 path, s32 argc, s32 argv) {
    Stat status;
    u8 buf[0x40];
    s32 n;
    s32 i;

    func_004494E8(5, 0);
    func_001638E8();
    func_004E4C50(1);
    func_001638E8();
    func_001634A8(1);
    if (is_online_game == 1 && network_enabled[0] != 0) {
        ez_net_ctl_get_status(&status, buf, 0x40);
        n = 5000;
        if (status.x30 != 5 && status.x30 != 0) {
            ez_net_ctl_down_interface();
        }
        do {
            func_0015A050();
            ez_net_ctl_get_status(&status, buf, 0x40);
            func_00127A08(0x1F4);
            if (status.x30 == 5 || status.x30 == 0) {
                break;
            }
        } while (--n != -1);
        net_control_shutdown(0);
        net_config_shutdown();
    }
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
    if (is_online_game == 1) {
        func_00159F78();
    }
    func_001376B0(5);
    if (is_online_game == 1) {
        func_0045F460(D_0021EF00);
        func_00155BF0();
    }
    sceSifExitCmd();
    n = 0x78;
    do {
        n--;
        sce_gs_sync_v(0);
    } while (n > 0);
    load_exec_ps2(path, argc, argv);
}
