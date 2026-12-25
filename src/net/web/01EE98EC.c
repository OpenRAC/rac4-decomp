#include "common.h"

/* Stores an element in slot `index` of the pending element list. */
void func_01EE98EC(void *page, s32 index, s32 element) {
    *(s32 *)(*(u8 **)((u8 *)page + 0x635C) + (index << 2) + 8) = element;
}
