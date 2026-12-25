/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strcmp(void *, const u8 *);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern char *web_copy_string(char *dst, char *src, u32 size);
extern s32 func_01EEE12C(void);
extern void func_01EF382C(void *);
extern s32 func_01EF3E04(s32 arg0);
extern void assert_fail(char *arg0, s32 arg1);

extern u8 D_00170DE8[];
extern char D_0019E2D0[];
extern char D_0019E2E0[];
extern u8 D_0019E2F0[];

/* Initialize a network handler object, assert no duplicate name exists in the active list, and bind its sub-handle. */
void func_01F066D4(void *arg0, void *arg1) {
    s32 i;
    void **list;

    func_01EF382C(arg0);
    *(void **)((u8 *)arg0 + 0xB0) = D_00170DE8;
    web_copy_string((char *)arg0 + 0x38, D_0019E2D0, 0x40);

    list = (void **)(*(u32 *)(*(u8 **)(func_01EEE12C() + 0xA4) + 0x635C) + 8);
    for (i = 0; i < 0x100 && list[i] != 0; i++) {
        if (list[i] != arg0) {
            if (libc_strcmp((void *)func_01EF3E04((s32)list[i]), (const u8 *)D_0019E2D0) == 0) {
                assert_fail(D_0019E2E0, 0x24);
            }
        }
    }

    *(s32 *)((u8 *)arg0 + 0x34) = xml_node_attribute(arg1, D_0019E2F0);
    if (*(s32 *)((u8 *)arg0 + 0x34) == 0) {
        assert_fail(D_0019E2E0, 0x2A);
    }
}
