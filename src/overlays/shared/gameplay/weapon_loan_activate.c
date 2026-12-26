#include "common.h"
#include "names/levels.h"

/* Sets the passed object's state to 1 / type -1, then looks up the entry with id 0x26C1 and calls the function pointer stored at offset 4 of it, if there is one. */
extern void func_00591BD8(void *o, u8 state, s32 type);
extern s32 func_00588670(s32 id, s32 a1, s32 a2);

void weapon_loan_activate(void *moby) {
    void *table;
    void (*handler)(void);

    func_00591BD8(moby, 1, -1);
    table = (void *)func_00588670(0x26C1, 0, 8);
    if (table != NULL) {
        handler = *(void (**)(void))((u8 *)table + 4);
        if (handler != NULL) {
            handler();
        }
    }
}
