#include "common.h"
#include "cpu.h"

typedef struct {
    s32 f0[0x27];
} Address;

typedef struct {
    s32 f0;
    s32 f4;
    Address address;
    void (*fA4)(void);
    s32 fA8;
    void (*fAC)(void);
    s32 fB0;
    void (*fB4)(void);
    s32 fB8;
    void (*fBC)(void);
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
    s32 fD0;
    u8 fD4[0x74];
    s32 f148;
    u8 pad14C[0x10];
    s32 f15C;
    s32 f160;
} OpenRequest;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
} Reply;

typedef struct {
    u8 f0;
    u8 pad1[0xF];
} Entry;

typedef struct {
    s32 f0;
    u8 pad4[4];
    s32 f8;
    u8 padC[0x24C];
    s32 f258;
    u8 pad25C[4];
    u8 f260;
    u8 pad261[0x3E3];
    s32 f644[10];
    u8 pad66C[0x18D];
    u8 f7F9[10];
    Entry f803[10];
    u8 f8A3[10];
    s32 f8B0[10];
    u8 pad8D8[0xDA9];
    u8 f1681;
} Connection;

extern void *func_0011A518(void *, s32, s32);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A028(void);
extern void func_0015A050(void);
extern void func_0015B298(void);
extern void func_0015B2A0(void);
extern void func_0015B2B8(void);
extern void func_0015B2C0(void);
extern void func_0015E7A8(void);
extern u8 func_00161320(void);
extern void func_00162698(void *);
extern void func_00162840(u32, u32);
extern void func_001633C0(s32);
extern s32 func_001633D0(void);
extern s32 func_01E9E360(OpenRequest *, Reply *);
extern s32 func_01E9E6B0(s32 *, s32);
extern s32 func_01E9E798(void);
extern s32 func_01EA2750(OpenRequest *);

extern Connection D_00172160;
extern s32 D_0021DE10;
extern s32 D_0021DF9C;
extern s32 D_0021DFE8;

/* The processor's cycle counter. */
static __inline__ s32 cycles(void) {
    s32 count = CpuGetCount();
    CpuSyncP();
    return count;
}

/* Clears the list of players and opens a connection to the given address from a port chosen at random, then runs the
 * network until it is up: returns 0 with the state 7, or 1 with the state 8 when it failed or took 15 seconds. */
s32 func_0015A170(const Address *address) {
    OpenRequest open;
    Reply opened;
    s32 state;
    s32 start;
    s32 error;
    s32 i;
    s32 port;

    D_00172160.f1681 = 0;
    if (D_00172160.f0 >= 7) {
        return 0;
    }
    if (D_0021DE10 == 0) {
        s32 player;

        func_0015E7A8();
        D_0021DFE8 = 0;
        for (player = 0; player < 10; player++) {
            func_00162840(player, 1);
        }
    }
    for (i = 0; i < 10; i++) {
        D_00172160.f644[i] = -1;
        D_00172160.f7F9[i] = 0;
        D_00172160.f803[i].f0 = 0;
        D_00172160.f8A3[i] = 0xFF;
        D_00172160.f8B0[i] = -1;
    }
    if (D_00172160.f258 == 1) {
        D_00172160.f8 = 0;
        D_00172160.f0 = 7;
        return 0;
    }
    if (D_00172160.f0 >= 10) {
        return 0;
    }
    D_0021DF9C = 0;
    if (func_00161320() && D_00172160.f260) {
        D_00172160.f0 = 7;
        return 0;
    }
    D_00172160.f0 = 6;
    func_0011A518(&open, 0, sizeof(open));
    func_0011A518(&opened, 0, sizeof(opened));
    if (func_01EA2750(&open) != 0) {
        return 1;
    }
    func_001633C0(cycles());
    port = func_001633D0() % 500 + 0x1964;
    open.address = *address;
    open.fA4 = func_0015B298;
    open.fAC = func_0015B2A0;
    open.fB4 = func_0015B2B8;
    open.fBC = func_0015B2C0;
    open.f4 = 10;
    open.fC4 = 0;
    open.fC8 = 0;
    open.f148 = port;
    open.f15C = 0x4000;
    open.f160 = 0x4000;
    func_00162698(open.fD4);
    state = 2;
    if (func_01E9E360(&open, &opened) != 0) {
        return 1;
    }
    start = func_0012FEB0(func_0012E370(), 0x24000);
    func_0015A028();
    while (state == 2) {
        func_0015A050();
        error = func_01E9E798();
        if ((error != 12 && (error != 0 || (s32)func_0012FEB0(func_0012E370(), 0x24000) - start > 15000))
            || func_01E9E6B0(&state, opened.f8) != 0) {
            goto failed;
        }
    }
    if (state == 1) {
        D_00172160.f0 = 7;
        D_00172160.f8 = opened.f8;
        return 0;
    }
failed:
    D_00172160.f0 = 8;
    return 1;
}
