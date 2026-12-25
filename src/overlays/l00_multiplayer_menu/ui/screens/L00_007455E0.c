#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/levels.h"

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

extern char D_00221228[];
extern u8 D_00171D38[];

extern void func_L00_0071BE28(Obj *, s32, u32);
extern void func_L00_0071B3C8(Obj *);
extern void *libc_memset(void *, s32, s32);
extern char *text_get(s32);
extern s32 gui_element_set_text_level(s32, char *);
extern void func_L00_007458C8(Obj *);
extern void func_L00_00745AC8(Obj *);

/* Opens the results screen: sets the title and footer prompts, hides the table cells, fills them
   in and clears the screen's 0x50-byte state. */
void func_L00_007455E0(Obj *menu) {
    Pairs prompts;
    Pairs prompt_init;
    u32 i;
    s32 j;

    func_L00_0071BE28(menu, 0x1A, 0xFFFFFFFF);
    menu->xC8->vt->setText(menu->xC8, D_00221228);
    menu->xC8->vt->setState(menu->xC8, 2, 0);
    func_L00_0071B3C8(menu);
    libc_memset(&prompt_init.p[0], 0, 8);
    prompt_init.p[0].a = 0x2C;
    prompt_init.p[0].b = text_get(0x240D);
    libc_memset(&prompt_init.p[1], 0, 8);
    prompt_init.p[1].a = 0x2B;
    prompt_init.p[1].b = D_00221228;
    libc_memset(&prompt_init.p[2], 0, 8);
    prompt_init.p[2].a = 0x2A;
    prompt_init.p[2].b = text_get(0x100);
    prompts = prompt_init;
    for (i = 0; i < 3; i++) {
        gui_element_set_text_level(menu->x240 | prompts.p[i].a, prompts.p[i].b);
    }
    if (D_00171D38[0xBD] == 2) {
        for (j = 0; j < 5; j++) {
            menu->xCC[j]->vt->setScale(menu->xCC[j], 0.9f, 0.9f);
        }
    }
    func_L00_007458C8(menu);
    func_L00_00745AC8(menu);
    libc_memset(menu->x4B1, 0, 0x50);
}
