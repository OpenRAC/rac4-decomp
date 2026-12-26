#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x40];
    u8 mask;
    u8 pad41[0x1E0 - 0x41];
} Rec;

extern s32 libc_strlen(u8 *);
extern u8 *libc_strcpy(u8 *, u8 *);
extern s32 text_get(s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, s32, s32, s32, f32);
extern s32 mp_profile_editor_button_for_digit(void *, u32, s32);
extern void mp_news_uppercase(s32, u8 *);
extern u8 *mp_menu_manager;
extern u8 *first_player_pad;
extern u8 *mp_session;
extern u8 mp_profile_names[];
extern Rec mp_profile_records[];
extern u32 mp_skin_unlock_flags[];
extern s32 mp_cheat_code_hash_multipliers[];
extern s32 mp_unlockable_skin_ids[];
extern s32 mp_cheat_code_text_ids[];
s32 mp_edited_profile_index = 0;

/* Derives an eight-button code for each of five unlockables from a hash of the upper-cased
   profile name and advances it as buttons are pressed; a completed code shows a message, sets
   the unlock bit in the profile and selects the new skin. A wrong direction button resets that
   code. */
void mp_profile_editor_check_cheat_codes(u8 *screen) {
    u8 name[0x20];
    s32 len;
    s32 hash;
    s32 i;
    s32 j;
    s32 *progress;
    u32 v;
    s32 sh;
    s32 flags;
    s32 bit;
    u8 *ctx;
    s32 t;
    Rec *profile;
    u32 nib;
    s32 code_length;

    len = libc_strlen(mp_profile_names + mp_edited_profile_index * 0x1E0);
    if (len == 0) {
        return;
    }
    hash = 0;
    libc_strcpy(name, mp_profile_names + mp_edited_profile_index * 0x1E0);
    mp_news_uppercase(*(s32 *)(mp_session + 0x68), name);
    for (j = 0; j < len; j++) {
        hash += name[j] * (j + 1);
    }
    progress = (s32 *)(screen + 0x26C);
    nib = 0xF;
    code_length = 8;
    for (i = 0; i < 5; i++) {
        v = hash * mp_cheat_code_hash_multipliers[i];
        if (progress[i] >= 0) {
            sh = progress[i] * 4;
            bit = mp_profile_editor_button_for_digit(screen, (v & (nib << sh)) >> sh, 0);
            flags = *(s32 *)(first_player_pad + 0x1C4);
            if (flags & bit) {
                if (++progress[i] == code_length) {
                    ctx = mp_menu_manager;
                    t = text_get(mp_cheat_code_text_ids[i]);
                    mp_menu_show_message_box(ctx, t, text_get(0x3431), 4, 0, 0, 0, 0.6f);
                    profile = &mp_profile_records[mp_edited_profile_index];
                    profile->mask |= mp_skin_unlock_flags[i];
                    ((void (*)(u8 *, s32))(*(void **)(*(u8 **)(*(u8 **)(screen + 0xD8) + 0x58) + 0xD0)))(*(u8 **)(screen + 0xD8), mp_unlockable_skin_ids[i]);
                    ((void (*)(u8 *, s32))(*(void **)(*(u8 **)(*(u8 **)(screen + 0xD8) + 0x58) + 0xA4)))(*(u8 **)(screen + 0xD8), mp_unlockable_skin_ids[i]);
                    progress[i] = -2;
                }
            } else if (flags & 0xF000) {
                progress[i] = -1;
            }
        }
    }
}
