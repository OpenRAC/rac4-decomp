#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    void *x0;
    u8 pad4[0xC - 0x4];
    s32 xC;
} Sess;

typedef struct {
    u8 pad0[0x1D4];
    s32 x1D4;
} MemcardState;

extern Sess *level_patch_table;
extern s32 level_patch_download_data;
extern s32 level_patch_download_size;
extern struct { s32 v; } mp_menu_manager;
extern MemcardState memcard_state_pal;

extern s32 mp_record_read_and_unwrap(Sess *, s32, s32, s32, s32 *);
extern s32 memcard_request_patch_write(Sess *, s32);
extern char *text_get(s32);
extern s32 mp_menu_show_message_box_pal(s32 a0, s32 a1, char *text, s32 a3, void *t0, s32 t1, f32 scale, s32 t2);
extern s32 dnas_record_unwrap(Sess *, s32, s32 *);
extern void level_patches_apply(s32);
extern void mp_profile_poll_record_read(void);

/* Reads the record into the `level_patch_table` buffer and unwraps it, showing message dialogs as needed.
   Returns 1 on success; on failure it clears the buffer, shows an error and returns 0. */
s32 mp_profile_read_dnas_record(void) {
    s32 buf[4];
    s32 h;

    if (mp_record_read_and_unwrap(level_patch_table, level_patch_download_data, level_patch_download_size, 0x10000, buf) == 0) {
        if (memcard_request_patch_write(level_patch_table, buf[0]) != 0) {
            h = mp_menu_manager.v;
            mp_menu_show_message_box_pal(h, 0, text_get(0x3776), 4, mp_profile_poll_record_read, 0, 0.6f, 0);
            if (memcard_state_pal.x1D4 != 0) {
                h = mp_menu_manager.v;
                mp_menu_show_message_box_pal(h, 0, text_get(0x3789), 4, 0, 0, 0.6f, 0);
                memcard_state_pal.x1D4 = 0;
            }
        }
        if (dnas_record_unwrap(level_patch_table, 0x10000, buf) == 0) {
            level_patches_apply(0x50);
            return 1;
        }
    }
    *(s32 *)level_patch_table = 0;
    level_patch_table->xC = 0;
    {
        s32 hh = mp_menu_manager.v;
        mp_menu_show_message_box_pal(hh, 0, text_get(0x3789), 4, 0, 0, 0.6f, 0);
    }
    return 0;
}
