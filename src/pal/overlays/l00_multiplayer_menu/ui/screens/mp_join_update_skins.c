#include "common.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct MpProfile {
    u8 pad0[0x40];
    u8 unlocked_skins;
    u8 pad41[0x9B];
    u8 active;
    u8 padDD[0x103];
} MpProfile;

typedef struct PadRecord {
    u8 pad0[0x1A8];
    s32 buttons_pressed;
    u8 pad1AC[0x414];
} PadRecord;

typedef struct Obj {
    u8 pad0[0x264];
    s32 pad[4];
    s32 skin[4];
    u8 pad284[0x10];
    u8 ready[4];
} Obj;

extern MpProfile mp_profiles[];
extern PadRecord main_pad[];
extern s32 mp_skin_unlock_flags[];
extern s32 mp_unlockable_skin_ids[];

s32 mp_skin_count_pal(u8 *);
void *libc_memset(void *, s32, unsigned int);
void mp_menu_play_sound(s32);
void mp_preview_model_set_class(s32, s32);

/* Lets each joined player who is not ready step their skin choice left or right, wrapping and
   skipping taken or locked skins. */
void mp_join_update_skins(Obj *menu) {
    s32 taken[64];
    s32 skin_count;
    s32 i;
    s32 k;
    u32 j;
    s32 step;
    s32 buttons;
    MpProfile *p;
    PadRecord *pad;

    skin_count = mp_skin_count_pal((u8 *)menu);
    libc_memset(taken, 0, 0x100);
    for (k = 0; k < 5; k++) {
        taken[mp_unlockable_skin_ids[k]] = 1;
    }
    for (i = 0; i < 5; i++) {
        for (k = 0; k < 0xF00; k += 0x1E0) {
            p = (MpProfile *)((u8 *)mp_profiles + k);
            if (p->active != 0 && (p->unlocked_skins & mp_skin_unlock_flags[i]) != 0) {
                taken[mp_unlockable_skin_ids[i]] = 0;
            }
        }
    }
    for (j = 0; j < 4; j++) {
        if (~menu->pad[j] == 0 || menu->ready[j] != 0) {
            continue;
        }
        pad = &main_pad[menu->pad[j]];
        buttons = pad->buttons_pressed;
        if (buttons & 0x8000) {
            step = -1;
        } else if (buttons & 0x2000) {
            step = 1;
        } else {
            step = 0;
        }
        if (step != 0) {
            mp_menu_play_sound(0x57);
            do {
                menu->skin[j] += step;
                if (menu->skin[j] < 0) {
                    menu->skin[j] += skin_count;
                }
                menu->skin[j] %= skin_count;
            } while (taken[menu->skin[j]] == 1);
            mp_preview_model_set_class(menu->skin[j], j);
        }
    }
}
