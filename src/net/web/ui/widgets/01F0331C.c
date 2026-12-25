/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 {
    char _p0[0xB4];
    s32 fB4;
    s32 fB8;
    char _pBC[0x30];
    s32 fEC;
    s32 *fF0;
} Type1;

extern void assert_fail(char *arg0, s32 arg1);
extern char D_0019DC20[];

/* Asserts first is in range and the first fEC entries of fF0 are the identity, then fills entries fEC..fB4-1 with i + first - fEC. */
void func_01F0331C(Type1 *table, s32 first) {
    s32 i;
    s32 v;

    if (first < 0) {
        assert_fail(D_0019DC20, 0x6CB);
    }
    if (table->fB8 - table->fB4 + table->fEC < first) {
        assert_fail(D_0019DC20, 0x6CC);
    }
    if (table->fEC > 0) {
        for (i = 0; i < table->fEC; i++) {
            if (table->fF0[i] != i) {
                assert_fail(D_0019DC20, 0x6D2);
            }
        }
    }
    for (i = table->fEC; i < table->fB4; i++) {
        v = i + first;
        if (v - table->fEC >= table->fB8) {
            assert_fail(D_0019DC20, 0x6D8);
        }
        table->fF0[i] = v - table->fEC;
    }
}
