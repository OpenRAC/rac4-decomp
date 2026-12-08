/* cflags: @ee296 -O2 -G0 */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: SIZE ours 1024 / disc 1004.
 *
 * Best candidate: `p2.c`, `SIZE ours 1024 / disc 1004`, two logged attempts. The second keeps the first result and records the five incoming arguments used by dispatch handler 01EB8EF8. The routine allocates and publishes a 0x21C-byte peer state, allocates 0x50-byte peer records and their masks, registers callbacks 01EB8EF8 and 01EB9000, and optionally allocates 0x18-byte group records. It preserves the retail retry bound of ten registration collisions and the same early output publication. It deliberately tests +0x184 after the allocations to +0x194 and +0x190, as retail does. Those two latter results therefore may remain zero. No new rollback or later dereference of those results is invented.
 *
 * The registration request is the exact-adoption blocker. The retail constructor fills the key at 01EB6DE4 and the three words at +4, +8, and +12 at 01EB6DE8 through 01EB6DF4. There is no write to +2. The tracked 01EC23C8 request declares that halfword as a `u16 pad` member and copies the whole aggregate. Retail copies both complete 8-byte pieces at 01EC2474 through 01EC2490. The draft initializes the named member. A later exact candidate needs an independently verified shared request with implicit padding, including confirmation that consumers never observe the halfword, or another defined representation that preserves retail.
 *
 * Two inherited declaration issues also need reconciliation. The shared allocator body 01EA9550 declares and calls 01EA94D0 with one argument, while the actual 01EA94D0 consumes the size in a1 and 01EA9550 passes it through. The native constructor is published at slot 0 by 01EB6978, whose tracked source declares it as `void(void)` and then erases its type. Verify that table's typed callers and preserve their status/output contracts before integrating a new definition. The 01EC23C8 call uses the writable first word of the allocated object as the out-slot. No tracked files were edited and no relocation audit was claimed for the size miss.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01EB6B80 nonmatching/pal/net/func_01EB6B80.c --diff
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
    u16 pad;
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

/* Allocates peer state and registers its dispatch callbacks. */
s32 func_01EB6B80(Type1 *config, s32 *out)
{
    Req request;
    s32 storage = 0;
    u32 i;
    s32 status;

    status = func_01EA9550(&storage, sizeof(Type4));
    if (status != 0) {
        return status;
    }
    ((Type4 *)storage)->f1E4 = config->f0;
    ((Type4 *)storage)->f19C = config->f4;
    *out = storage;
    ((Type4 *)storage)->f1A0 = 0;
    ((Type4 *)storage)->f1BC = config->f10;
    ((Type4 *)storage)->f1C0 = config->f18;
    ((Type4 *)storage)->f1C8 = config->f1C;
    ((Type4 *)storage)->f1C4 = 1;
    ((Type4 *)storage)->f1D0 = config->f8;
    ((Type4 *)storage)->f1D4 = config->fC;
    ((Type4 *)storage)->f1F4 = config->f2C;
    ((Type4 *)storage)->f1F8 = config->f30;
    ((Type4 *)storage)->f1FC = config->f34;
    ((Type4 *)storage)->f200 = config->f38;
    ((Type4 *)storage)->f204 = config->f3C;
    ((Type4 *)storage)->f208 = config->f40;
    ((Type4 *)storage)->f20C = config->f44;
    ((Type4 *)storage)->f210 = config->f48;
    ((Type4 *)storage)->f214 = config->f4C;
    ((Type4 *)storage)->f218 = config->f50;
    ((Type4 *)storage)->f1A2 = 0xFFFE;
    ((Type4 *)storage)->f1A4 = 0xFFFE;
    ((Type4 *)storage)->f1E0 = 1;

    func_01EA9550(&((Type4 *)storage)->f184, ((Type4 *)storage)->f19C * (s32)sizeof(Type2));
    if (((Type4 *)storage)->f184 == 0) {
        return 0x64;
    }
    func_01EA9550(&((Type4 *)storage)->f194, ((Type4 *)storage)->f19C * 4);
    if (((Type4 *)storage)->f184 == 0) {
        return 0x64;
    }
    func_01EA9550(&((Type4 *)storage)->f190, ((Type4 *)storage)->f19C * 4);
    if (((Type4 *)storage)->f184 == 0) {
        return 0x64;
    }
    for (i = 0; i < ((Type4 *)storage)->f19C; i++) {
        func_01EA9550(&((Type2 *)((Type4 *)storage)->f184)[i].f4C,
                      (((Type4 *)storage)->f19C + 31) / 32 * 4 + 4);
        if (((Type2 *)((Type4 *)storage)->f184)[i].f4C == 0) {
            return 0x64;
        }
        ((Type2 *)((Type4 *)storage)->f184)[i].f4 = 0;
        ((Type2 *)((Type4 *)storage)->f184)[i].f8 = 0;
    }
    i = 0;
    do {
        while (((Type4 *)storage)->f1CC == 0) {
            ((Type4 *)storage)->f1CC = func_01EA9BC8();
        }
        request.key = ((Type4 *)storage)->f1CC;
        request.pad = 0;
        request.f4 = (s32)func_01EB8EF8;
        request.f8 = (s32)func_01EB9000;
        request.fC = storage;
        status = func_01EC23C8(&request, &((Type4 *)storage)->f0);
        if (status != 0xD301) {
            break;
        }
        ++i;
        ((Type4 *)storage)->f1CC = 0;
    } while (i < 10);

    if (config->f14 != 0) {
        if (config->f20 > 64) {
            config->f20 = 64;
        }
        ((Type4 *)storage)->f18C = 0xFF;
        ((Type4 *)storage)->f1D8 = config->f20;
        ((Type4 *)storage)->f1DC = config->f24;
        ((Type4 *)storage)->f1EC = config->f28;
        func_01EA9550(&((Type4 *)storage)->f188, (u32)(((Type4 *)storage)->f1D8 * sizeof(Type3)));
        if (((Type4 *)storage)->f188 == 0) {
            return 0x64;
        }
        for (i = 0; i < ((Type4 *)storage)->f1D8; i++) {
            ((Type3 *)((Type4 *)storage)->f188)[i].f14 = ((Type4 *)storage)->f1DC;
            func_01EA9550(&((Type3 *)((Type4 *)storage)->f188)[i].f0,
                          ((Type4 *)storage)->f19C * 4);
            if (((Type3 *)((Type4 *)storage)->f188)[i].f0 == 0) {
                return 0x64;
            }
        }
        func_01EA9550(&((Type4 *)storage)->f198, ((Type4 *)storage)->f19C * 3);
        if (((Type4 *)storage)->f198 == 0) {
            return 0x64;
        }
    }
    if (((Type4 *)storage)->f1C0 != 0) {
        func_01EABEE0();
    }
    return status;
}
