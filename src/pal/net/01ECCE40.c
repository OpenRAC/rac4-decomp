/* cflags: @ee296 -O2 -G0 */
#include "net_transfer_record.h"
typedef struct {
    char pad[0x10];
    unsigned int f10;
    unsigned int f14;
} Arg;

/* Mark the transfer records in the requested range active. */
void func_01ECCE40__pal(Arg *arg0) {
    unsigned int i;
    Ent *p;

    if (arg0 == 0) {
        return;
    }
    if (arg0->f10 >= ((NetTransferRecordTable *)D_00167F38)->f10C) {
        return;
    }
    for (i = 0; i < arg0->f14; i++) {
        p = func_01EC9A08(i + arg0->f10);
        if (p == 0) {
            continue;
        }
        p->f0 = 1;
    }
}
