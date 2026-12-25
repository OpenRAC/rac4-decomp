#include "common.h"
#include "names/pal/core.h"

typedef struct Widget Widget;
typedef struct WidgetVt {
    u8 pad0[0x20];
    void (*setState)(Widget *, s32, s32);
    u8 pad24[0x48 - 0x24];
    void (*setScale)(Widget *, f32, f32);
    u8 pad4C[0xE8 - 0x4C];
    void (*setText)(Widget *, char *);
} WidgetVt;
struct Widget {
    u8 pad0[0x58];
    WidgetVt *vt;
};

typedef struct Obj {
    u8 pad0[0xC8];
    Widget *xC8;
    Widget *xCC[5];
    u8 padE0[0x240 - 0xE0];
    s32 x240;
    u8 pad244[0x4B1 - 0x244];
    u8 x4B1[0x50];
} Obj;

typedef struct Pair {
    s32 a;
    char *b;
} Pair;

typedef struct Pairs {
    Pair p[3];
} Pairs;

extern char D_002212F0[];
extern u8 D_00171DB8[];

extern void func_L00_0071FC90(Obj *, s32, u32);
extern void func_L00_0071F230(Obj *);
extern void *libc_memset(void *, s32, s32);
extern char *func_0045E850(s32);
extern s32 func_L00_006A0AF8(s32, char *);
extern void func_L00_0074A3B0(Obj *);
extern void func_L00_0074A5B0(Obj *);

/* Opens the results screen: sets the title and footer prompts, hides the table cells, fills them
   in and clears the screen's 0x50-byte state. */
void func_L00_0074A0C8(Obj *menu) {
    Pairs prompts;
    Pairs prompt_init;
    u32 i;
    s32 j;

    func_L00_0071FC90(menu, 0x1A, 0xFFFFFFFF);
    menu->xC8->vt->setText(menu->xC8, D_002212F0);
    menu->xC8->vt->setState(menu->xC8, 2, 0);
    func_L00_0071F230(menu);
    libc_memset(&prompt_init.p[0], 0, 8);
    prompt_init.p[0].a = 0x2C;
    prompt_init.p[0].b = func_0045E850(0x240D);
    libc_memset(&prompt_init.p[1], 0, 8);
    prompt_init.p[1].a = 0x2B;
    prompt_init.p[1].b = D_002212F0;
    libc_memset(&prompt_init.p[2], 0, 8);
    prompt_init.p[2].a = 0x2A;
    prompt_init.p[2].b = func_0045E850(0x100);
    prompts = prompt_init;
    for (i = 0; i < 3; i++) {
        func_L00_006A0AF8(menu->x240 | prompts.p[i].a, prompts.p[i].b);
    }
    if (D_00171DB8[0xBD] == 2) {
        for (j = 0; j < 5; j++) {
            menu->xCC[j]->vt->setScale(menu->xCC[j], 0.9f, 0.9f);
        }
    }
    func_L00_0074A3B0(menu);
    func_L00_0074A5B0(menu);
    libc_memset(menu->x4B1, 0, 0x50);
}
