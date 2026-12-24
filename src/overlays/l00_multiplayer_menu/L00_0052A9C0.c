/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
#include "common.h"

extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);
extern s32 func_L00_005263A8(void *);
extern s32 func_L00_00526738(s32, u8 *, u8 *, void *, s32);
extern void *func_L00_004FACD8(s32);
extern void func_L00_004FAD28(void *);
extern void func_0011A518(void *, s32, s32);
typedef struct {
    u8 *f0;
    u8 *f4;
    s32 f8;
    s32 fC;
} Type1;
typedef struct {
    s32 f0;
    void *f4;
} Type2;
typedef struct {
    Type1 *f0;
    Type2 *f4;
} Type3;
typedef struct {
    s32 f0;
    s32 f4;
    u8 *f8;
    long fC;
} Type4;
typedef struct {
    Type3 *f0;
    Type4 *f4;
} Type5;
extern void *func_L00_0051C858(s32);
extern s32 func_L00_0052FBC8(Type5 *, u8 **);

s32 func_L00_0052A9C0(s32 type, u8 *m, u32 m_len, u8 *sigret, u32 *siglen, void *rsa) {
    Type5 info;
    Type2 parameter;
    s32 length, width, ok = 1;
    u8 *cursor, *encoded;
    Type3 algorithm;
    Type4 digest;

    info.f0 = &algorithm;
    info.f0->f0 = func_L00_0051C858(type);
    if (info.f0->f0 == 0) {
        func_L00_004F84C8(4, 0x7E, 0x78, 0, 0);
        return 0;
    }
    if (info.f0->f0->fC == 0) {
        func_L00_004F84C8(4, 0x7E, 0x77, 0, 0);
        return 0;
    }
    parameter.f0 = 5;
    parameter.f4 = 0;
    info.f0->f4 = &parameter;

    info.f4 = &digest;
    info.f4->f8 = m;
    info.f4->f0 = m_len;

    length = func_L00_0052FBC8(&info, 0);
    width = func_L00_005263A8(rsa);
    if (length - 1 > width) {
        func_L00_004F84C8(4, 0x7E, 0x6F, 0, 0);
        return 0;
    }
    encoded = func_L00_004FACD8(width + 1);
    if (encoded == 0) {
        func_L00_004F84C8(4, 0x7E, 0x21, 0, 0);
        return 0;
    }
    cursor = encoded;
    func_L00_0052FBC8(&info, &cursor);
    length = func_L00_00526738(length, encoded, sigret, rsa, 1);
    if (length <= 0) {
        ok = 0;
    } else {
        *siglen = length;
    }

    func_0011A518(encoded, 0, width + 1);
    func_L00_004FAD28(encoded);
    return ok;
}
