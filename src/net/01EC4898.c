/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

extern s32 func_01EA7538(void);
extern void func_01EAB2A0(void *arg0, void *arg1);
extern s32 func_01EC49F0(void);
extern s32 func_01EC4AB8(void *arg0, void *arg1);
extern s32 func_01EC5888(void *arg0, void *arg1);
extern s32 func_01EC7140(void *arg0);

typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[0x88];
    void *unk94[2];
    void *unk9C;
} S1;

typedef struct {
    u8 pad[4];
    s32 unk4;
} S2;

typedef struct {
    u8 pad[0x30];
    s32 unk30;
} S3;

s32 func_01EC4898(S1 *arg0, s32 arg1) {
    s32 s0;
    u32 i;
    S2 *obj;
    S3 *p;
    s32 ret;
    u32 sp0;

    s0 = arg0->unk8;
    if (s0 == 2) {
        ret = func_01EC49F0();
        if (ret != 0) {
            return ret;
        }
        if (arg0->unk8 == s0) {
            return 0;
        }
    }

    for (i = 0; i < 2; i++) {
        obj = arg0->unk94[i];
        if (obj != 0 && obj->unk4 != 0) {
            ret = func_01EC4AB8(arg0, obj);
            if (ret != 0) {
                return ret;
            }
        }
    }

    func_01EA7538();

    for (i = 0; i < 2; i++) {
        obj = arg0->unk94[i];
        if (obj != 0 && obj->unk4 != 0) {
            ret = func_01EC7140(obj);
            if (ret != 0) {
                return ret;
            }
            if (arg1 != 0) {
                ret = func_01EC5888(arg0, obj);
                if (ret != 0) {
                    return ret;
                }
            }
        }
    }

    if (arg0->unk8 == 8) {
        p = arg0->unk9C;
        if (p->unk30 != 0) {
            sp0 = 0;
            func_01EAB2A0((u8 *)p + 0x28, &sp0);
            if (sp0 >= 0x7531) {
                return 0xCB2E;
            }
        }
    }
    return 0;
}
