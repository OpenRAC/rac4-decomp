#include "common.h"
#include "object_record_lookup.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 pad0[7];
    s32 unk1C;
    s32 frame_save_buffer;
    s32 block_base_a;
    s32 block_base_b;
    s32 pad2C[8];
    u8 pad4C[3];
    u8 memory_ready;
} PauseMenu;

typedef struct {
    s32 pad0[2];
    s32 (*unk8)(void);
    s32 pad0C;
    s32 (*unk10)(void);
} Type004D33C0_Obj;

typedef struct {
    s32 pad0[5];
    s32 (*unk14)(void);
} Type004D33C0_Mgr;

extern s32 snd_dispatch_callbacks(void);
extern void snd_queue_command_17(s32 arg0);
extern void work_buffer_set_override(s32 arg0);
extern s32 level_change_is_pending(void);
extern s32 message_voice_stop(void);
extern void music_request_stop(void);
extern void voice_streams_resume_all(s32 *arg0, s32 arg1);
extern void pad_clear_history(u8 *arg0);
extern void func_004D3030(void);
extern void sound_update(void);
extern s32 sound_play_by_index(u32 index, s32 param_a, s32 param_b);
extern void packet_buffer_set_level_size(void);

extern PauseMenu pause_menu;
extern Type004D33C0_Mgr *challenge_hooks;
extern s32 pending_game_state;
extern s32 game_state;
extern u8 D_0021EE1A;
extern s32 D_002214D0;

/* Closes the pause menu: resets its buffers, asks the active object whether it is busy, resumes
   audio and streams if nothing holds them, clears pad history and restores state. */
void pause_menu_close(void) {
    Type004D33C0_Obj *obj;
    s32 busy;

    message_voice_stop();
    packet_buffer_set_level_size();
    pause_menu.block_base_a = 0;
    pause_menu.block_base_b = 0;
    pause_menu.unk1C = 0;
    if (pause_menu.memory_ready == 0) {
        pause_menu.frame_save_buffer = 0;
    }
    busy = 0;
    obj = class_vtable_get(0x208A, 0, 0x14);
    if (obj != 0 && obj->unk10 != 0 && obj->unk8 != 0 && obj->unk8() != 0) {
        busy = obj->unk10();
    }
    if (challenge_hooks->unk14() == 0 && level_change_is_pending() == 0 && busy == 0 &&
        pending_game_state != 5 && game_state != 5) {
        snd_queue_command_17(0xCD);
        voice_streams_resume_all(&D_002214D0, 1);
        music_request_stop();
    }
    snd_dispatch_callbacks();
    sound_update();
    pad_clear_history(0);
    D_0021EE1A = 0;
    work_buffer_set_override(0);
    if (pending_game_state == 0) {
        sound_play_by_index(0xFFFFFFFF, 0, 0);
    }
    func_004D3030();
}
