/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"

extern void xml_node_free(void **p);
extern void func_01EE90EC(void *a0);
extern void func_01EE955C(s32, s32);
extern void *func_01EE98D8(void *arg0, s32 arg1);
extern void func_01EEFA5C(void);
extern void func_01EF0C1C(void *a0);
extern void func_01EF0C54(void *arg0);

/* Cancels what the page is loading and resets its history timer and refresh state; with `arg1` 0
   it also releases the transport and sets state 0. */
void func_01EE66B0(s32 page, s32 keep_transport) {
    void **temp_v0;
    s32 temp_v0_2;
    s32 temp_s0;

    if (keep_transport == 0) {
        if (*(s32 *)(page + 0x5B10) != 0) {
            temp_v0 = *(void ***)(page + 0x5B20);
            if (temp_v0 != NULL) {
                (*(void (**)(void **))(*(s32 *)temp_v0 + 0x18))(temp_v0);
                *(s32 *)(page + 0x5B20) = 0;
            }
            func_01EE955C(page, 0);
        }
    }
    if (func_01EE98D8((void *)page, 0) != 0) {
        func_01EE90EC((void *)page);
    }
    temp_v0_2 = *(s32 *)(page + 0x3A34);
    if (temp_v0_2 != 0) {
        xml_node_free((void **)temp_v0_2);
        *(s32 *)(page + 0x3A34) = 0;
    }
    temp_s0 = page + 0x5AFC;
    *(s32 *)(page + 0x5B18) = 0;
    *(s32 *)(page + 0x5B1C) = 0;
    func_01EF0C54((void *)temp_s0);
    func_01EF0C1C((void *)temp_s0);
    *(s32 *)(page + 0x5B0C) = 0;
    func_01EEFA5C();
}
