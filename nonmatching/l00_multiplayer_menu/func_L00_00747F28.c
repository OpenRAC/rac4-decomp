/* Not matching yet: SIZE ours 1148 / disc 1152 (tools/try_func.py func_L00_00747F28 --diff). Not part of the build. */
#include "common.h"

typedef struct {
    char name[15][16];
    u8 fF0[10];
    u8 fFA[10];
    u8 f104[0x1A4 - 0x104];
    s16 f1A4;
    u8 count;
} Setup;

typedef struct {
    u8 pad0[0x58];
} Block;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    u8 pad18[8];
    s32 f20;
} Front;

typedef struct {
    s32 a[8];
    s32 b[8];
    s32 c[8];
    s32 d[8];
    s32 e[8];
    s32 f[8];
    s32 g[8];
    s32 h[8];
    s32 i[8];
    u8 j[8];
    u8 k[8];
    s32 slot[4];
} Players;

typedef struct {
    u8 pad0[0x18];
    s32 a[4];
    s32 b[4];
    s32 c[4];
    s32 d[4];
    s32 e[4];
    s32 f[4];
    s32 g[4];
    s32 h[4];
    s32 i[4];
    u8 j[4];
} Picks;

typedef struct {
    u8 pad0[0x5C0];
} Record;

typedef struct Menu Menu;

typedef struct {
    u8 pad0[0x140];
    void (*refresh)(Menu *);
} MenuVtable;

struct Menu {
    u8 pad0[0x58];
    MenuVtable *vt;
    u8 pad5C[0x264 - 0x5C];
    s32 ids[4];
    s32 f274[4];
    s32 f284[4];
    u8 f294[4];
};

typedef struct {
    char *s[4];
} Names;

extern char *func_0045E038(s32);
extern s32 func_L00_00747A20(Menu *);
extern void func_0011A9EC(char *, char *);
extern void func_L00_00707A98(void);
extern void func_0045CA60(s32, s32, s32);

extern Setup *D_0021DFE8;
extern Block *D_0021DFF0;
extern Block D_001737E8;
extern char D_00221288;
extern Front D_00172160;
extern Players D_001DFAB0;
extern Picks D_00171D38;
extern Record D_001EE600[];
extern Record *D_0021DDD8[];
extern s32 D_001711D0[];
extern s32 D_001DFBE0[];
extern u8 D_00171DEC[];
extern s32 *D_0021DDA4;

// Fills the empty player names, writes the chosen players' settings into the game tables and leaves the menu.
void func_L00_00747F28(Menu *menu) {
    char *labels[4] = {func_0045E038(0xFF5), func_0045E038(0xFF6), func_0045E038(0xFF7), func_0045E038(0xFF8)};
    s32 *ids = menu->ids;
    s32 i;
    s32 slot;
    s32 id;
    s32 time;
    s32 count;

    for (i = 0; i < 4; i++) {
        if (~ids[i] == 0 || menu->f294[i] == 0) {
            D_0021DFE8->name[i][0] = D_00221288;
        }
    }
    count = func_L00_00747A20(menu);
    D_00172160.f20 = count;
    D_00172160.f14 = count;
    D_0021DFE8->count = count;
    slot = -1;
    for (i = 0; i < D_0021DFE8->count; i++) {
        do {
            slot++;
        } while (ids[slot] == -1);
        func_0011A9EC(D_0021DFE8->name[i], labels[i]);
        D_0021DFE8->fF0[i] = menu->f274[slot];
        D_0021DFE8->fFA[i] = menu->f284[slot];
        D_0021DFE8->f104[i] = 0;
        *D_0021DFF0 = D_001737E8;
        id = ids[slot];
        D_00171D38.a[i] = D_001DFAB0.a[id];
        D_00171D38.b[i] = D_001DFAB0.b[id];
        D_00171D38.c[i] = D_001DFAB0.c[id];
        D_00171D38.d[i] = D_001DFAB0.d[id];
        D_00171D38.e[i] = D_001DFAB0.e[id];
        D_00171D38.f[i] = D_001DFAB0.f[id];
        D_00171D38.g[i] = D_001DFAB0.g[id];
        D_00171D38.h[i] = D_001DFAB0.h[id];
        D_00171D38.i[i] = D_001DFAB0.i[id];
        D_00171D38.j[i] = D_001DFAB0.j[id];
        D_0021DDD8[i] = &D_001EE600[id];
        D_001711D0[i] = D_001DFAB0.j[id];
        D_00171DEC[id] = D_001DFAB0.k[id];
        D_001DFBE0[i] = id;
    }
    for (; i < 4; i++) {
        D_001DFAB0.slot[i] = -1;
    }
    func_L00_00707A98();
    menu->vt->refresh(menu);
    time = D_0021DFE8->f1A4;
    if (*D_0021DDA4 >= 2 && time <= 59) {
        time += 20;
    }
    func_0045CA60(time, 0, -1);
}
