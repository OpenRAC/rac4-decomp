/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004E0668 (L39); names from relocations vs retail. */
#include "common.h"


typedef struct { u8 b[64]; } __attribute__((packed)) S_004DFB88_blk;



typedef struct S_004E0668 {
    s32 type;
    s32 f4;
    const char *name;
} S_004E0668;
extern s32 D_00476F7C __attribute__((section(".data")));
extern s32 func_L00_0051C3B0(const char *, s32);

void func_L00_0051C468(void *arg) {
    S_004E0668 *a = arg;
    if (D_00476F7C < 0 || D_00476F7C == a->type) {
        func_L00_0051C3B0(a->name, a->type);
    }
}
