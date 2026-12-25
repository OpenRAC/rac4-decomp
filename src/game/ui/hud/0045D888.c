/* cflags: */
/* C from the PAL source src/pal/game/ui/hud/0045E0A0.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    int f0, f4, f8, fC, f10, f14, f18;
    unsigned int f1C;
    short f20, f22, f24;
    unsigned char f26, f27;
} State;
typedef struct { s16 f0; s16 f2; s16 f4; s16 f6; s16 f8; char _pA[0xE]; } Entry;
extern State message_state[];
extern Entry message_queue[];
extern s32 D_00222010[2];
extern s32 int_wrap_range(void *, s32, s32, s32);

/* Tells whether id is the current one or is held by one of the queued slots of the 16-entry ring after its head. */
s32 func_0045D888(s16 id)
{
    s32 i;
    s32 next;
    Entry *e;

    if (message_state[0].f8 == id) {
        return 1;
    }
    for (i = 0; i < message_queue[0].f4; i = next) {
        next = i + 1;
        e = &message_queue[int_wrap_range(D_00222010, message_queue[0].f0 + next, 0, 0xF)];
        if (e->f8 == id) {
            return 1;
        }
    }
    return 0;
}
