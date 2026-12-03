/* Not matching yet: SIZE ours 288 / retail 276 (tools/try_func.py func_01EE73DC --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
typedef struct X X;
typedef struct { char _p0[0x14]; void (*f14)(X *, X *, s32); } Vt;
struct X { Vt *vt; };

extern X *func_01EE38EC(X *arg0);
extern X *func_01EE3960(void *arg0);
extern s32 func_01EE3A84(X *arg0);
extern s32 func_01EE3AC0(X *arg0);
extern void func_01F0C090(const u8 *arg0, s32 arg1);
extern u8 D_0019B460[];

void func_01EE73DC(s32 arg0, void *arg1, X *arg2, s32 arg3)
{
    X *var_s0;
    s32 var_s2;

    var_s2 = arg3;
    var_s0 = func_01EE3960(arg1);
    if (var_s0 != 0) {
        do {
            switch (func_01EE3A84(var_s0)) {
            case 0:
                func_01F0C090(D_0019B460, 0x45B);
                break;
            case 1:
                arg2->vt->f14(arg2, var_s0, arg0);
                break;
            case 2:
                break;
            case 3:
                break;
            default:
                func_01F0C090(D_0019B460, 0x465);
                break;
            }
            if (func_01EE3AC0(var_s0) != 0) {
                var_s2 += 1;
                func_01EE73DC(arg0, var_s0, arg2, var_s2);
            }
            var_s0 = func_01EE38EC(var_s0);
        } while (var_s0 != 0);
    }
}
