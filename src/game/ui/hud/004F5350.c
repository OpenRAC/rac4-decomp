#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"
int pending_tip_id = 0;
typedef struct Type1 {
    char p[7];
    unsigned char f7;
} Type1;
extern Type1 D_00206948[];
extern int game_state;
extern void func_004F53C0(void);
extern void func_004F5418(void);

/* Shows the pending popup, choosing the routine by whether its number is below 25, then clears
   it. */
void func_004F5350(void)
{
    if (pending_tip_id) {
        D_00206948[0].f7 = 0;
        if (pending_tip_id < 25)
            func_004F53C0();
        else
            func_004F5418();
        D_00206948[0].f7 = 1;
        game_state = 6;
        pending_tip_id = 0;
    }
}
