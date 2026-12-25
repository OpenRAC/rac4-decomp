#include "common.h"
#include "names/game_data.h"
extern unsigned char D_0021EE18;
int save_dialog_answer_value = 1;
extern int func_004E21D8(int, int, void *);
extern void func_004CA1D0(int, int);
/* Answer to a yes/no question: yes starts the save flow (dialog state 2 when D_0021EE18 is set,
   else 15); no returns to the slot list. */
void func_004CB078(int accepted)
{
    if (accepted) {
        if (D_0021EE18) {
            save_dialog_answer_value = 1;
            func_004E21D8(14, 0, 0);
            func_004CA1D0(2, 0);
        } else
            func_004CA1D0(15, 0);
    } else {
        func_004E21D8(12, 0, 0);
        func_004CA1D0(1, 0);
    }
}
