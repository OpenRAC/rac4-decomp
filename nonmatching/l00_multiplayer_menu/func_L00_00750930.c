/* Not matching yet: SIZE ours 340 / retail 352 (tools/try_func.py func_L00_00750930 --diff). Not part of the build. */
#include "common.h"

typedef struct Type2 Type2;
typedef struct Type3 Type3;

struct Type2 {
    char _p0[0x264];
    s32 f264;
    s32 f268;
    u8 f26C;
};

struct Type3 {
    char _p0[0x3C];
    s32 *f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    char _p4C[0x14];
    s32 *f60;
};

extern Type3 *D_002233A4;
extern s32 func_0070C410(s32);
extern int *func_L00_0070C368(int *arg0);
extern void func_L00_0070C3E0(int *arg0, int arg1);
extern s32 func_L00_0070C538(s32 *a0, s32 a1);
extern void func_L00_0070C8C0(s32 object, s32 source);
extern s32 func_L00_0076F548(s32, s32);
extern void *func_L00_007789F0(u8 *arg0, s32 arg1);
extern s32 func_L00_00778FF0(s32 unused, u8 *text, u32 *out1, u32 *out2);

s32 func_L00_00750930(Type2 *arg0) {
    char buf[0x470];
    s32 out1;
    s32 out2;
    Type3 *s2;
    s32 a1;
    s32 s0;
    s32 s1;
    s32 s3;
    s32 v0;
    s32 v1;
    s32 *a0;

    s3 = 0;
    a1 = arg0->f268;
    s2 = D_002233A4;
    if (a1 < 0) {
        return s3;
    }
    if (a1 == *s2->f60) {
        return s3;
    }
    if (arg0->f26C == 0) {
        return s3;
    }
    s1 = a1;
    if (arg0->f264 == 3) {
        s0 = func_L00_0076F548(s2->f48, a1);
        if (s0 != 0) {
            func_L00_0070C368((int *)buf);
            func_L00_0070C8C0((s32)buf, s0);
            s1 = func_L00_0070C538((s32 *)buf, func_0070C410(7));
            func_L00_0070C3E0((int *)buf, 2);
        }
    }
    v0 = (s32)func_L00_007789F0((u8 *)s2->f60, s1);
    if (v0 == 0) {
        return s3;
    }
    a0 = s2->f3C;
    v1 = func_L00_00778FF0((s32)s2->f60, (u8 *)(v0 + 0x1C), (u32 *)&out1,
                           (u32 *)&out2);
    if (v1 == 2) {
        v0 = *a0;
        if (v0 == out1) {
            s3 = 1;
        } else {
            s3 = 0;
            if (v0 == out2) {
                s3 = 1;
            }
        }
    } else if (v1 < 3) {
        if (v1 == 1) {
            s3 = 1;
        }
    } else if (v1 == 4) {
        s3 = (*a0 == out1);
    }
    return s3;
}
