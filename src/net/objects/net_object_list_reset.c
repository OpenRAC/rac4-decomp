#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_object_context_view[];
#define D_00167F38 (D_00167F38_[0])

// Clears the word at +0x12C of the object that `net_object_context` points to, and returns 0.
s32 net_object_list_reset(void) {
    *(s32 *)((u8 *)net_object_context + 0x12C) = 0;
    return 0;
}
