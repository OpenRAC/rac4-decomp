#include "common.h"

extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A028(void);
extern void func_0015A050(void);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_00719A28(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern void func_L00_0071A010(u8 *arg0, s32 arg1);
extern void func_L00_0071A058(void *arg0);
extern void *D_00220D14;
extern u8 D_171D38[];

// Menu step loop: polls a timer until the sequence ends, calls a vtable slot of the object, and returns the end flag.
s32 func_L00_00755C30(void *arg0, s32 arg1) {
    s32 done = 0;
    s32 ended = 0;
    s32 one;
    s32 lim;
    s32 start;
    s32 diff;
    s32 r;
    s32 v;
    u8 *menu;
    u8 *obj;
    void *vt;

    func_0015A028();
    menu = D_171D38;
    do {
        start = (s32)func_0012FEB0(func_0012E370(), 0x24000);
        func_L00_0071A010(D_00220D14, arg1);
        if (menu[0xBD] != 2) {
            obj = *(u8 **)((u8 *)arg0 + 0xD0);
            vt = *(void **)(obj + 0x58);
            v = func_L00_005C9F50(0x3772);
            (*(void (**)(void *, s32))((u8 *)vt + 0xE8))(*(void **)((u8 *)arg0 + 0xD0), v);
        }
        one = 1;
        if (done == 0) {
            lim = 0x493E0;
            do {
                func_0015A050();
                func_L00_0071A058(D_00220D14);
                diff = (s32)func_0012FEB0(func_0012E370(), 0x24000) - start;
                if (((u8 *)D_00220D14)[0x5C] != 0) {
                    done = 1;
                    ended = 1;
                } else {
                    done = (((u8 *)D_00220D14)[0x5D] != 0) ? one : done;
                }
                done = (diff > lim) ? one : done;
            } while (done == 0);
        }
        if (ended == 0) {
            void *o1 = D_00220D14;
            s32 k = func_L00_005C9F50(0x2ED6);
            s32 m = func_L00_005C9F50(0x3773);
            r = func_L00_00719A28(o1, k, m, 0x18, 0, 0, 0, 0.6f);
            if (r == 8) {
                done = 0;
            }
        }
    } while (done == 0);
    return ended;
}
