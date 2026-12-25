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
    s32 f10;
    s32 f14;
};

typedef struct Type3 Type3;
struct Type3 {
    u8 pad0[0x8];
    s32 f8;
};

typedef struct Type4 Type4;
struct Type4 {
    f32 f0;
    f32 f4;
    const char *f8;
    u32 fC;
};

typedef struct Type2 Type2;
struct Type2 {
    u8 pad0[0x80];
    Type3 *f80;
    u8 pad84[0x34];
    s32 fB8;
    u8 padBC[0x4];
    s32 fC0;
    s32 fC4;
    u8 padC8[0xC];
    Type4 *fD4;
    Type1 *fD8;
    u8 padDC[0x4];
    f32 fE0;
};

extern s32 web_get_heap(void);
extern void *func_01EF04A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, char *arg4);
extern s32 func_01EF0550(s32 object, s32 pointer_word);
extern void func_01F02184(Type2 *p, Type4 *out);
extern void func_01F023B4__pal(Type2 *arg0, s32 node, s32 arg2);
extern s32 xml_node_has_children(void *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_name(void *arg0);
extern s32 libc_strcmp(void *arg0, const u8 *arg1);
extern s32 xml_node_next(s32 *arg0);
extern char D_0019DC20[];
extern u8 D_0019DF00__pal[];
extern u8 D_0019DF08__pal[];

/* Allocates table's row table, then reads the "ROW" and "MY_RECORD_ROW" child elements of arg1. */
s32 func_01F021B0__pal(Type2 *table, void *arg1) {
    s32 n;
    s32 i;
    s32 node;
    s32 name;
    Type1 *p;
    s32 v;

    n = table->fC0;
    if (n < table->fC4) {
        n = table->fC4;
    }
    if (n > 0) {
        table->fD4 = func_01EF04A4(web_get_heap(), n << 4, 0, 0x439, D_0019DC20);
        for (i = 0; i < n; i++) {
            func_01F02184(table, &table->fD4[i]);
        }
    }
    if (xml_node_has_children(arg1) == 0) {
        assert_fail(D_0019DC20, 0x442);
    }
    for (node = xml_node_first_child(arg1); node != 0; node = xml_node_next((s32 *)node)) {
        name = xml_node_name((void *)node);
        if (name != 0) {
            if (libc_strcmp((void *)name, D_0019DF00__pal) == 0) {
                func_01F023B4__pal(table, node, 0);
            } else if (libc_strcmp((void *)name, D_0019DF08__pal) == 0) {
                if (table->fD8 != 0) {
                    func_01EF0550(table->f80->f8, table->fD8->f10);
                    func_01EF0550(table->f80->f8, (s32)table->fD8);
                    assert_fail(D_0019DC20, 0x458);
                }
                table->fD8 = func_01EF04A4(web_get_heap(), 0x18, 0, 0x45C, D_0019DC20);
                v = (s32)func_01EF04A4(web_get_heap(), table->fB8 * 24, 0, 0x45F, D_0019DC20);
                p = table->fD8;
                p->f14 = -1;
                p->f10 = v;
                p->f0 = table->fE0;
                p->f8 = 0;
                func_01F023B4__pal(table, node, 1);
            }
        }
    }
    return 1;
}
