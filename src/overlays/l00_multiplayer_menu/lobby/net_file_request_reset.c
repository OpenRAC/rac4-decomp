#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct S_arg0 S_arg0;
struct S_arg0 {
    s32 f0;
    s32 tag;
    s32 f8;
    u32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    char _p20[0xAC];
    s32 fCC;
    s32 fD0;
    s32 fD4;
};

extern s32 libc_memset(void *, s32, s32);

/* Clears a file request and stores its index in the low 12 bits of its tag word. */
void net_file_request_reset(S_arg0 *request, s32 index) {
    request->f0 = 0;
    request->f8 = 0;
    request->f10 = 0;
    request->f14 = 0;
    request->f18 = 0;
    request->f1C = 0;
    request->fC = 0xFFFFFFFF;
    request->tag = (s32) ((request->tag & ~0xFFF) | (index & 0xFFF));
    libc_memset((char *)request + 0x20, 0, 0xAC);
    request->fCC = 0;
    request->fD0 = 0;
    request->fD4 = 0;
}
