/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0xAC];
    void *fB0;
};

s32 ui_read_float_attribute(s32, void *, void *);
s32 func_01EF328C(s32, void *, void *);
s32 func_01EF339C(s32, void *, void *);
void func_01EF382C(void *, s32, s32);
void func_01EF6C68(void *);
extern s32 D_00170270[];
extern s32 D_0019CC60[];
extern s32 D_0019CC68[];
extern s32 D_0019CC70[];
extern s32 D_0019CC80[];
extern s32 D_0019CC90[];

/* Constructor of a widget class: builds the base widget, sets defaults and reads its attributes
   from the markup element. */
void func_01EF6CC0(Type1 *widget, s32 arg1, s32 arg2) {
    func_01EF382C(widget, arg1, arg2);
    widget->fB0 = D_00170270;
    func_01EF6C68(widget);
    ui_read_float_attribute(widget->f0, D_0019CC60, (void *)((u8 *)widget + 0xB4));
    ui_read_float_attribute(widget->f0, D_0019CC68, (void *)((u8 *)widget + 0xB8));
    ui_read_float_attribute(widget->f0, D_0019CC70, (void *)((u8 *)widget + 0xBC));
    func_01EF328C(widget->f0, D_0019CC80, (void *)((u8 *)widget + 0x2C));
    func_01EF339C(widget->f0, D_0019CC90, (void *)((u8 *)widget + 0xA0));
}
