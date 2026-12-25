#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern int memcard_request_flags;
typedef struct Type1 {
    char p[0x10];
    int f10;
    char q[0x1B0];
    int f1C4;
    int f1C8;
    int f1CC;
    int f1D0;
    char r[0x10];
    int f1E4;
} Type1;
extern Type1 memcard_state[];
extern void memcard_screen_set_state(int);
/* Start the pending transition when its state and index permit it. */
void func_00465340(void)
{
    if (memcard_state[0].f1C4 == 2 && memcard_state[0].f1CC < 0) {
        memcard_request_flags &= ~2;
        memcard_state[0].f1CC = 9;
        memcard_request_flags &= ~16;
        memcard_state[0].f1D0 = 0;
        memcard_screen_set_state(17);
    }
}
