/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C2118 (L39); names from relocations vs retail. */
#include "common.h"


/* declared by functions of L39_004BB4C0.c, which this file was cut from */
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

typedef struct B_004C1F40 {
    u8 pad0[0x10];
    u32 len;
    u8 data[1];
} B_004C1F40;

typedef struct A_004C1F40 {
    u8 pad0[0x6C];
    u32 len6C;
    u8 data70[0x90 - 0x70];
    u32 len90;
    u8 data94[0xA4 - 0x94];
    u32 total;
    u8 dataA8[1];
} A_004C1F40;

typedef struct S_004C1F40 {
    u8 pad0[0x50];
    A_004C1F40 *a;
    u8 pad54[0xB0 - 0x54];
    B_004C1F40 *b;
} S_004C1F40;

typedef struct L_004C1F40 {
    u8 c;
    u32 out[3];
} L_004C1F40;

/* Near miss, ported from rac4-decomp's func_L00_004FDE68 (cross-game near pair). NEAR: SQ_RA: frame 0x20/ra@0x10 vs 0x10; v0/v1 swap in inner-pointer loads goes with it; rest of body identical */
extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

extern char *func_L00_004FACD8(void);

extern int func_L00_004FDF18(void *, int);

typedef struct Inner { int pad[12]; int ready; void *value; } Inner;

typedef struct Outer { char pad[80]; Inner *inner; char pad2[188]; unsigned int size; int other; } Outer;

extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
extern void *func_L00_004FAD00(void *, s32, s32);
typedef struct S1_004C2118 { char pad[48]; char *buf; } S1_004C2118;
typedef struct S_004C2118 { char pad[72]; char *cur; char pad2[4]; S1_004C2118 *inner; char pad3[192]; s32 cap; } S_004C2118;

int func_L00_004FDF18(void *arg0, int n)
{
    S_004C2118 *p = arg0;
    s32 off;
    char *buf;

    if (n <= 0) {
        n = 0x8001;
    }
    if (p->cap < n || p->inner->buf == 0) {
        buf = p->inner->buf;
        off = p->cur - buf;
        if (buf != 0) {
            buf = func_L00_004FAD00(buf, n, p->cap);
        } else {
            buf = ((char *(*)(s32))func_L00_004FACD8)(n);
        }
        if (buf == 0) goto err;
        p->inner->buf = buf;
        p->cur = buf + off;
        p->cap = n;
    }
    return 1;
err:
    func_L00_004F84C8(20, 218, 33, 0, 0);
    return 0;
}
