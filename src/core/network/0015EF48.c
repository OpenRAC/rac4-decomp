#include "common.h"
#include "names/core.h"

extern void libc_strcpy(void *, void *);
extern s32 D_01F31380[];

/* Reply callback: copies the string at +0x1C of the reply into the record, one of ten of 0xAD0
   bytes, selected by the byte at +1. */
void func_0015EF48(void *reply) {
    u8 record_index;
    void *record;

    record_index = *(u8 *)((u8 *)reply + 1);
    record = (void *)((u32)(&D_01F31380[0]) + (record_index * 0xAD0));
    if (record != NULL) {
        libc_strcpy((u8 *)record + 0x18, (u8 *)reply + 0x1C);
    }
}
