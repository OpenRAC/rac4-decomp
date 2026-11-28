/* Not matching yet: BYTES 8/216 (tools/try_func.py func_00510EE0 --diff). Not part of the build. */
#include "common.h"

extern void *func_00488C98(s32);

s32 *func_00510EE0(s32 *arg0) {
    s32 *s0;
    s32 *s1;
    s32 *t0;
    s32 *t1;
    s32 *t2;
    s32 *t3;
    s32 *t4;
    s32 *t5;
    s32 *t6;
    s32 *v0;

    s0 = arg0;
    s1 = 0;
    if (func_00488C98((s32)s0) != NULL) {
        v0 = func_00488C98((s32)s0);
        s1 = ((s32 *(*)(s32 *)) * (u32 *)((u8 *)v0 + 0x18))(s0);
        if (s1 != 0) {
            return s1;
        }
    }
    t0 = *(s32 **)((u8 *)s0 + 0xB8);
    if (t0 != 0) {
        t1 = *(s32 **)((u8 *)t0 + 0xB8);
        if (t1 != 0) {
            t2 = *(s32 **)((u8 *)t1 + 0xB8);
            if (t2 != 0) {
                t3 = *(s32 **)((u8 *)t2 + 0xB8);
                if (t3 != 0) {
                    t4 = *(s32 **)((u8 *)t3 + 0xB8);
                    if (t4 != 0) {
                        t5 = *(s32 **)((u8 *)t4 + 0xB8);
                        if (t5 != 0) {
                            t6 = *(s32 **)((u8 *)t5 + 0xB8);
                            if (t6 != 0) {
                                s0 = *(s32 **)((u8 *)t6 + 0xB8);
                                if (s0 == 0) {
                                    s0 = t6;
                                }
                            } else {
                                s0 = t5;
                            }
                        } else {
                            s0 = t4;
                        }
                    } else {
                        s0 = t3;
                    }
                } else {
                    s0 = t2;
                }
            } else {
                s0 = t1;
            }
        }
    }
    v0 = func_00488C98((s32)s0);
    if (v0 != 0) {
        s1 = ((s32 *(*)(s32 *)) * (u32 *)((u8 *)v0 + 0x4))(s0);
    }
    return s1;
}
