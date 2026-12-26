#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 b4;
    u8 b5;
    u8 pad2[2];
    s32 val;
} Opt;

typedef struct {
    s32 pad0;
    Opt opts[7];
    u8 pad3C[4];
    u8 mask;
    u8 pad41[0x1E0 - 0x41];
} Rec;

extern s32 memcard_state[];
extern Rec mp_profile_records[];
extern u32 mp_skin_unlock_flags[];
extern s32 mp_unlockable_skin_ids[];
extern u8 *mp_menu_manager;
extern u8 *first_player_pad;
s32 mp_edited_profile_index = 0;
s32 mp_profile_editor_new_profile = 0;
s32 D_002213D4 = 0;
extern void memcard_screen_set_state(s32);
extern s32 mp_screen_input_selected_widget();
extern s32 mp_profile_editor_activate_field(void *);
extern s32 func_L00_00752E40(void *);
extern s32 mp_profile_editor_try_login(void *);
extern void mp_profile_editor_refresh(void *);
extern s32 mp_profile_editor_edit_password(void *);
extern void mp_profile_editor_check_cheat_codes(void *);


/* Handles input on the profile editor: services a pending exit or keyboard request, updates the
   per-skin code progress and option widgets, and acts on confirm, back and left or right.
   Returns 1 when the input was consumed. */
s32 mp_profile_editor_handle_input(u8 *screen, s32 *input) {
    s32 *code_progress;
    u32 *masks;
    s32 *vals;
    Rec *rec;
    s32 i;
    s32 j;
    s32 r;
    s32 k;

    if ((mp_profile_editor_new_profile != 0 && memcard_state[2] == 2 && memcard_state[5] != 0)
        || (memcard_state[2] == 2 && memcard_state[4] != 0)) {
        if (((s32 (*)(u8 *))(*(void **)(*(u8 **)((u8 *)*(u8 **)(mp_menu_manager + 0x108) + 0x58) + 0x144)))(*(u8 **)(mp_menu_manager + 0x108)) == 0x1E) {
            mp_profile_editor_new_profile = 0;
            D_002213D4 = 7;
            return 1;
        }
        memcard_state[4] = 0;
        memcard_screen_set_state(0xB);
    }
    if (mp_edited_profile_index != -1 && (*(s32 *)(first_player_pad + 0x1A0) & 1)) {
        mp_profile_editor_check_cheat_codes(screen);
        mp_profile_editor_refresh(screen);
        return 1;
    }
    code_progress = (s32 *)(screen + 0x26C);
    for (j = 0; j < 5; j++) {
        if (code_progress[j] != -2) {
            code_progress[j] = 0;
        }
    }
    if (mp_edited_profile_index != -1) {
        for (i = 0; i < 5; i++) {
            if (mp_profile_records[mp_edited_profile_index].mask & mp_skin_unlock_flags[i]) {
                code_progress[i] = -2;
                ((void (*)(u8 *, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xD8)) + 0x58) + 0xD0)))((*(u8 **)(screen + 0xD8)), mp_unlockable_skin_ids[i]);
            }
        }
    }
    if (((s32 (*)(u8 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xB4)) + 0x58) + 0xC0)))((*(u8 **)(screen + 0xB4)))) {
        rec = &mp_profile_records[mp_edited_profile_index];
        k = ((s32 (*)(u8 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xB4)) + 0x58) + 0xA8)))((*(u8 **)(screen + 0xB4)));
        ((void (*)(u8 *, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xB8)) + 0x58) + 0xA4)))((*(u8 **)(screen + 0xB8)), rec->opts[k].b5);
        ((void (*)(u8 *, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xBC)) + 0x58) + 0xA4)))((*(u8 **)(screen + 0xBC)), rec->opts[k].b4);
        ((void (*)(u8 *, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xC0)) + 0x58) + 0xD4)))((*(u8 **)(screen + 0xC0)), rec->opts[k].val);
    }
    mp_profile_editor_refresh(screen);
    switch (*input) {
    case 7:
        r = mp_profile_editor_activate_field(screen);
        goto check;
    case 6:
        if (*(s32 *)((*(u8 **)(screen + 0xE8)) + 4) == 3) {
            break;
        }
        r = mp_profile_editor_try_login(screen);
        goto check;
    case 5:
        r = func_L00_00752E40(screen);
    check:
        if (r != 0) {
            return 1;
        }
        break;
    case 3:
    case 4:
        if (*(s32 *)(screen + 0x230) != 6) {
            break;
        }
        ((void (*)(u8 *, s32))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xC8)) + 0x58) + 0x18)))((*(u8 **)(screen + 0xC8)), *input);
        if (((s32 (*)(u8 *))(*(void **)(*(u8 **)((u8 *)(*(u8 **)(screen + 0xC8)) + 0x58) + 0x78)))((*(u8 **)(screen + 0xC8)))) {
            mp_profile_editor_edit_password(screen);
        }
        return 1;
    }
    return mp_screen_input_selected_widget(screen, *input) != 0;
}
