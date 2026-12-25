/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    f32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
};

typedef struct Type2 Type2;
struct Type2 {
    u8 padD0[0xD0];
    Type1 *fD0;
    u8 padD4[0x14];
    s32 fE8;
};

extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern s32 xml_node_value(void *arg0);
extern s32 ui_read_float_attribute(void *arg0, const u8 *arg1, f32 *arg2);
extern s32 func_01EF31D0(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF3318(s32 arg0, s32 arg1, s32 *arg2);
extern void func_01F06988(s8 *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 D_0016E658;
extern char D_0019DC20[];
extern u8 D_0019DCB0[];
extern u8 D_0019DD38[];
extern u8 D_0019DEC0[];
extern u8 D_0019DEC8[];
extern u8 D_0019DF58__pal[];

/* Reads one column's attributes from the element arg1 into the next entry of arg0's column table. */
s32 func_01F026E8__pal(Type2 *arg0, void *arg1) {
    s32 link;

    if (arg1 == 0) {
        assert_fail(D_0019DC20, 0x503);
        return 0;
    }
    ui_read_float_attribute(arg1, D_0019DD38, &arg0->fD0[D_0016E658].f10);
    arg0->fD0[D_0016E658].f0 = xml_node_value((void *)xml_node_first_child(arg1));
    arg0->fD0[D_0016E658].f4 = 0;
    arg0->fD0[D_0016E658].f4 = xml_node_attribute(arg1, D_0019DEC0);
    func_01EF3318((s32)arg1, (s32)D_0019DEC8, &link);
    arg0->fD0[D_0016E658].f18 = link;
    arg0->fD0[D_0016E658].fC = arg0->fD0[D_0016E658].f4 != 0;
    arg0->fD0[D_0016E658].f8 = xml_node_attribute(arg1, D_0019DCB0);
    func_01EF31D0((s32)arg1, (s32)D_0019DF58__pal, &arg0->fD0[D_0016E658].f1C);
    if (arg0->fD0[D_0016E658].fC != 0) {
        func_01F06988((s8 *)arg0->fD0[D_0016E658].f4);
        if (D_0016E658 < arg0->fE8) {
            arg0->fE8 = D_0016E658;
        }
    }
    D_0016E658++;
    return 1;
}
