#include "common.h"
#include "names/game_data.h"
typedef struct {
    char pad[0xA8];
    char *fA8;
    char padAC[0x34];
} State;
extern State level_load_state[];
extern char *D_0023AB10[];
extern int D_00221E28;
extern void func_00463E08(void);
/* Loads the level header from entry `index` of the alternative source table, then restores the
   usual source pointer. */
void func_00464038(int index)
{
    level_load_state[0].fA8 = ((char **)((char *)level_load_state + 0xE0))[index];
    func_00463E08();
    level_load_state[0].fA8 = D_0023AB10[0] + D_00221E28;
}
