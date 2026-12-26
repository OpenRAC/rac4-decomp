#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

extern u8 sound_streaming_started_without_banks;
extern u8 sound_bank_streaming_started;
extern u8 iop_extra_modules_loaded;
extern u8 iop_multiplayer_module_lists[];
extern char str_inet_service[];
extern char str_net_configuration[];
extern u8 str_icon_cdrom0_cnf_icon_sys_1[];
extern char str_inet_control[];
extern u8 str_no_auto[];
extern char str_dev9_2[];
extern char str_inet_smap_driver[];
extern char str_inet_ppp[];
extern char str_inet_pppo_e_driver[];
extern char str_iop_msif_rpc_interface[];
extern char str_libnet_2[];
extern u8 str_send_delay_4[];
extern char str_usb_driver[];
extern u8 str_hub_1[];
extern char str_eznetcnf_2[];
extern char str_lgkbm_2[];
extern u8 str_max_kbd_1[];
extern char str_lg_aud[];
extern u8 str_maxstream_4096[];
extern char str_eznetctl_inet_2[];
extern char str_loading_multiplayer_modules[];

extern void iop_module_lists_init(void *menu, s32 count);
extern void iop_module_list_add(void *menu, const char *label, void *owner,
                          void *stats, s32 bytes, s32 dataSize,
                          const void *data, s32 kind);
extern void iop_module_lists_load(void *menu, s32 count, const char *title);
extern s32 sound_streaming_start(u32 mask, s32 mode);

/* Unless one of three state flags is set, builds the second module list from the archive (14
   entries, some with load arguments), loads it, starts a sound or stream request and sets
   `iop_extra_modules_loaded`. */
void iop_extra_modules_load(u8 *archive)
{
    u8 *list;

    if (sound_streaming_started_without_banks || iop_extra_modules_loaded || sound_bank_streaming_started) {
        return;
    }
    list = iop_multiplayer_module_lists;
    iop_module_lists_init(list, 1);
    iop_module_list_add(list, str_inet_service, archive, archive + 0x48,
                  0x40E00, 0, 0, 14);
    iop_module_list_add(list, str_net_configuration, archive, archive + 0x50,
                  0xCD00, 62, str_icon_cdrom0_cnf_icon_sys_1, 12);
    iop_module_list_add(list, str_inet_control, archive, archive + 0x58,
                  0x9100, 18, str_no_auto, 15);
    iop_module_list_add(list, str_dev9_2, archive, archive + 0x68,
                  0x2900, 0, 0, 10);
    iop_module_list_add(list, str_inet_smap_driver, archive, archive + 0x70,
                  0x8600, 0, 0, 19);
    iop_module_list_add(list, str_inet_ppp, archive, archive + 0x80,
                  0x18B00, 0, 0, 16);
    iop_module_list_add(list, str_inet_pppo_e_driver, archive, archive + 0x88,
                  0x7500, 0, 0, 17);
    iop_module_list_add(list, str_iop_msif_rpc_interface, archive, archive + 0x60,
                  0x2600, 0, 0, 11);
    iop_module_list_add(list, str_libnet_2, archive, archive + 0x78,
                  0x6100, 14, str_send_delay_4, 18);
    iop_module_list_add(list, str_usb_driver, archive, archive + 0x90,
                  0x15F00, 43, str_hub_1, 20);
    iop_module_list_add(list, str_eznetcnf_2, archive, archive + 0xA0,
                  0x3000, 0, 0, 13);
    iop_module_list_add(list, str_lgkbm_2, archive, archive + 0xB0,
                  0x2A00, 28, str_max_kbd_1, 21);
    iop_module_list_add(list, str_lg_aud, archive, archive + 0x98,
                  0xCC00, 15, str_maxstream_4096, 22);
    iop_module_list_add(list, str_eznetctl_inet_2, archive, archive + 0xA8,
                  0x3500, 0, 0, 23);
    iop_module_lists_load(list, 1, str_loading_multiplayer_modules);
    sound_streaming_start(0x8000, 3);
    iop_extra_modules_loaded = 1;
}
