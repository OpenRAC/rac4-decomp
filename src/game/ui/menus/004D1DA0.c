#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 state, pad, flags;
    char rest[0x150];
} State;
extern State picture_list_screens[];
extern s32 gui_context_current(void);
extern void func_004A1358(void *), func_004A1310(void *);
extern s32 func_004E21D8(s32, s32, void *);
extern s32 func_004E0858(void);
/* Moves the list selection of the current player's picture list screen when it has at least two
   rows (nonzero argument picks func_004A1358, zero func_004A1310), plays the move sound and
   marks dirty bits 2 and 4. */
void func_004D1DA0(s32 forward)
{
    State *p = picture_list_screens + gui_context_current();
    char *context = (char *)p + 0xF0;
    if (*(s32 *)(context + 0x50) >= 2) {
        if (forward)
            func_004A1358(context);
        else
            func_004A1310(context);
        func_004E21D8(0, 0, 0);
        func_004E0858();
        p->flags |= 6;
    }
}
