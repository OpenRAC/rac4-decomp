/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern int D_00165FD4;
extern int D_00165FE0;
extern int D_00165FE8;
extern int D_00165FEC;
extern int D_00165FF0;
extern int D_00166020;

extern int func_00126BB0(int);
extern void func_00126BC0(int);
extern void func_00129990(int);
extern int func_0012D420(void);
extern void func_0012D470(void);

/* Release the four handles and unregister the handler. */
void func_00137058(void)
{
    s32 restore;

    if (D_00165FD4 != 0) {
        do {
            D_00166020 = -1;
        } while (0);
        func_00126BC0(D_00165FE0);
    }
    func_00126BB0(D_00165FE8);
    func_00126BB0(D_00165FEC);
    func_00126BB0(D_00165FF0);
    func_00126BB0(D_00165FE0);
    restore = func_0012D420();
    func_00129990(0x80000012);
    if (restore != 0) {
        func_0012D470();
    }
}
