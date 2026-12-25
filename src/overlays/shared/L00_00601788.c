#include "common.h"
#include "names/level_00.h"

extern void *nav_graph;

// Zero out two struct fields
void func_L00_00601788(void) {
    *(s32 *)((u32)nav_graph + 0x3058) = 0;
    *(s32 *)((u32)nav_graph + 0x3054) = 0;
}
