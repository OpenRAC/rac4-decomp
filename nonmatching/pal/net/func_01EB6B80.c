/* cflags: @ee296 -O2 -G0 */
/* PAL SCES_532.85 near miss. BYTES 129/1004 (56 words differ).
 * First differing words at +0x3C, +0x4C, +0x50, +0x54.
 * Review instruction order.
 * Reproduce with python3 tools/check_func.py --version pal func_01EB6B80 nonmatching/pal/net/func_01EB6B80.c --diff
 */
#include "common.h"

typedef struct {
    u32 f0;
    u16 f4;
    u32 f8;
    u32 fC;
    u32 f10;
    u32 f14;
    u32 f18;
    u32 f1C;
    u32 f20;
    u32 f24;
    u32 f28;
    u32 f2C;
    u32 f30;
    u32 f34;
    u32 f38;
    u32 f3C;
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4C;
    u32 f50;
} Type1;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x40];
    s32 f4C;
} Type2;

typedef struct {
    s32 f0;
    u8 pad4[0x10];
    u32 f14;
} Type3;

typedef struct {
    s32 f0;
    u8 pad4[0x180];
    s32 f184;
    s32 f188;
    u8 f18C;
    u8 pad18D[3];
    s32 f190;
    s32 f194;
    s32 f198;
    u16 f19C;
    u16 pad19E;
    u16 f1A0;
    u16 f1A2;
    u16 f1A4;
    u8 pad1A6[0x16];
    u32 f1BC;
    u32 f1C0;
    u32 f1C4;
    u32 f1C8;
    u16 f1CC;
    u16 pad1CE;
    u32 f1D0;
    u32 f1D4;
    u32 f1D8;
    u32 f1DC;
    u16 f1E0;
    u16 pad1E2;
    u32 f1E4;
    u32 f1E8;
    u32 f1EC;
    u32 f1F0;
    u32 f1F4;
    u32 f1F8;
    u32 f1FC;
    u32 f200;
    u32 f204;
    u32 f208;
    u32 f20C;
    u32 f210;
    u32 f214;
    u32 f218;
} Type4;

typedef struct {
    u16 key;
    s32 f4;
    s32 f8;
    s32 fC;
} Req;

extern s32 func_01EA9550(s32 *, s64);
extern u32 func_01EA9BC8(void);
extern s32 func_01EC23C8(Req *, s32 *);
extern void func_01EB8EF8(s32, s32, u32, s32, s32 *);
extern void func_01EB9000(s32, s32, u8 *, s32, s32, s32, s32 *);
extern void func_01EABEE0(void);

s32 func_01EB6B80(Type1 *config, Type4 **out) {
    Req request;
    Type4 *storage = NULL;
    u32 i;
    s32 status;

    s32 initial = func_01EA9550((s32 *)&storage, sizeof(Type4));
    if (initial != 0) {
        return initial;
    }
    {
        u32 v2C = config->f2C;
        u32 v30 = config->f30;
        u32 v34 = config->f34;
        storage->f1E4 = config->f0;
        storage->f19C = config->f4;
        *out = storage;
        storage->f1A0 = 0;
        storage->f1BC = config->f10;
        storage->f1C0 = config->f18;
        storage->f1C8 = config->f1C;
        storage->f1C4 = 1;
        storage->f1D0 = config->f8;
        storage->f1D4 = config->fC;
        storage->f1F4 = v2C;
        storage->f1F8 = v30;
        storage->f1FC = v34;
        storage->f200 = config->f38;
        storage->f204 = config->f3C;
        storage->f208 = config->f40;
        storage->f20C = config->f44;
        storage->f210 = config->f48;
        storage->f214 = config->f4C;
        storage->f218 = config->f50;
    }
    storage->f1A2 = 0xFFFE;
    storage->f1A4 = 0xFFFE;
    storage->f1E0 = 1;

    func_01EA9550(&storage->f184, storage->f19C * (s32)sizeof(Type2));
    if (storage->f184 == 0) {
        return 0x64;
    }
    func_01EA9550(&storage->f194, storage->f19C * 4);
    if (storage->f184 == 0) {
        return 0x64;
    }
    func_01EA9550(&storage->f190, storage->f19C * 4);
    if (storage->f184 == 0) {
        return 0x64;
    }
    for (i = 0; i < storage->f19C; i++) {
        func_01EA9550(&((Type2 *)storage->f184)[i].f4C, (storage->f19C + 31U) / 32 * 4 + 4);
        if (((Type2 *)storage->f184)[i].f4C == 0) {
            return 0x64;
        }
        ((Type2 *)storage->f184)[i].f4 = 0;
        ((Type2 *)storage->f184)[i].f8 = 0;
    }
    i = 0;
    do {
        while (storage->f1CC == 0) {
            storage->f1CC = func_01EA9BC8();
        }
        request.key = storage->f1CC;
        request.f4 = (s32)func_01EB8EF8;
        request.f8 = (s32)func_01EB9000;
        request.fC = (s32)storage;
        status = func_01EC23C8(&request, &storage->f0);
        if (status != 0xD301) {
            break;
        }
        ++i;
        storage->f1CC = 0;
    } while (i < 10);

    if (config->f14 != 0) {
        config->f20 = config->f20 > 64 ? 64 : config->f20;
        storage->f18C = 0xFF;
        storage->f1D8 = config->f20;
        storage->f1DC = config->f24;
        storage->f1EC = config->f28;
        func_01EA9550(&storage->f188, (u32)(storage->f1D8 * sizeof(Type3)));
        if (storage->f188 == 0) {
            return 0x64;
        }
        for (i = 0; i < storage->f1D8; i++) {
            ((Type3 *)storage->f188)[i].f14 = storage->f1DC;
            func_01EA9550(&((Type3 *)storage->f188)[i].f0, storage->f19C * 4);
            if (((Type3 *)storage->f188)[i].f0 == 0) {
                return 0x64;
            }
        }
        func_01EA9550(&storage->f198, storage->f19C * 3);
        if (storage->f198 == 0) {
            return 0x64;
        }
    }
    if (storage->f1C0 != 0) {
        func_01EABEE0();
    }
    return status;
}
