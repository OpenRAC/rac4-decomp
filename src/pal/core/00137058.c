/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern int D_00166054;
extern int D_00166060;
extern int D_00166068;
extern int D_0016606C;
extern int D_00166070;
extern int D_001660A0;

extern int func_00126BB0(int);
extern void func_00126BC0(int);
extern void func_00129990(int);
extern int func_0012D420(void);
extern void func_0012D470(void);

/* Release the four handles and unregister the handler. */
void func_00137058__pal(void)
{
    s32 restore;

    if (D_00166054 != 0) {
        do {
            D_001660A0 = -1;
        } while (0);
        func_00126BC0(D_00166060);
    }
    func_00126BB0(D_00166068);
    func_00126BB0(D_0016606C);
    func_00126BB0(D_00166070);
    func_00126BB0(D_00166060);
    restore = func_0012D420();
    func_00129990(0x80000012);
    if (restore != 0) {
        func_0012D470();
    }
}
