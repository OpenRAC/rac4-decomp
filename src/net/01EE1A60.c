/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "net_control_list.h"

extern s32 D_0016AC20;
extern void func_01EE1A10(s32);

void func_01EE1A60(void) {
    NetControlNode *p;

    while ((p = D_0016AC1C) != 0) {
        func_01EE1690(p);
        func_01EE1A10((s32)p);
    }
    while ((p = D_0016AC18) != 0) {
        func_01EE1690(p);
        func_01EE1A10((s32)p);
    }
    D_0016AC20 = 0;
}
