#include "common.h"
#include "names/level_00.h"

typedef struct {
    s32 f0;
    s32 f4;
    void (*f8)(void *);
    s32 fc;
    s32 f10;
} CameraModeEntry;

extern CameraModeEntry camera_mode_table[];

/* Calls the handler in `camera_mode_table`'s entry for the halfword at offset 0x8C of arg0, if set. */
void func_L00_0059C110(void *arg0) {
    void (*temp)(void *);

    temp = (void (*)(void *))camera_mode_table[*(s16 *)((u8 *)arg0 + 0x8C)].f10;
    if (temp != NULL) {
        temp(arg0);
    }
}
