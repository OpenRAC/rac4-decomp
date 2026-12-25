/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xB4];
    s32 fB4;
    char _pB8[0x38];
    s32 fF0;
};

/* Sets the column order to 0, 1, 2 and so on. */
void func_01F030DC(Type1 *table) {
    s32 *order;
    s32 i;

    i = 0;
    if (table->fB4 > 0) {
        order = table->fF0;
        do {
            *order = i;
            i += 1;
            order += 1;
        } while (i < table->fB4);
    }
}
