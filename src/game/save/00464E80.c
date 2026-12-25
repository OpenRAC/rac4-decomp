#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"
typedef struct {
    int f0, f4, mode, fC, f10, f14;
} State;
extern State memcard_state[];
extern void func_00465F18(void), memcard_screen_set_state(int);
/* Memory card screen handler: clears the reply and, for a PS2 card, moves to state 7 or 11
   according to the card's status and formatted flags. */
void func_00464E80(void)
{
    func_00465F18();
    if (memcard_state[0].mode == 2) {
        if (memcard_state[0].f10 && !memcard_state[0].f14) {
            memcard_state[0].f10 = 0;
            memcard_screen_set_state(7);
        }
        if (!memcard_state[0].f14)
            memcard_screen_set_state(7);
        else {
            if (memcard_state[0].mode == 2 && memcard_state[0].f10)
                memcard_state[0].f10 = 0;
            memcard_screen_set_state(11);
        }
    }
}
