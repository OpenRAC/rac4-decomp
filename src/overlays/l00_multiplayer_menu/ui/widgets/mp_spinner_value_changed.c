#include "common.h"
#include "names/levels.h"

/* Returns whether the value differs from the previous one. */
s32 mp_spinner_value_changed(void *spinner) {
    return *(u32*)((u8*)spinner + 0x60) != *(u32*)((u8*)spinner + 0x64);
}
