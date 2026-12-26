/* cflags: @divpad */
#include "common.h"
#include "names/core.h"
#include "names/frontbin.h"
#include "names/resident_data.h"

typedef struct MemoryLayout {
    char _p0[0x20];
    u8 *load_buffer;
} MemoryLayout;
typedef struct DiscFileTable {
    char _p0[0x64C];
    s32 base_sector;
    char _p650[8];
    s32 text_sector;
    s32 text_sector_count;
    char _p660[0x28];
    s32 startup_sector;
    s32 startup_sector_count;
} DiscFileTable;
typedef struct GameSettings {
    s32 f0;
    char _p4[0xAF];
    u8 fB3;
    char _pB4[9];
    u8 language;
} GameSettings;
typedef struct PadState {
    char _p0[0x1A0];
    s32 buttons;
} PadState;
typedef struct MusicState {
    char _p0[7];
    u8 f7;
    char _p8[0x1C];
    s32 f24;
    char _p28[0x14];
    s16 queued_track;
    char _p3E[2];
    u8 f40;
    u8 f41;
    u8 f42;
    u8 f43;
    s32 channel0_handle;
    char _p48[6];
    s16 channel0_state;
    char _p50[0x1C];
    s32 channel1_handle;
    char _p70[6];
    s16 channel1_state;
    char _p78[0x44];
    s32 channel3_handle;
    char _pC0[6];
    s16 channel3_state;
} MusicState;
typedef struct StreamedBankState {
    s32 bank0_id;
    char _p4[0x1C];
    s32 bank1_id;
    char _p24[0x1C];
    s32 bank2_id;
    char _p44[0x14];
    s32 bank3_id;
    char _p5C[0x14];
    s32 bank4_id;
} StreamedBankState;
typedef struct Port {
    char _p0[0x56C];
    s32 f56C;
    char _p570[0x50];
} Port;
/* Clears one word of each of the eight ports. */
static __inline__ void clear_ports(Port *ports) {
    s32 *word = &ports->f56C;
    s32 n = 0;

    for (;;) {
        *word = 0;
        n++;
        word += sizeof(Port) / sizeof(*word);
        if (n >= 8) {
            return;
        }
    }
}

typedef struct Hero {
    char _p0[0x2E20];
    f32 health;
} Hero;
typedef struct Block {
    char _p0[8];
    char f8[0x20];
    s32 f28[12];
    s32 f58[10];
} Block;
typedef struct SoundSystem {
    char _p0[0x90];
    s32 sound_handles[0x84];
} SoundSystem;

extern s32 *hero_count_ptr;
extern u8 D_0021EF00;
extern u8 D_0021EE08;
extern MemoryLayout memory_layout;
extern DiscFileTable disc_file_table;
extern GameSettings game_settings;
extern Hero *frontend_hero_list[10];
extern MusicState music_state;
extern s32 D_0021EDB4;
extern s32 game_state;
extern s32 D_0021EDB0;
extern s32 game_state_frame_count;
extern s32 frontend_frame_count;
extern s32 D_0021EDD0;
extern u8 *sound_table;
extern u8 frontend_sound_data[];
extern char *level_file_load_state[2];
extern s32 frontend_return_screen;
extern void *level_patch_table;
extern s32 frontend_exit_requested;
extern PadState *first_player_pad;
extern PadState *second_player_pad;
extern u64 elapsed_timer_ticks;
extern u8 D_001170D0[];
extern s32 vram_alloc_ptr;
extern s32 vram_alloc_base;
extern StreamedBankState streamed_bank_state_full;
extern Port main_pad[8];
extern s32 vram_layout[];
extern s32 D_0021E2E4;
extern s32 cutscene_skip_flags;
extern s32 D_0023A600[];
extern f32 frame_delta_seconds;
extern f32 frame_time_used_fraction;
extern SoundSystem sound_system;
extern s32 next_level;
s32 frontend_banner_active = 0;
u8 *frontend_memory_base = 0;
u8 *frontend_data_bundle_buffer = 0;
u8 *D_0021E1D0 = 0;
u8 *frontend_text_load_buffer = 0;
s32 frontend_idle_frames = 0;
s32 frontend_fade_color = 0x80000000;

extern void func_FB_00453918(void);
extern void staging_buffer_pool_reset(void);
extern void disc_read_reset(void);
extern void func_FB_004E61B0(void);
extern void func_FB_0045ED80(void);
extern void func_FB_00447090(void);
extern void func_FB_004E62C8(void);
extern void func_FB_004E6CF8(void);
extern void func_FB_00463070(void);
extern void func_FB_0045F080(void);
extern void disc_read_wait(s32);
extern u32 disc_read_blocking(s32, void *, u32, u32, u32, s32, s32);
extern void func_FB_00458A58(s32, s32, s32);
extern void func_FB_00458AB0(void);
extern void func_FB_00458B48(s32);
extern void func_FB_00447E08(void);
extern s32 sce_gs_sync_v(s32);
extern void func_FB_00458A88(void);
extern s32 func_FB_00488978(s32);
extern u32 func_FB_00468A00(const void *, void *);
extern void func_FB_00487C40(u8 *, s32);
extern u8 *func_FB_00437BF0(s32);
extern void func_FB_00461308(void);
extern void func_FB_00437A58(u16);
extern void func_FB_0047DD68(void);
extern void func_FB_004952D8(void);
extern s32 func_FB_00495310(void);
extern void func_FB_00495920(s32, s32);
extern void func_FB_0045FD08(void);
extern void func_FB_00460038(void);
extern void func_FB_004600E8(void);
extern void func_FB_00460090(void);
extern void snd_cd_read_sync(s32, s32, u8 *);
extern void func_FB_0045C0E0(s32, s32, s32);
extern void func_FB_0045FD50(u8 *);
extern void func_FB_0045FCA8(u8 *);
extern void func_FB_00452CD8(void *, u32);
extern void func_FB_004E60E0(u8 *);
extern void func_FB_004E6398(void);
extern void func_FB_004E6318(void);
extern void func_FB_00458D60(void);
extern void func_FB_00458E38(s32);
extern void func_FB_0048F568(void);
extern void frontend_banner_update(void);
extern int func_FB_004E6AE8(u8 *, s32, s32, s32);
extern void func_FB_00449518(s32, s32, s32, s32, u64);
extern void func_FB_004462F0(void);
extern void func_FB_004482E8(s32);
extern s32 func_FB_00504768(s32);
extern void func_FB_004955D8(void);
extern void func_FB_00495618(s32);
extern void func_FB_004956F8(void);
extern void func_FB_00495768(s32);
extern void func_FB_00495730(void);
extern void func_FB_00448418(void);
extern s32 func_FB_00499E10(s32);
extern int func_FB_0045BED0(void *, s32);
extern int func_FB_0045C010(void *);
extern void func_FB_004E3D00(s32, s32, s32, s32, s32, s32);
extern void func_FB_00488490(void);
extern void func_FB_004DF548(void);
extern void disc_read_update(f32);
extern void func_FB_00465158(void);
extern void func_FB_00463B48(void);
extern void func_FB_004E64C0(s32);
extern void func_FB_00447FE0(void);
extern void snd_queue_command_06_no_callback(s32);
extern void func_FB_004E12D8(void);
extern void func_FB_0045F0F0(void);

// Starts the game: loads the start-up data, then runs the title screen's loop until a level is asked for and hands over to it.
void frontend_run(void) {
    u8 *data;
    u8 *texts;
    Hero *hero;
    s32 n;
    s32 i;
    s32 k;
    s32 h;
    s32 state;

    D_0021EF00 = 0;
    *hero_count_ptr = 1;
    D_0021EE08 = 1;
    *hero_count_ptr = 1;
    frontend_banner_active = 1;
    func_FB_00453918();
    clear_ports(main_pad);
    staging_buffer_pool_reset();
    disc_read_reset();
    func_FB_004E61B0();
    func_FB_0045ED80();
    vram_alloc_ptr = vram_layout[11];
    vram_alloc_base = vram_layout[11];
    vram_layout[13] = 0x50000;
    vram_layout[14] = 0xA0000;
    vram_layout[15] = 0xC0000;
    vram_layout[16] = 0xE0000;
    vram_layout[17] = 0x110000;
    vram_layout[18] = 0x1C0000;
    vram_layout[19] = 0x1D0000;
    vram_layout[12] = 0;
    streamed_bank_state_full.bank1_id = -1;
    streamed_bank_state_full.bank2_id = -1;
    streamed_bank_state_full.bank3_id = -1;
    streamed_bank_state_full.bank0_id = -1;
    streamed_bank_state_full.bank4_id = -1;
    music_state.f24 = -1;
    music_state.queued_track = -1;
    music_state.f41 = 0;
    music_state.f42 = 0;
    music_state.f43 = 0;
    music_state.channel0_handle = 0;
    music_state.channel0_state = 0;
    music_state.channel1_handle = 0;
    music_state.channel1_state = 0;
    music_state.channel3_handle = 0;
    music_state.channel3_state = 0;
    vram_layout[20] = 0x1E0000;
    music_state.f40 = 0x20;
    music_state.queued_track = -1;

    func_FB_00447090();
    func_FB_004E62C8();
    func_FB_004E6CF8();
    func_FB_00463070();
    func_FB_0045F080();
    frontend_memory_base = memory_layout.load_buffer;
    frontend_data_bundle_buffer = frontend_memory_base + 0x400000;
    D_0021E1D0 = frontend_data_bundle_buffer + 0x300000;
    frontend_text_load_buffer = D_0021E1D0 + 0x100000;
    disc_read_wait(1);
    disc_read_blocking(0, frontend_data_bundle_buffer, disc_file_table.startup_sector + disc_file_table.base_sector, disc_file_table.startup_sector_count, 0, 0, 0);
    func_FB_00458A58(0, 0, 0);
    func_FB_00458AB0();
    func_FB_00458B48(0);
    func_FB_00447E08();
    for (n = 0, hero = frontend_hero_list[0]; n < 10; n++, hero = frontend_hero_list[n]) {
        if (hero != 0) {
            hero->health = 1.0f;
        }
    }
    music_state.f7 = 0;
    D_0021EDB4 = -2;
    game_state = 0;
    D_0021EDB0 = 0;
    game_state_frame_count = 0;
    frontend_frame_count = 0;
    sce_gs_sync_v(0);
    func_FB_00458A88();
    frontend_frame_count = 0;
    sce_gs_sync_v(0);
    func_FB_00458A88();
    func_FB_00488978(1);
    data = frontend_data_bundle_buffer;
    func_FB_00468A00(data + ((Block *)data)->f58[8], memory_layout.load_buffer);
    func_FB_00487C40(memory_layout.load_buffer, 0);
    D_0021EDD0 = 0x52;
    sound_table = frontend_sound_data;
    for (i = 0; i < 4; i++) {
        func_FB_00468A00(data + ((Block *)data)->f58[i * 2], func_FB_00437BF0(i));
    }
    for (k = 0; k < 6; k++) {
        ((Block *)data)->f28[k * 2] -= 8;
    }
    level_file_load_state[1] = ((Block *)data)->f8;
    func_FB_00461308();
    func_FB_00437A58(game_settings.language);
    func_FB_0047DD68();
    func_FB_004952D8();
    func_FB_00495310();
    func_FB_00495920(0, 2);
    func_FB_0045FD08();
    func_FB_00460038();
    func_FB_004600E8();
    func_FB_00460090();
    texts = frontend_text_load_buffer;
    snd_cd_read_sync(disc_file_table.text_sector + disc_file_table.base_sector, disc_file_table.text_sector_count, texts);
    func_FB_00468A00(texts, D_0021E1D0);
    if (frontend_return_screen == 2) {
        *hero_count_ptr = 1;
        func_FB_0045C0E0(0, 1, -1);
        func_FB_0045FD08();
        func_FB_0045FD50(D_0021E1D0);
    }
    if (level_patch_table != 0) {
        func_FB_00452CD8(level_patch_table, 0x10000);
    }
    while (frontend_exit_requested == 0) {
        if (first_player_pad->buttons != 0 || second_player_pad->buttons != 0) {
            frontend_idle_frames = 0;
        }
        elapsed_timer_ticks += *(volatile u32 *)0x10000800;
        *(volatile u32 *)0x10000800 = 0;
        func_FB_004E60E0(D_001170D0);
        func_FB_004E6398();
        func_FB_004E6318();
        func_FB_00458D60();
        func_FB_00458E38(1);
        func_FB_00458AB0();
        func_FB_00458B48(0);
        state = game_state;
        vram_alloc_ptr = vram_layout[11];
        switch (state) {
        case -1:
        case 0:
            if (frontend_banner_active != 0) {
                func_FB_0048F568();
                frontend_banner_update();
                break;
            }
            func_FB_004E6AE8(func_FB_00437BF0(D_0021E2E4) + 0x10, vram_layout[1], 0x200, 0x1A0);
            func_FB_00449518(0, 0x1A0, 0, 0x200, frontend_fade_color);
            func_FB_0048F568();
            if (frontend_fade_color != 0) {
                frontend_fade_color -= 0x1000000;
            }
            func_FB_004462F0();
            func_FB_004482E8(0);
            func_FB_004462F0();
            func_FB_00504768(0);
            func_FB_004462F0();
            func_FB_004955D8();
            func_FB_004462F0();
            func_FB_00495618(0);
            func_FB_004462F0();
            func_FB_004956F8();
            func_FB_004462F0();
            func_FB_00495768(0);
            func_FB_004462F0();
            func_FB_00495730();
            func_FB_004462F0();
            func_FB_00448418();
            func_FB_004462F0();
            if (func_FB_00499E10(0) == 0x20) {
                if (++frontend_idle_frames > 7200) {
                    D_0023A600[0] = 1;
                    cutscene_skip_flags = 0;
                    if (game_settings.fB3 != 0) {
                        func_FB_0045BED0(D_0023A600, 0x17);
                    } else {
                        func_FB_0045BED0(D_0023A600, 0x18);
                    }
                    func_FB_0045C010(D_0023A600);
                    frontend_idle_frames = 0;
                }
            }
            break;
        case 1:
            func_FB_004E3D00(0, 0, 0, 0, 0, 0);
            break;
        case 3:
        case 4:
        case 16:
            func_FB_0048F568();
            func_FB_00488978(0);
            func_FB_00488490();
            break;
        }
        game_state_frame_count++;
        func_FB_004DF548();
        disc_read_update(frame_delta_seconds);
        func_FB_00465158();
        func_FB_00463B48();
        func_FB_004E64C0(1);
        frame_time_used_fraction = (f32)*(volatile u32 *)0x10000800 /
                     (game_settings.f0 != 1 ? game_settings.f0 / 2 * 9600.0f + 9600.0f : 11520.0f);
        func_FB_00447FE0();
        func_FB_0047DD68();
        if (game_state != state) {
            game_state_frame_count = 0;
        }
        frontend_frame_count++;
        sce_gs_sync_v(0);
    }
    for (h = 0; h < 0x84; h++) {
        if (sound_system.sound_handles[h] != 0) {
            snd_queue_command_06_no_callback(sound_system.sound_handles[h]);
            sound_system.sound_handles[h] = 0;
        }
    }
    func_FB_004600E8();
    if ((u32)(next_level - 0x29) < 0xF || (u32)(next_level - 0x3D) < 0xF || next_level == 0) {
        func_FB_0045FD50(D_0021E1D0);
    } else {
        func_FB_0045FCA8(D_0021E1D0);
    }
    func_FB_004E12D8();
    func_FB_0045F0F0();
}
