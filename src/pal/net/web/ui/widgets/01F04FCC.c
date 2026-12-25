/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char pad4[0x28];
    u32 f2C;
    s32 f30;
    char pad34[0x6C];
    s32 fA0;
    char padA4[0xC];
    void *fB0;
    s32 fB4;
    s32 fB8;
    f32 fBC;
    char padC0[0x190];
    s32 f250;
    s32 f254;
    char pad258[0xC];
    s32 f264;
    u32 f268;
    u32 f26C;
    f32 f270;
    f32 f274;
    char pad278[4];
    void *f27C;
};

extern void func_01EF382C(void *);
extern void func_01F04EC4(Type1 *a0);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_float_attribute(void *arg0, const u8 *arg1, f32 *arg2);
extern s32 func_01EF31D0(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF328C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern void assert_fail(char *arg0, s32 arg1);
extern void func_01F05D6C__pal(Type1 *arg0);
extern s32 func_01EEE12C(void);
extern void func_01EEF814(void *arg0, s32 arg1, s32 arg2);
extern s32 func_01EF0B3C(s32 arg0);
extern void *func_01EF0ADC(void *arg0, s32 arg1);
extern void func_01EF0BA8(void *arg0);
extern void *D_00170D58__pal[];
extern u8 D_0019E208__pal[];
extern u8 D_0019E218__pal[];
extern u8 D_0019E228__pal[];
extern u8 D_0019E230__pal[];
extern u8 D_0019E240__pal[];
extern u8 D_0019E250__pal[];
extern u8 D_0019E260__pal[];
extern u8 D_0019E270__pal[];
extern char D_0019E280__pal[];
extern u8 D_0019E290__pal[];
extern u8 D_0019E2A0__pal[];
extern u8 D_0019E2B0__pal[];
extern u8 D_0019E2B8__pal[];
extern u8 D_0019E2C8__pal[];

/* Runs the base init, sets the vtable and defaults, reads attributes from element a0->f0, then builds a new object stored at a0->f27C. */
void func_01F04FCC__pal(Type1 *a0) {
    void *list;

    func_01EF382C(a0);
    a0->fB0 = D_00170D58__pal;
    func_01F04EC4(a0);
    ui_read_int_attribute(a0->f0, (s32)D_0019E208__pal, &a0->fB4);
    ui_read_float_attribute((void *)a0->f0, D_0019E218__pal, &a0->fBC);
    func_01EF31D0(a0->f0, (s32)D_0019E228__pal, &a0->fB8);
    func_01EF328C(a0->f0, (s32)D_0019E230__pal, &a0->f30);
    func_01EF328C(a0->f0, (s32)D_0019E240__pal, (s32 *)&a0->f2C);
    func_01EF328C(a0->f0, (s32)D_0019E250__pal, (s32 *)&a0->f26C);
    func_01EF328C(a0->f0, (s32)D_0019E260__pal, (s32 *)&a0->f268);
    ui_read_int_attribute(a0->f0, (s32)D_0019E270__pal, &a0->f250);
    if (a0->f250 < 0) {
        assert_fail(D_0019E280__pal, 0x50);
    }
    if (a0->f250 > 100) {
        assert_fail(D_0019E280__pal, 0x51);
    }
    ui_read_int_attribute(a0->f0, (s32)D_0019E290__pal, &a0->f254);
    if (a0->f254 < 0) {
        assert_fail(D_0019E280__pal, 0x53);
    }
    ui_read_int_attribute(a0->f0, (s32)D_0019E2A0__pal, &a0->f264);
    func_01EF339C(a0->f0, D_0019E2B0__pal, &a0->fA0);
    if (a0->f264 != 0) {
        func_01F05D6C__pal(a0);
    } else {
        func_01EEF814((void *)func_01EEE12C(), 0xC, (s32)a0);
    }
    ui_read_float_attribute((void *)a0->f0, D_0019E2B8__pal, &a0->f270);
    ui_read_float_attribute((void *)a0->f0, D_0019E2C8__pal, &a0->f274);
    list = (void *)func_01EF0B3C(0x10);
    func_01EF0ADC(list, 0);
    a0->f27C = list;
    func_01EF0BA8(list);
}
