#include "common.h"
#include "pal/request_761c88.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad[0x298];
    u8 includeSlot;
} RequestMenu;

typedef s32 (*DialogPredicate)(void);

extern s32 D_00223410;
extern s32 D_00220A50;
extern s32 D_00220A94;
extern s32 D_00220A98;
extern void *mp_menu_manager;
extern u8 D_172160[];
extern char D_004BFA40[];
extern char D_00221660[];

extern s32 libc_sprintf(char *, const char *, ...);
extern s32 func_L00_00709AC8(PalRequest761C88 *);
extern const char *text_get(s32);
extern s32 func_L00_00719EE8(void);
extern s32 mp_menu_show_message_box(void *, const char *, const char *, s32, DialogPredicate, s32, f32, s32);

/* Uses the same request record as L00_0070F878 and its surrounding menu code. */
/* Build the request, retrying after a dialog until it succeeds or is cancelled. */
s32 func_L00_0075CCE8(RequestMenu *menu, s32 requestId)
{
    PalRequest761C88 request;
    s32 slot;
    s32 possible;
    u8 variant;
    u8 include;
    s32 accepted;
    s32 complete;
    void *context;

    request.word_08 = requestId;
    request.word_00 = D_00223410;
    request.word_04 = 1;

    possible = D_00220A50;
    include = menu->includeSlot;
    variant = D_172160[0x1DC];
    slot = include ? possible : -1;
    context = mp_menu_manager;
    if (variant != 0) {
        libc_sprintf(request.text_1b, D_004BFA40, D_00220A94, D_00220A98,
                      slot, D_172160 + 0x1DC);
    } else {
        libc_sprintf(request.text_1b, D_00221660, D_00220A94, D_00220A98,
                      slot);
    }

    accepted = 1;
    do {
        complete = func_L00_00709AC8(&request);
        if (complete)
            break;
        {
            const char *title = text_get(0x2ED6);
            const char *message = text_get(0x343B);
            if (mp_menu_show_message_box(context, title, message, 0x18, func_L00_00719EE8,
                                  0, 0.6f, 0) == 0x10) {
                accepted = 0;
                complete = 1;
            }
        }
    } while (!complete);
    return accepted;
}


