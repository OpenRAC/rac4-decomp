/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strcmp(void *, const u8 *);
extern s32 xml_node_attribute(s32, void *);
extern void func_01F04A5C(void *, s32, u8 *, s32 *);
extern void assert_fail(const char *, s32);
extern u8 D_0019E0F0[];
extern u8 D_0019E110[];
extern u8 D_0019E120[];
extern u8 D_0019E128[];
extern u8 D_0019E130[];

/* Looks up two entries for node and reports to the log unless both are found and the status is 1. */
void func_01F049B8(void *arg0, s32 node) {
    s32 sp0;
    s32 temp_s1;
    s32 temp_v0;

    func_01F04A5C(arg0, node, D_0019E110, &sp0);
    if (sp0 == 1) {
        temp_s1 = xml_node_attribute(node, D_0019E120);
        temp_v0 = xml_node_attribute(node, D_0019E128);
        if ((temp_s1 != 0) && (temp_v0 != 0)) {
            libc_strcmp(D_0019E130, (const u8 *) temp_s1);
            return;
        }
        assert_fail(D_0019E0F0, 0x42);
    }
}
