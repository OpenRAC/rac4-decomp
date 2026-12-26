#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    s32 buffer;
    u8 pad4[0xC];
    char title[0x40];
    u8 advance_done;
    u8 is_ending;
} MessageScreen;

typedef struct {
    s32 count;
    s32 items[5];
} List;

typedef struct {
    s32 f0;
    s32 text_id;
} LevelInfo;

typedef struct {
    u8 pad0[0xA8];
    s32 heap_ptr;
} MemoryLayout;

extern s32 level_change_get_to(void);
extern void level_change_set_has_scene(s32);
extern s32 level_get_challenge_set(s32);
extern LevelInfo *challenge_set_get(s32);
extern char *libc_strncpy(char *, const char *, u32);
extern char *text_get(s32);
extern void transition_scene_load(s32, s32);
extern void snd_banks_load(s32, List *);
extern void transition_scene_set_choices(s32, s32 *, s32);
extern void pack_entry_unpack(s32, s32 *, s32);
extern s32 transition_scene_pick_random(void);
extern void transition_scene_start(s32);
extern void scene_for_each_moby(void (*)(void));
extern void transition_scene_install_particle_updates(void);
extern void transition_scene_moby_setup(void);

u8 D_002209B4 = 0;
extern s32 split_screen_mode;
extern s32 transition_scene_moby_color;
extern s16 D_001DFC4A[];
extern MessageScreen message_screen;
extern u8 level_change_message_text[];
extern List transition_scene_sound_bank_ids;
extern List D_003DBFD8;
extern MemoryLayout memory_layout;
extern vu0_q hud_moby_lights[4];

/* Open the message screen: take its text, send the item lists, reserve its memory and set the corners it is drawn with. */
s32 transition_scene_begin_message(void)
{
    s32 size;
    s32 id;
    s32 base;
    LevelInfo *entry;
    vu0_q *corners;
    vu0_q low, wide, tall, tail, left;

    split_screen_mode = 0;
    message_screen.advance_done = 0;
    message_screen.is_ending = 0;
    id = level_change_get_to();
    level_change_set_has_scene(1);
    entry = challenge_set_get(level_get_challenge_set(id));
    if (D_002209B4) {
        if (level_change_message_text[0])
            libc_strncpy(message_screen.title, (char *)level_change_message_text, 0x40);
    } else {
        libc_strncpy(message_screen.title, text_get(entry->text_id), 0x40);
    }
    transition_scene_load(1, 0);
    snd_banks_load(5, &transition_scene_sound_bank_ids);
    if (D_002209B4)
        transition_scene_set_choices(4, D_003DBFD8.items, D_003DBFD8.count);
    else
        transition_scene_set_choices(4, transition_scene_sound_bank_ids.items, transition_scene_sound_bank_ids.count);
    base = memory_layout.heap_ptr;
    pack_entry_unpack(id, &size, base);
    message_screen.buffer = base;
    base += size;
    memory_layout.heap_ptr = base;
    transition_scene_moby_color = 0x2A2828;
    corners = hud_moby_lights;
    low = vu0_pair_const_q(0xBF000000, 0);
    wide = vu0_pair_const_q(0x3F19999A, 0x3F19999A);
    tall = vu0_pair_const_q(0x3F4CCCCD, 0x3F4CCCCD);
    tail = vu0_pair_const_q(0x3F4CCCCD, 0xBECCCCCD);
    left = vu0_pair_const_q(0xBF19999A, 0xBF19999A);
    corners[0] = pcpyld_asm(tail, tall);
    corners[1] = pcpyld_asm(low, left);
    corners[2] = pcpyld_asm(vu0_pair_const_q(0x3F19999A, 0xBECCCCCD), wide);
    corners[3] = pcpyld_asm(low, wide);
    transition_scene_start(transition_scene_pick_random());
    scene_for_each_moby(transition_scene_moby_setup);
    transition_scene_install_particle_updates();
    D_001DFC4A[0] = 1;
    return 1;
}
