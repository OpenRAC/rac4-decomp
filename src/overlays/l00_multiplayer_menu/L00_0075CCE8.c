#include "common.h"
#include "pal/request_761c88.h"

typedef struct {
    u8 pad[0x298];
    u8 includeSlot;
} RequestMenu;

typedef s32 (*DialogPredicate)(void);

extern s32 D_00223410;
extern s32 D_00220A50;
extern s32 D_00220A94;
extern s32 D_00220A98;
extern void *D_00220D14;
extern u8 D_172160[];
extern char D_004BFA40[];
extern char D_00221660[];

extern s32 func_0011D920(char *, const char *, ...);
extern s32 func_L00_00709AC8(PalRequest761C88 *);
extern const char *func_0045E038(s32);
extern s32 func_L00_00719EE8(void);
extern s32 func_L00_00719A28(void *, const char *, const char *, s32, DialogPredicate, s32, f32, s32);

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
    context = D_00220D14;
    if (variant != 0) {
        func_0011D920(request.text_1b, D_004BFA40, D_00220A94, D_00220A98,
                      slot, D_172160 + 0x1DC);
    } else {
        func_0011D920(request.text_1b, D_00221660, D_00220A94, D_00220A98,
                      slot);
    }

    accepted = 1;
    do {
        complete = func_L00_00709AC8(&request);
        if (complete)
            break;
        {
            const char *title = func_0045E038(0x2ED6);
            const char *message = func_0045E038(0x343B);
            if (func_L00_00719A28(context, title, message, 0x18, func_L00_00719EE8,
                                  0, 0.6f, 0) == 0x10) {
                accepted = 0;
                complete = 1;
            }
        }
    } while (!complete);
    return accepted;
}


