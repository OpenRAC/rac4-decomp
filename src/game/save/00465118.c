#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct Type1 {
    char p[0x10];
    int f10;
    char q[0x1B0];
    int f1C4, f1C8, f1CC, f1D0;
} Type1;
extern Type1 memcard_state[];
extern int memcard_request_flags;
extern void memcard_screen_set_state(int);
/* Begin the pending transition and clear its flags and counters. */
void func_00465118(void)
{
    if (memcard_state[0].f1C4 == 2 && memcard_state[0].f1CC < 0) {
        memcard_state[0].f1CC = 7;
        memcard_state[0].f10 = 0;
        memcard_request_flags &= ~0x800;
        memcard_state[0].f1D0 = 0;
        memcard_screen_set_state(13);
    }
}
