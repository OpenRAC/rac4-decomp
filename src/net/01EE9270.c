/* cflags: @ee296 -Os -G0 -fno-optimize-sibling-calls -mno-split-addresses */
#include "common.h"

typedef struct Item Item;
typedef struct { char _p0[0x10]; s32 (*f10)(void *, s32); } Vt;
struct Item { char _p0[0x9C]; s32 f9C; };
typedef struct { char _p0[0xD8]; Vt *vt; } Obj;
typedef struct { char _p0[8]; Item *items[0x100]; } List;
typedef struct { char _p0[0x5B1C]; s32 f5B1C; char _p5B20[0x838]; List *list; } Mgr;

extern void func_01EE8044(Mgr *arg0, Item *arg1);
extern void func_01EE918C(Mgr *arg0);
extern void func_01EE936C(Mgr *arg0);
extern void func_01EED7A8(Obj *arg0);
extern s32 func_01EEE12C(void);
extern Obj *func_01EEE2DC(void);
extern s32 func_01EEFC44(s32 arg0);
extern void func_01F0C090(u8 *arg0, s32 arg1);
extern u8 D_0019B460[];

void func_01EE9270(Mgr *m) {
    Item **p = m->list->items;
    s32 i;
    s32 temp;
    Obj *o;

    if (p == NULL) {
        func_01F0C090(D_0019B460, 0x933);
    }
    i = 0;
loop:
    if (i >= 0x100) goto done;
    i++;
    {
        Item *it = *p++;
        if (it == NULL) goto done;
        if (m->f5B1C) goto loop;
        if (it->f9C) func_01EE8044(m, it);
    }
    goto loop;
done:
    temp = func_01EEFC44(func_01EEE12C());
    o = func_01EEE2DC();
    if (o->vt->f10(o, temp) == 0) {
        func_01EED7A8(func_01EEE2DC());
    }
    func_01EE936C(m);
    func_01EE918C(m);
}
