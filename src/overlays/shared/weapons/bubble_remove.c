#include "common.h"
#include "names/levels.h"

void func_L00_005DD4A0(void *);

// Clear the +0xB8 word and run func_L00_005DD4A0 on the object.
void bubble_remove(void *object) {
    *(s32 *)(object + 0xB8) = 0;
    func_L00_005DD4A0(object);
}
