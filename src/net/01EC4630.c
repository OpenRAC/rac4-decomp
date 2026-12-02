/* cflags: @ee32-040921 -O2 -G0 */
#include "common.h"

typedef struct Elem94 {
    u8 pad[0x1C];
    void *unk1C;
} Elem94;

typedef struct Obj {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 pad[0x94 - 0xC];
    Elem94 *unk94[2];
    void *unk9C;
} Obj;

extern s32 D_0016954C;

s32 func_01EA6FD0(s32, s32, s32);
s32 func_01EA71C8(void *, s32 *);
void func_01EA76E8(void *);
s32 func_01EC5248(u32);
void func_01EC6F70(s32, s32, s32, s32);
void func_01EC72E0(s32);
void func_01EC7920(s32, void *, s32, s32);

void func_01EC4630(u32 a0, s32 a1)
{
    s32 sp4;
    s8 buf;
    Obj *obj;
    void *p;
    u32 i;

    obj = (Obj *)func_01EC5248(a0);
    if (obj == NULL) {
        return;
    }
    if (obj->unk8 == 1) {
        return;
    }
    p = obj->unk9C;
    if (p != NULL) {
        if (obj->unk8 == 8) {
            sp4 = 0;
            func_01EA71C8((s8 *)p + 0x6C, &sp4);
            if (sp4 != 0) {
                func_01EC72E0(sp4);
                if (func_01EA6FD0(D_0016954C, (s32)((s8 *)p + 0x6C), sp4) == 0) {
                    func_01EC6F70((s32)p, D_0016954C, sp4, 0x2710);
                    if (func_01EA71C8((s8 *)p + 0x6C, &sp4) == 0 && sp4 != 0) {
                        func_01EC72E0(sp4);
                        if (func_01EA6FD0(D_0016954C, (s32)((s8 *)p + 0x6C), sp4) == 0) {
                            func_01EC6F70((s32)p, D_0016954C, sp4, 0x2710);
                        }
                    }
                }
            }
        }
        buf = a1;
        obj->unk8 = 9;
        func_01EC7920((s32)p, &buf, 1, 0x20);
    }
    obj->unk8 = 0xA;
    for (i = 0; i < 2; i++) {
        p = obj->unk94[i];
        if (p != NULL) {
            func_01EA76E8(((Elem94 *)p)->unk1C);
        }
    }
    obj->unk8 = 1;
}
