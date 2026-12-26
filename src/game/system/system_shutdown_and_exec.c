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
extern u8 str_libnet[];

void screen_fade_to_black(s32, s32);
void disc_read_cancel(void);
void audio_stop_all(s32);
void disc_read_wait(s32);
void ez_net_ctl_get_status(Stat *, u8 *, s32);
void ez_net_ctl_down_interface(void);
void net_run_wait_update_callback(void);
void kernel_delay_thread(s32);
void net_control_shutdown(s32);
void net_config_shutdown(void);
void graphics_wait_paths_idle(s32, s32);
void sceGsSyncVCallback(s32);
void disable_intc_safe(s32);
void pad_port_close(s32, s32);
void mtap_port_close(s32);
void pad_end(void);
void mtap_clear_buffer(void);
void mc_sync(s32, s32, s32);
s32 mc_exit(void);
void dev9_shutdown(void);
s32 cd_init(s32);
void iop_module_unload_by_name(u8 *);
void ring_rpc_shutdown(void);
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

    screen_fade_to_black(5, 0);
    disc_read_cancel();
    audio_stop_all(1);
    disc_read_cancel();
    disc_read_wait(1);
    if (is_online_game == 1 && network_enabled[0] != 0) {
        ez_net_ctl_get_status(&status, buf, 0x40);
        n = 5000;
        if (status.x30 != 5 && status.x30 != 0) {
            ez_net_ctl_down_interface();
        }
        do {
            net_run_wait_update_callback();
            ez_net_ctl_get_status(&status, buf, 0x40);
            kernel_delay_thread(0x1F4);
            if (status.x30 == 5 || status.x30 == 0) {
                break;
            }
        } while (--n != -1);
        net_control_shutdown(0);
        net_config_shutdown();
    }
    graphics_wait_paths_idle(0, 0);
    sceGsSyncVCallback(0);
    disable_intc_safe(2);
    for (i = 0; i < 8; i++) {
        pad_port_close(i >= 4, i % 4);
    }
    mtap_port_close(0);
    mtap_port_close(1);
    pad_end();
    mtap_clear_buffer();
    mc_sync(0, 0, 0);
    mc_exit();
    if (is_online_game == 1) {
        dev9_shutdown();
    }
    cd_init(5);
    if (is_online_game == 1) {
        iop_module_unload_by_name(str_libnet);
        ring_rpc_shutdown();
    }
    sceSifExitCmd();
    n = 0x78;
    do {
        n--;
        sce_gs_sync_v(0);
    } while (n > 0);
    load_exec_ps2(path, argc, argv);
}
