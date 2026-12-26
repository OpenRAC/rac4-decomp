#include "common.h"
#include "names/levels.h"

extern void func_L00_005F1520(int);
extern void jumping_bot_start_attack(void *);

/* Forgets the current attack, resets the moby and starts a new attack. */
void jumping_bot_next_attack(void *moby) {
    void *vars = *(void **)((char *)moby + 0xAC);

    *(short *)((char *)vars + 0x4FE) = -1;
    func_L00_005F1520((int)moby);
    jumping_bot_start_attack(moby);
}
