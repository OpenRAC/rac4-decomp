/* cflags: @ee296 -O2 -G0 */
#include "menu_record_memory.h"

extern void *func_L00_00533548(void *, s32, u32);

void func_L00_005332F8(void *buffer, s32 byte, u32 size)
{
    if (size != 0) {
        func_L00_00533548(buffer, byte, size);
    }
}
