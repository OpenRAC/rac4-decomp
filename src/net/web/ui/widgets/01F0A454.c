/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(void *, const u8 *);
extern s32 func_0011EB90(s32 a0);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_name(void *arg0);
extern s32 xml_node_value(void *arg0);
extern s32 func_01EF3470(s32 arg0, s32 arg1);
extern s32 func_01F0A710(void *, s32);
extern s32 func_01F0A870(void *, s32);
extern void assert_fail(const char *, s32);
extern s32 ui_form_handler_file_name[];
extern s32 D_0019E5F0[];
extern s32 D_0019E600[];
extern s32 D_0019E610[];
extern s32 D_0019E618[];
extern s32 D_0019E620[];

/* Handles an XML element: for the first tag, reports the child value (and stores a number from
   another child at 0x210) or else collects the form's fields; for the second, reports whether a
   child number differs from 0x4FC6. */
void func_01F0A454(void *handler, s32 node, s32 arg2, void *listener) {
    s32 kind;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 flag;
    void *temp_a0;
    void *temp_a0_2;
    void *obj;

    if (libc_strcmp((void *)xml_node_name((void *)node), (const u8 *)D_0019E5F0) == 0) {
        temp_v0 = func_01EF3470(node, (s32)D_0019E610);
        if (temp_v0 != 0) {
            kind = func_01F0A710(handler, temp_v0);
            temp_v0_2 = func_01EF3470(node, (s32)D_0019E618);
            if (temp_v0_2 != 0) {
                *(s32 *)((u8 *)handler + 0x210) = func_0011EB90(xml_node_value((void *)xml_node_first_child((void *)temp_v0_2)));
            }
            temp_a0 = *(void **)((u8 *)listener + 0x10);
            obj = *(void **)((u8 *)temp_a0 + 0x10);
            ((void (*)(void *, s32))((s32 *)obj)[4])(temp_a0, kind);
        } else {
            if (func_01F0A870(handler, node) == 0) {
                assert_fail((const char *)ui_form_handler_file_name, 0x7B);
            }
        }
    } else {
        if (libc_strcmp((void *)xml_node_name((void *)node), (const u8 *)D_0019E600) == 0) {
            flag = 1;
            temp_v0_3 = func_01EF3470(node, (s32)D_0019E610);
            if (temp_v0_3 != 0) {
                temp_v0_4 = func_01EF3470(temp_v0_3, (s32)D_0019E620);
                if (temp_v0_4 != 0) {
                    flag = func_0011EB90(xml_node_value((void *)xml_node_first_child((void *)temp_v0_4))) != 0x4FC6;
                }
            }
            temp_a0_2 = *(void **)((u8 *)listener + 0x10);
            obj = *(void **)((u8 *)temp_a0_2 + 0x10);
            ((void (*)(void *, s32))((s32 *)obj)[9])(temp_a0_2, flag);
            return;
        }
        assert_fail((const char *)ui_form_handler_file_name, 0xA1);
    }
}
