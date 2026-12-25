#include "common.h"
#include "names/core.h"

typedef struct SFile {
    char pad0[0xE];
    s16 h;
    char pad10[0x44];
    s32 fd;
} SFile;

extern s32 func_0011BF88(s32 a, s32 b);
extern s32 D_004C1D30(void *);
extern void libc_strcmp(void *r, s32 (*fn)(void *));

/* Compares the key with the reserved name D_004C1D30 and ignores the result; the value is not
   used. */
void func_L00_0077CBA8(void *key) {
    libc_strcmp(key, D_004C1D30);
}
