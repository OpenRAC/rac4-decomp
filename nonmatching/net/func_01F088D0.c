/* SIZE ours 688 / disc 708: stack layout and path scanning differ.
 * The basename buffer is initialized for paths without a separator.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_01F088D0 nonmatching/net/func_01F088D0.c --diff
 */
#include "common.h"

typedef struct {
    const void *f0;
    void *f4;
    void *f8;
    char *fC;
    s32 f10;
} Type1;

typedef struct {
    const char *f0;
    void *f4;
    s32 f8;
    char *fC;
    s32 f10;
    s32 f14;
    const char *f18;
    s32 f1C;
} Type2;

typedef struct {
    s32 f0;
    s32 f4;
    void *f8;
    u8 fC[0xC];
} Type3;

extern const char D_0019E470[];
extern const char D_0019E4A8[];
extern const char D_0019E4B0[];
extern void func_01F0C090(const char *, s32);
extern void func_01EEDCD0(char *, const char *, s32);
extern void func_01EF0C54(void *);
extern void func_01EF0BA8(void *);
extern s32 func_0011AB04(const char *);
extern s32 func_01F06F10(const char *);
extern void func_01F06D14(const char *, Type1 *);
extern s32 func_01EEE13C(void);
extern void *func_01EF04A4(s32, s32, s32, s32, const char *);
extern s32 func_01EEA104(void *, Type2 *, void *, void *);
extern void func_01F088BC(void *, s32);

s32 func_01F088D0(u8 *state, const char *path, s32 arg2, s32 arg3, const char *name) {
    char buffer[0x110];
    char pathCopy[0x110];
    Type1 info;
    Type2 options;
    char basename[0x20] = {0};
    Type3 *slots = (Type3 *)(state + 0x8B90);
    s32 index;
    s32 length;

    if (path == NULL) {
        func_01F0C090(D_0019E470, 0x146);
    }
    if (*(s32 *)(state + 0x8B80) != 0) {
        func_01F0C090(D_0019E470, 0x147);
    }
    func_01EEDCD0((char *)state + 0x8BD4, name, 0x101);
    func_01EF0C54(state + 0x8BC4);
    func_01EF0BA8(state + 0x8BC4);
    func_01EEDCD0(pathCopy, path, func_0011AB04(path) + 1);
    if (!func_01F06F10(path)) {
        func_01F0C090(D_0019E470, 0x161);
        return 0;
    }
    info.f0 = state + 0x24;
    info.f4 = state + 0x34;
    info.f8 = state + 0xB4;
    info.fC = buffer;
    info.f10 = 0x101;
    func_01F06D14(path, &info);
    if (*(s32 *)(state + 0x8B7C) != 0) {
        func_01F0C090(D_0019E470, 0x16B);
    }
    for (index = 0; index < 2; index++) {
        Type3 *slot = &slots[index];
        if (slot->f8 != NULL) {
            func_01F0C090(D_0019E470, 0x170);
        }
        slot->f8 = func_01EF04A4(func_01EEE13C(), slot->f0, 4, 0x171, D_0019E470);
        if (slot->f8 == NULL) {
            func_01F0C090(D_0019E470, 0x172);
        }
    }
    options.f0 = D_0019E4A8;
    options.f4 = state + 0x34;
    options.f8 = *(u16 *)(state + 0xB4);
    options.fC = buffer;
    options.f10 = arg2;
    options.f14 = arg3;
    options.f18 = D_0019E4B0;
    options.f1C = 0;
    if (!func_01EEA104(state + 0xB8, &options, state, state)) {
        func_01F0C090(D_0019E470, 0x185);
        return 0;
    }
    length = func_0011AB04(path);
    for (index = 0; index < length; index++) {
        const char *p = path + length - index;
        if (*p == '/') {
            func_01EEDCD0(basename, p + 1, sizeof(basename));
            break;
        }
    }
    func_01EEDCD0((char *)state + 4, basename, sizeof(basename));
    func_01F088BC(state, 1);
    *(s32 *)(state + 0x8B80) = 1;
    return 1;
}
