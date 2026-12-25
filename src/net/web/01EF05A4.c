/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"

typedef struct E_01EF05A4 {
    u8 pad[0x34];
} E_01EF05A4;

typedef struct Type1 {
    s32 f0;
    E_01EF05A4 f4[0x280];
    u8 pad8204[0x8200];
    s32 f10404;
} Type1;

extern s32 func_01EF0618(void *, s32, s32, void *);
extern s32 D_0019C578[];

/* Initializes all 640 records of an allocation-record table with the default name and resets its
   counter. */
void func_01EF05A4(Type1 *table) {
    E_01EF05A4 *record;
    s32 i;

    record = table->f4;
    table->f10404 = 0;
    for (i = 0x27F; i >= 0; i--) {
        func_01EF0618(record, 0, 0, D_0019C578);
        record++;
    }
}
