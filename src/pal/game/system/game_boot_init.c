#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 state;
    u8 pad4[0xAF];
    u8 language;
    u8 padB4[9];
    u8 screen;
} Options;

typedef struct {
    u8 pad0[0x2C];
    s32 f2C;
    s32 f30;
    u8 pad34[0xFE - 0x34];
    u8 name[0x260 - 0xFE];
    u8 f260;
    u8 f261;
    u8 pad262;
    u8 f263;
} OnlineSessionState;

typedef struct {
    s32 bank0_id;
    u8 pad4[0x1C];
    s32 bank1_id;
    u8 pad24[0x1C];
    s32 bank2_id;
    u8 pad44[0x14];
    s32 bank3_id;
    u8 pad5C[0x14];
    s32 bank4_id;
} StreamedBankState;

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30 - 0x14];
    s32 f30;
    s32 f34;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
} VramLayout;

typedef struct {
    u8 pad0[0x64C];
    s32 base;
    u8 pad650[8];
    s32 offset;
    s32 sectors;
} Toc;

extern Options game_settings;
extern OnlineSessionState online_session_state_pal;
extern StreamedBankState streamed_bank_state_full;
extern VramLayout vram_layout_pal;
extern Toc disc_file_table_pal;
extern u8 game_boot_pass_count;
extern s32 progressive_scan;
extern u8 D_0021DEA0;
u8 D_0021EF90 = 1;
extern s32 current_level;
extern u8 game_vsync_callback[];
extern u8 D_0010F1E0[];
extern u8 str_cdrom0_dnas300_img[];
extern u8 D_L01_00243900[];
extern u8 popup_queue[];
extern u8 disc_toc_buffer[];
extern u8 D_01E9A000[];

extern void gs_reset_path(void);
extern s32 sceDmaReset(s32);
extern void video_reset_mode(void);
extern void dma_init(void);
extern void video_setup_screen(s32);
extern void sceGsSyncVCallback(void *);
extern void packet_buffer_set_level_size(void);
extern void memory_layout_init_level(void);
extern void dma_buffer_reset(void);
extern void func_004E8F90(void);
extern void frame_draw_state_setup(void);
extern void cd_init(s32);
extern s32 cd_disk_ready_with_fallback(s32);
extern s32 sif_reboot_iop(void *);
extern s32 sif_iop_sync(void);
extern void sif_rpc_init(s32);
extern void disable_interrupts(void);
extern void sce_sif_init_iop_heap(void);
extern void enable_interrupts(void);
extern void sce_lf_reset(void);
extern void disc_set_media_mode(void);
extern void fs_reset(void);
extern void snd_cd_read_sync_pal(s32, s32, void *);
extern void flush_cache(s32);
extern void memcard_names_init(void *);
extern void vif0_send_chain_once(void *);
extern void disc_toc_load(void *);
extern void file_decompress_from_disc_buffer(void *, s32);
extern void func_004618C0(void);
extern void iop_boot_modules_load(s32);
extern void staging_buffer_pool_init(void);
extern void music_state_init(void);
extern s32 func_0045E850__pal(s32);
extern void libc_strcpy(void *, s32);
extern void mp_profiles_reset_defaults(void);
extern void memcard_library_init(void);
extern void screen_info_setup(void);
extern void view_setup_projection(void);
extern void func_004648C8(void);
extern s32 scf_get_language(void);
extern s32 scf_get_screen_type(void);
extern void fill_words(void *, s32, s32);
extern void sce_gs_set_def_load_image(void *, s16, s16, s16, s32, s32, s16, s16);
extern void sceGsExecLoadImage(void *, void *);
extern s32 graphics_wait_paths_idle(s32, s32);
extern void sound_streaming_start_without_banks(void);
extern void iop_extra_modules_load(s32);
extern void sound_bank_streaming_start(s32);
extern void boot_texture_load(void);
extern void boot_register_fonts(s32);
extern void popup_queue_init(void *);

static __inline__ void reset_profile(s32 level) {
    online_session_state_pal.name[0] = 0;
    online_session_state_pal.f260 = 0;
    online_session_state_pal.f263 = 1;
    online_session_state_pal.f261 = 1;
    online_session_state_pal.f2C = 0;
    online_session_state_pal.f30 = level % 22;
}

/* Boot initialization: resets the video and IOP, loads the disc table and front end, sets up the
   default profile and video layout and applies the console language and screen type. */
void game_boot_init(void) {
    u32 buffer[512];
    u8 *load_address;

    gs_reset_path();
    sceDmaReset(1);
    D_0021DEA0 = 0xFF;
    if (!game_boot_pass_count) {
        progressive_scan = 0;
        game_settings.language = 0;
    }
    video_reset_mode();
    dma_init();
    video_setup_screen(1);
    sceGsSyncVCallback(game_vsync_callback);
    packet_buffer_set_level_size();
    memory_layout_init_level();
    packet_buffer_set_level_size();
    dma_buffer_reset();
    func_004E8F90();
    frame_draw_state_setup();
    cd_init(0);
    cd_disk_ready_with_fallback(0);
    while (!sif_reboot_iop(str_cdrom0_dnas300_img)) {}
    while (!sif_iop_sync()) {}
    sif_rpc_init(0);
    disable_interrupts();
    sce_sif_init_iop_heap();
    enable_interrupts();
    sce_lf_reset();
    cd_init(0);
    cd_disk_ready_with_fallback(0);
    disc_set_media_mode();
    fs_reset();
    game_settings.state = 1;
    snd_cd_read_sync_pal(1000, 1, buffer);
    flush_cache(0);
    memcard_names_init(buffer);
    vif0_send_chain_once(D_0010F1E0);
    disc_toc_load(disc_toc_buffer);
    load_address = D_01E9A000 - (disc_file_table_pal.sectors << 11);
    snd_cd_read_sync_pal(disc_file_table_pal.offset + disc_file_table_pal.base, disc_file_table_pal.sectors, load_address);
    file_decompress_from_disc_buffer(load_address, 0x1000000);
    func_004618C0();
    iop_boot_modules_load(0x1000000);
    staging_buffer_pool_init();
    music_state_init();
    reset_profile(1);
    libc_strcpy(online_session_state_pal.name, func_0045E850__pal(0x14BE));
    mp_profiles_reset_defaults();
    cd_disk_ready_with_fallback(0);
    vram_layout_pal.f30 = 0;
    vram_layout_pal.f34 = 0x50000;
    vram_layout_pal.f38 = 0xA0000;
    vram_layout_pal.f3C = 0xC0000;
    vram_layout_pal.f40 = 0xE0000;
    vram_layout_pal.f44 = 0x110000;
    vram_layout_pal.f48 = 0x1C0000;
    vram_layout_pal.f4C = 0x1D0000;
    vram_layout_pal.f50 = 0x1E0000;
    streamed_bank_state_full.bank0_id = -1;
    streamed_bank_state_full.bank1_id = -1;
    streamed_bank_state_full.bank2_id = -1;
    streamed_bank_state_full.bank3_id = -1;
    streamed_bank_state_full.bank4_id = -1;
    cd_disk_ready_with_fallback(0);
    memcard_library_init();
    screen_info_setup();
    view_setup_projection();
    dma_buffer_reset();
    cd_disk_ready_with_fallback(0);
    func_004648C8();
    if (!game_boot_pass_count) {
        switch (scf_get_language()) {
        case 2:
            game_settings.screen = 2;
            break;
        case 3:
            game_settings.screen = 4;
            break;
        case 4:
            game_settings.screen = 3;
            break;
        case 5:
            game_settings.screen = 5;
            break;
        case 1:
        default:
            game_settings.screen = 0;
            break;
        }
    }
    if (!game_boot_pass_count) {
        switch (scf_get_screen_type()) {
        case 1:
            game_settings.language = 1;
            break;
        case 0:
        case 2:
            game_settings.language = 0;
            break;
        }
    }
    fill_words(D_L01_00243900, 0x80808080, 0x100);
    sce_gs_set_def_load_image(buffer, vram_layout_pal.f10 >> 8, 1, 0, 0, 0, 8, 8);
    flush_cache(0);
    sceGsExecLoadImage(buffer, D_L01_00243900);
    graphics_wait_paths_idle(0, 0);
    if (!D_0021EF90) {
        sound_streaming_start_without_banks();
    } else {
        s32 level = current_level;

        if (level - 0x29 < 0xFu || level - 0x3D < 0xFu || level == 0 || level == 0x1A0A || level == 0x25EC) {
            iop_extra_modules_load(0x1000000);
        } else {
            sound_bank_streaming_start(0x1000000);
        }
    }
    boot_texture_load();
    boot_register_fonts(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    popup_queue_init(popup_queue);
}
