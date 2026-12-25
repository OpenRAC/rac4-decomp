/* cflags: @ee296 -O2 -G8 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

extern void assert_fail(const char *name, int code);
extern unsigned int D_0019CC98[];

typedef struct {
    unsigned int unk0;
    unsigned int unk4;
    unsigned char pad8[0x10];
    float unk18;
    float unk1C;
    float unk20;
    unsigned char pad24[0x8];
    unsigned int unk2C;
    unsigned char pad30[0x50];
    void **unk80;
    unsigned char pad84[0x1C];
    unsigned int unkA0;
    unsigned char padA4[0x10];
    float unkB4;
    float unkB8;
    float unkBC;
} Args;

typedef struct {
    void **vtable;
} Obj;

typedef void (*Fn)(void *self, unsigned int a1, float f12, float f13, float f14, float f15,
                   float f16, float f17, unsigned int a2, unsigned int a3);

/* Draw method: passes the widget's position, size, colors and value to a renderer method. */
void func_01EF6D7C(Args *widget) {
    Obj *renderer = *(Obj **)widget->unk80;

    if (renderer == 0) {
        assert_fail((const char *)D_0019CC98, 0x41);
    }
    if (widget->unk0 == 0) {
        assert_fail((const char *)D_0019CC98, 0x42);
    }
    {
        unsigned int *vt = (unsigned int *)renderer->vtable;

        vt = (unsigned int *)vt[3];
        ((Fn)vt)(renderer, widget->unk4, widget->unk18, widget->unk1C,
                 widget->unkB4, widget->unkB8, widget->unk20, widget->unkBC,
                 widget->unk2C, widget->unkA0);
    }
}
