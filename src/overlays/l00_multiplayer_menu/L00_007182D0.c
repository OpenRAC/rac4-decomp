#include "common.h"

typedef struct Context {
    u8 pad0[0x64];
    s32 x64[0x29];
} Context;

typedef struct Heap {
    u8 pad0[0x14];
    u8 *x14;
    u8 *x18;
    u8 pad1C[0x4];
    u8 *x20;
} Heap;

extern Heap D_003B16D0;
extern u8 D_003B1C60[];
extern u8 D_004B9A10[];
extern u8 D_004C1F30[];
extern void *D_0021DF6C;
extern void *D_0021DF70;
extern void *D_0021DF78;

Context *D_00220D14 = 0;
u8 *D_00220D18 = 0;
s32 D_00220D1C = 0;
void *D_0021DF74 = 0;
void *D_0021DF7C = 0;

void *func_L00_0015DB80(s32, void *);
Context *func_L00_00719F68(void *);
s32 func_L00_00718C60(u8 *, s32);
void *func_01EED5A8(void *);
void *func_01EED5EC(void *);
void *func_L00_0077D1C8(void *);
void *func_L00_0077DEC0(void *);
void *func_L00_0077DF80(void *);
void func_L00_00709158(void);
void func_L00_0070A530(void);
void func_L00_0070D290(void);
void func_L00_0073B2F0(void);
void func_L00_007517F0(void);
void func_L00_0075CC38(void);

// Sets up the level's memory: a 0x130-byte context with 41 entries, then
// several objects carved one after another from a fixed buffer.
// func_01EED5A8 and func_01EED5EC are declared here as returning a pointer
// (their code leaves a value in v0); only the register choice depends on it.
void func_L00_007182D0(u8 *base, s32 size) {
    s32 i;
    u8 *b;
    u8 *p;
    u8 *q;

    D_003B16D0.x20 = base + size;
    D_00220D1C = size;
    D_003B16D0.x14 = base;
    D_00220D18 = base;
    D_00220D14 = func_L00_00719F68(func_L00_0015DB80(0x130, base));
    D_00220D18 += 0x130;
    D_00220D1C -= 0x130;
    for (i = 0; i < 0x29; i++) {
        D_00220D14->x64[i] = func_L00_00718C60((u8 *)D_00220D14, i);
    }
    b = D_003B1C60;
    p = func_L00_0015DB80(4, b);
    b += 4;
    func_01EED5A8(p);
    D_0021DF6C = p;
    *(u8 **)p = D_004B9A10;
    D_0021DF70 = func_L00_0077D1C8(func_L00_0015DB80(8, b));
    b += 8;
    q = func_L00_0015DB80(0xE4, b);
    b += 0xE4;
    func_01EED5EC(q);
    *(u8 **)(q + 0xD8) = D_004C1F30;
    D_0021DF74 = q;
    D_0021DF78 = func_L00_0077DEC0(func_L00_0015DB80(0x10420, b));
    D_0021DF7C = func_L00_0077DF80(func_L00_0015DB80(0x404, b + 0x10420));
    func_L00_00709158();
    func_L00_0070A530();
    func_L00_0070D290();
    func_L00_0073B2F0();
    func_L00_007517F0();
    func_L00_0075CC38();
    D_003B16D0.x18 = D_00220D18;
}
