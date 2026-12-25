/* cflags: @ee296 -Os -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0xAC];
    void *fB0;
    s32 fB4;
    s32 fB8;
};

s32 func_01EEE12C(void);
void func_01EEED4C(s32, s32);
s32 ui_read_int_attribute(s32, s32, s32 *);
s32 func_01EF339C(s32, void *, void *);
void func_01EF382C(void *, s32, s32);
void func_01EF64F0(void *);
void func_01EF6720(void *);
void func_01EF681C(void *);
void func_01EF68E8(void *);
void func_01EF697C(void *);
extern s32 D_001701A8[];
extern s32 D_0019CB18[];
extern s32 D_0019CB28[];

/* Constructor of the page settings widget: builds the base widget, reads its attributes and
   applies the page's default settings. */
void func_01EF6594(Type1 *widget, s32 arg1, s32 arg2) {
    func_01EF382C(widget, arg1, arg2);
    widget->fB0 = D_001701A8;
    func_01EF64F0(widget);
    ui_read_int_attribute(widget->f0, (s32)D_0019CB18, &widget->fB4);
    func_01EF339C(widget->f0, D_0019CB28, &widget->fB8);
    if (widget->fB8 != 0) {
        func_01EEED4C(func_01EEE12C(), widget->fB8);
    }
    func_01EF697C(widget);
    func_01EF68E8(widget);
    func_01EF6720(widget);
    func_01EF681C(widget);
}
