#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} Type1;

typedef struct {
    void (*f0)(void);
    u32 f4;
    void (*f8)(void);
    u32 fC;
    void (*f10)(void);
    u32 f14;
    void (*f18)(void);
    u32 f1C;
    void (*f20)(void);
    u32 f24;
    u32 f28;
} Type2;

typedef struct {
    u8 pad0[0x2D4];
    u8 f2D4;
    u8 pad2D5;
    u8 f2D6;
    u8 pad2D7;
    s32 f2D8;
} Type3;

extern void *func_0011A518(void *, s32, s32);
extern void func_0015B548(s32 val);
extern s32 func_0015B558(void);
extern void func_0015D818(void);
extern void func_0015D650(void);
extern void func_0015D678(void);
extern void func_0015D6A0(void);
extern void func_0015D6C8(void);
extern void func_00161118(s32 val);
extern s32 func_00161238(s32 a0);
extern s32 func_1ED5B90(Type2 *, s32 *);
extern Type3 D_172160[];

/* Register callbacks and update the menu state according to the result. */
s32 func_L00_007749C8(Type1 *arg0) {
    Type2 sp0;
    s32 sp30;
    Type3 *ptr;

    func_0015D818();
    func_0011A518(&sp0, 0, sizeof(sp0));
    sp0.f0 = func_0015D678;
    sp0.f8 = func_0015D650;
    sp0.f10 = 0;
    sp0.f18 = func_0015D6A0;
    sp0.f20 = func_0015D6C8;
    func_0015B548(func_1ED5B90(&sp0, &sp30));
    if (func_0015B558() != 0) {
        arg0->f10 = 5;
        if (arg0->f14 == 0) {
            arg0->f14 = 5;
        }
        return 0;
    }

    ptr = D_172160;
    ptr->f2D4 = 1;
    ptr->f2D8 = 0;
    ptr->f2D6 = 0;
    func_00161238(1);
    func_00161118(-1);
    return 1;
}
