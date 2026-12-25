/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0xB0];
    void *fB0;
    char _pB4[0x18];
    s32 fCC;
    s32 fD0;
};

s32 web_get_heap();
s32 func_01EF0550(s32, s32);
s32 func_01EF3748(void *);
extern s32 D_0016FF60[];
extern s32 D_00170358[];

/* Destructor of the list widget: frees its two item arrays, runs the base cleanup and frees it
   when bit 0 of the flags is set. */
void func_01EF7348(Type1 *widget, s32 flags) {
    widget->fB0 = D_00170358;
    if (widget->fCC != 0) {
        func_01EF0550(web_get_heap(), widget->fCC);
        widget->fCC = 0;
    }
    if (widget->fD0 != 0) {
        func_01EF0550(web_get_heap(), widget->fD0);
        widget->fD0 = 0;
    }
    widget->fB0 = D_0016FF60;
    if (flags & 1) {
        func_01EF3748(widget);
    }
}
