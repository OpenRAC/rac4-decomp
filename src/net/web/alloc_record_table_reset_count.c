/* cflags: -O2 -G8 -mno-split-addresses -Wuninitialized */
#include "common.h"
#include "names/net.h"

/* Clears the word at offset 0x10410 of the object. */
void alloc_record_table_reset_count(void *object) {
    *(s32 *)((u8 *)object + 0x10410) = 0;
}
