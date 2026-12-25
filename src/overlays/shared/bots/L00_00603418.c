#include "common.h"
#include "names/level_00.h"

extern void func_L00_00601888(void);
extern u8 *nav_graph;

// When the global object exists, run the setup and set its +0x304C flag.
void func_L00_00603418(void) {
    if (nav_graph != 0) {
        func_L00_00601888();
        *(s32 *)(nav_graph + 0x304C) = 1;
    }
}
