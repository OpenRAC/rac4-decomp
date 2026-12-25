/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strcmp(const char *, const char *);
extern s32 xml_node_next(s32 *arg0);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_name(void *arg0);
extern s32 xml_node_has_children(void *arg0);
extern s32 func_01F020DC(void *);
extern s32 func_01F021B0(void *, s32);
extern s32 func_01F025D0(void *, s32);
extern s32 func_01F03110(void *);
extern void assert_fail(char *arg0, s32 arg1);
extern char D_0019DC20[];
extern char D_0019DE70[];
extern char D_0019DE78[];

/* Walk the entries of a list and dispatch on each entry's name. */
s32 func_01F01FC4(char *arg0) {
    s32 e;
    char *name;

    if (xml_node_has_children(*(void **)arg0) == 0) {
        assert_fail(D_0019DC20, 0x3F0);
    }
    e = xml_node_first_child(*(void **)arg0);
    while (e != 0) {
        name = (char *)xml_node_name((void *)e);
        if (name != 0) {
            if (libc_strcmp(name, D_0019DE70) == 0) {
                if (*(s32 *)(arg0 + 0xC4) > 0 || *(s32 *)(arg0 + 0xC0) > 0) {
                    func_01F021B0(arg0, e);
                }
            } else if (libc_strcmp(name, D_0019DE78) == 0) {
                func_01F025D0(arg0, e);
            } else {
                assert_fail(D_0019DC20, 0x409);
            }
        }
        e = xml_node_next((s32 *)e);
    }
    func_01F020DC(arg0);
    func_01F03110(arg0);
    return 1;
}
