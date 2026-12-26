#include "common.h"
#include "names/levels.h"

extern void energy_field_spawn_blocker(void);
extern void func_00568B98(void *o, unsigned char state, int type);

// Checks the object flag at +0x20: if it is clear it kicks the object and returns 1, otherwise 0.
int energy_field_start(void *o) {
    if (*(unsigned char *)(o + 0x20) == 0) {
        energy_field_spawn_blocker();
        func_00568B98(o, 1, -1);
        return 1;
    }
    return 0;
}
