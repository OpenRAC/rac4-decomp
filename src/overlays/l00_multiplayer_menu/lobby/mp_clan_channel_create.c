#include "common.h"
#include "pal/dialog_71d890.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    char text[0x40];
    char detail[0x20];
    s32 length;
    s32 kind;
    s32 tail[4];
} MenuRequestText;

typedef struct {
    u8 pad00[0x3C];
    s32 *selection;
    u8 pad40[0x20];
    u8 *flags;
} Session;

extern Session *mp_session;
extern void *mp_menu_manager;
extern char mp_clan_channel_text_format[];
extern char D_00220A78[];
extern u8 mp_chat_log_wrapped;
extern s32 mp_chat_log_next;

extern s32 libc_sprintf(char *, const char *, ...);
extern const char *text_get(s32);
extern s32 mp_channel_create(u8 *, MenuRequestText *, s32 *);
extern s32 mp_channel_join(u8 *, s32, const char *, s32);
extern s32 mp_menu_show_message_box(void *, s32, s32, s32, PalDialogPredicate, s32, f32, s32);

/* Uses the request descriptor and dialog retry pattern from matched routine L00_0070F288. */
s32 mp_clan_channel_create(void)
{
    MenuRequestText info;
    s32 handle;
    Session *session = mp_session;
    u8 *flags = session->flags;
    void *ctx = mp_menu_manager;
    s32 finished = 0;
    s32 success;
    s32 missing = -1;
    s32 yes;

    info.kind = 8;
    info.length = 0x50;
    info.detail[0] = 0;
    libc_sprintf(info.text, mp_clan_channel_text_format, *session->selection);
    yes = 1;
    do {
        const char *title;
        const char *detail;
        success = mp_channel_create(flags, &info, &handle);
        if (success != 0 || handle != missing) {
            success = yes;
            finished = yes;
        } else {
            title = text_get(0x2ED6);
            detail = text_get(0x1303);
            if (mp_menu_show_message_box(ctx, (s32)title, (s32)detail, 0x18, 0, 0, 0.6f, 0) == 0x10)
                finished = yes;
        }
    } while (finished == 0);

    if (success) {
        flags[0x168] = 0;
        mp_chat_log_wrapped = 0;
        mp_chat_log_next = 0;
        do {
            const char *title;
            const char *detail;
            success = mp_channel_join(flags, handle, D_00220A78, 0);
            finished = 1;
            if (success == 0) {
                title = text_get(0x2ED6);
                detail = text_get(0x1305);
                if (mp_menu_show_message_box(ctx, (s32)title, (s32)detail, 0x18, 0, 0, 0.6f, 0) == 8)
                    finished = 0;
            }
        } while (finished == 0);
    }
    return success;
}

