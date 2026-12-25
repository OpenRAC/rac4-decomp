#include "common.h"

void func_004612B8();                                  /* extern */
void func_L00_005CC150(s32);                           /* extern */

/* Flushes a point light slot's pending lists and rebuilds the list of instances it lights. */
void func_L01_00574EC0(s32 slot) {
    func_004612B8();
    func_L00_005CC150(slot);
}
