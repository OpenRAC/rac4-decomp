/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct Type1 Type1;
struct Type1 {
    f32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    Type1 *f10;
    s32 f14;
};

typedef struct Type4 Type4;
struct Type4 {
    f32 f0;
    f32 f4;
    s32 f8;
    u32 fC;
};

typedef struct Type2 Type2;
struct Type2 {
    u8 pad0[0xB8];
    s32 fB8;
    u8 padBC[0x8];
    s32 fC4;
    u8 padC8[0x4];
    Type1 **fCC;
    u8 padD0[0x4];
    Type4 *fD4;
    Type1 *fD8;
    u8 padDC[0x84];
    f32 f160;
};

extern s32 D_0016E65C;
extern char D_0019DC20[];
extern u8 D_0019DD18__pal[];
extern u8 D_0019DD48__pal[];
extern u8 D_0019DD78__pal[];
extern u8 D_0019DF18__pal[];
extern u8 D_0019DF30__pal[];

extern s32 ui_read_float_attribute(void *arg0, const u8 *arg1, f32 *arg2);
extern s32 func_01EF328C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_name(void *arg0);
extern s32 xml_node_next(s32 *arg0);
extern s32 libc_strcmp(void *arg0, const u8 *arg1);
extern s32 func_01F029AC(Type2 *arg0, s32 arg1, Type1 *arg2);
extern void assert_fail(char *arg0, s32 arg1);

/* Reads one row element: its score and name, then each of its column children into the row's cells. */
s32 func_01F023B4__pal(Type2 *arg0, s32 node, s32 mine) {
    Type4 *row;
    s32 i;
    s32 child;
    s32 name;
    s32 in_range;
    Type1 *cell;

    if (arg0->fC4 <= 0) {
        return 1;
    }
    if (mine == 0) {
        row = &arg0->fD4[D_0016E65C];
    } else {
        row = (Type4 *)arg0->fD8;
        ui_read_float_attribute((void *)node, D_0019DF18__pal, &arg0->f160);
        func_01EF328C(node, (s32)D_0019DD78__pal, &arg0->fD8->f14);
    }
    if (node == 0) {
        assert_fail(D_0019DC20, 0x48A);
        return 0;
    }
    i = 0;
    ui_read_float_attribute((void *)node, D_0019DD48__pal, &row->f0);
    row->f8 = xml_node_attribute((void *)node, D_0019DD18__pal);
    for (child = xml_node_first_child((void *)node); child != 0; child = xml_node_next((s32 *)child)) {
        name = xml_node_name((void *)child);
        if (name != 0 && libc_strcmp((void *)name, D_0019DF30__pal) == 0) {
            in_range = mine != 0 || D_0016E65C < arg0->fC4;
            if (in_range) {
                if (i < arg0->fB8) {
                    if (mine == 0) {
                        cell = &arg0->fCC[D_0016E65C][i];
                    } else {
                        cell = &arg0->fD8->f10[i];
                    }
                    i++;
                    func_01F029AC(arg0, child, cell);
                } else {
                    assert_fail(D_0019DC20, 0x4B4);
                }
            } else if (mine == 0) {
                assert_fail(D_0019DC20, 0x4BA);
            }
        }
    }
    if (mine == 0) {
        D_0016E65C++;
    }
    return 1;
}
