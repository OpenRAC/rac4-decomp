#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void *func_005869E0(s32 arg0, s32 arg1);
extern void func_005A12A8(void *arg0, s32 arg1);

typedef int u128 __attribute__((mode(TI)));

char *monitor_child_position_pointer = 0;

/* Creates a moby with func_005869E0, stores it at pvars +0x24 and sets it up: position copied
   through the pointer `monitor_child_position_pointer`, draw values 0xFF, mode bits 0x1 and 0x2 cleared. */
void monitor_spawn_child(void *moby, s32 class_id) {
    char *pvars;
    char *child;

    pvars = *(char **)((char *)moby + 0xAC);
    child = (char *)func_005869E0(class_id, 0x80);
    *(char **)((char *)pvars + 0x24) = child;
    if (child != NULL) {
        func_005A12A8(child, 0);
        *(u128 *)((char *)*(char **)((char *)pvars + 0x24) + 0x10) = *(u128 *)monitor_child_position_pointer;
        *(u8 *)((char *)*(char **)((char *)pvars + 0x24) + 0x30) = 0xFF;
        *(u16 *)((char *)*(char **)((char *)pvars + 0x24) + 0x32) = 0xFF;
        *(u16 *)((char *)*(char **)((char *)pvars + 0x24) + 0x34) &= 0xFFFD;
        *(u16 *)((char *)*(char **)((char *)pvars + 0x24) + 0x34) &= 0xFFFE;
        *(char *)((char *)*(char **)((char *)pvars + 0x24) + 0x31) = 1;
    }
}
