/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern void func_001294F0(char *fmt, ...);
extern s32 func_0012A718();
extern void func_01E9AB50(s32, s32, void *, void *);
extern void func_01E9AE48(void *, void *, void *);
extern char D_001941B0[];
extern char D_00194218[];
extern char D_00194318[];
extern s32 D_1AD200;
extern s32 D_1AD380;
extern s32 D_1AD3AC;
extern s32 D_1AD3B0;
typedef struct { char b[0x38]; } Type1;

// Copies a 0x38-byte block out of the D_1AD200 reply into arg0 after a setup call, then calls func_01E9AE48 and func_01E9AB50.
s32 func_01E9A858(Type1 *arg0, s32 arg1, s32 arg2) {
    s32 *res = &D_1AD200;
    if (D_1AD3AC == 0) {
        func_001294F0(D_001941B0, D_00194318);
        func_001294F0(D_00194218);
        return -1;
    }
    func_0012A718(&D_1AD380, 3, 0, 0, 0, res, 0x180, 0, 0);
    *arg0 = *(Type1 *)((char *)res + 0x110);
    func_01E9AE48((char *)res + 0x10, arg0, &D_1AD3B0);
    func_01E9AB50(arg1, arg2, arg0, &D_1AD3B0);
    return *res;
}
