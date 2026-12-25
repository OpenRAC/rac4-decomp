#include "common.h"
#include "names/game.h"

extern void func_00497980(s32 arg0);
extern void func_004C8418(void);
extern void sound_stop_by_index(s32 arg0, s32 arg1);

// Calls func_004C8418, then func_00497980(6), then `sound_stop_by_index`(0x1E, 0).
void func_004C8390(void) {
    func_004C8418();
    func_00497980(6);
    sound_stop_by_index(0x1E, 0);
}
