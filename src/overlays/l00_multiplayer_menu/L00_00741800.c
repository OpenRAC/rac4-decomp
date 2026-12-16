/* cflags:  */
#include "common.h"

typedef struct {
    u8 pad0[0x265];
    u8 mode;
    u8 pad266[0x284 - 0x266];
    u8 text[0xC8];
    s32 length;
    s32 capacity;
} TextEntry;

extern void func_L00_00741760(TextEntry *, s32, u8);

s32 func_L00_00741800(TextEntry *entry, u8 c)
{
    u8 *text = entry->text;
    u64 high = 0;

    if (entry->length >= entry->capacity) {
        return 0;
    }
    if (entry->length >= entry->capacity - 1 && (c & 0x80)) {
        return 0;
    }
    if (entry->length > 0) {
        u64 last = text[entry->length - 1];
        high = last >> 7;
    }
    if (c == ' ' && (entry->length == 0 || text[entry->length - 1] == c) && !high) {
        return 0;
    }
    text[entry->length] = c;
    text[entry->length + 1] = 0;
    entry->length++;
    func_L00_00741760(entry, 0, entry->mode);
    return 1;
}
