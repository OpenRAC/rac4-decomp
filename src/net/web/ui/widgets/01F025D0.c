/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type1 Type1;
struct Type1 {
    void *f0;
    s32 f4;
    s32 f8;
    s32 fC;
    f32 f10;
    s32 f14;
    void *f18;
    s32 f1C;
};

typedef struct Type2 Type2;
struct Type2 {
    u8 pad0[0xB8];
    s32 fB8;
    u8 padBC[0x14];
    Type1 *fD0;
    u8 padD4[0x8];
    f32 fDC;
    u8 padE0[0x44];
    s32 f124;
};

extern s32 web_get_heap(void);
extern Type1 *func_01EF04A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, char *arg4);
extern void func_01F02880(Type2 *arg0, void *arg1);
extern s32 xml_node_has_children(void *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_name(void *arg0);
extern s32 libc_strcmp(void *arg0, const u8 *arg1);
extern s32 func_01F026E8(Type2 *arg0, void *arg1);
extern s32 xml_node_next(s32 *arg0);
extern char D_0019DC20[];
extern u8 D_0019DEB8[];

/* Allocates table's column table, fills its defaults, then reads every "COLUMN" child element of arg1. */
s32 func_01F025D0(Type2 *table, void *arg1) {
    Type1 *p;
    s32 i;
    s32 node;
    s32 name;

    p = func_01EF04A4(web_get_heap(), table->fB8 << 5, 0, 0x4D5, D_0019DC20);
    table->fD0 = p;
    for (i = 0; i < table->fB8; i++) {
        p->f1C = table->f124;
        p->f10 = table->fDC;
        p->f0 = 0;
        p->f18 = 0;
        p++;
    }
    func_01F02880(table, arg1);
    if (xml_node_has_children(arg1) == 0) {
        assert_fail(D_0019DC20, 0x4E3);
    }
    for (node = xml_node_first_child(arg1); node != 0; node = xml_node_next((s32 *)node)) {
        name = xml_node_name((void *)node);
        if (name != 0 && libc_strcmp((void *)name, D_0019DEB8) == 0) {
            func_01F026E8(table, (void *)node);
        }
    }
    return 1;
}
