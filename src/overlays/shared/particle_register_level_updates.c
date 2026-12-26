#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_L00_00617C30(void);
extern void func_L00_0061BFB0(void);
extern u8 particle_update_functions_short[];

// Installs two function pointers into the level's callback slots.
void particle_register_level_updates(void) {
    u8 *base = particle_update_functions_short;

    *(void **)(base + 0x184) = func_L00_00617C30;
    *(void **)(base + 0x1FC) = func_L00_0061BFB0;
}
