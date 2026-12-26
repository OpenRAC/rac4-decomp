#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 moby_class_pointers[];
extern u8 class_slot_by_id[];

// Copy the state of slot `from` into slot `to` (list and header fields; the
// +0x10 word only when copy_extra is set).
void moby_class_copy_sequences(s32 to, s32 from, s32 copy_extra) {
    u8 *src;
    u8 *dst;
    s32 i;

    if (to == from) {
        return;
    }
    src = (u8 *)moby_class_pointers[class_slot_by_id[from]];
    dst = (u8 *)moby_class_pointers[class_slot_by_id[to]];
    dst[0xC] = src[0xC];
    dst[0xD] = src[0xD];
    *(s32 *)(dst + 0x18) = *(s32 *)(src + 0x18);
    *(s32 *)(dst + 0x1C) = *(s32 *)(src + 0x1C);
    *(s32 *)(dst + 0x28) = *(s32 *)(src + 0x28);
    if (copy_extra != 0) {
        *(s32 *)(dst + 0x10) = *(s32 *)(src + 0x10);
    }
    for (i = 0; i < src[0xC]; i++) {
        *(s32 *)(dst + 0x48 + i * 4) = *(s32 *)(src + 0x48 + i * 4);
    }
}
