#include "common.h"

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[4];
    u8 unk10;
    u8 pad11[0xB];
    void *unk1C;
} Temp;

typedef struct {
    u8 pad0[0x34];
    u16 unk34;
    u16 unk36;
    u8 pad38[0x35];
    u8 unk6D;
    s16 unk6E;
    u8 pad70[4];
    u16 unk74;
} Obj;

extern s32 D_0021EDD4;
extern void func_004E1AE8(s32);
extern s32 func_004E1F90(s32, s32, void *);
extern s32 func_00510CA8(void);
extern char *func_00453EB0(int);

void func_0046BF30(Obj *arg0) {
    s32 s2;
    s32 s1;
    Temp *temp;

    s2 = 0;
    if (D_0021EDD4 != 1 || func_00510CA8() == 0) {
        if (arg0->unk34 & 0x40) {
            s2 = 1;
        } else {
            s2 = 0;
        }
    }
    s1 = 0;
    temp = (Temp *)func_00453EB0(arg0->unk6E);
    if (temp != 0 && arg0 == temp->unk1C && temp->unk10 != 0) {
        s1 = 1;
    }
    if (s1 != 0) {
        temp = (Temp *)func_00453EB0(arg0->unk6E);
        if (temp->unk1C != arg0) {
            arg0->unk6E = -1;
        } else if (temp->unkA != arg0->unk6D || s2 != 0 || (arg0->unk74 & 0x8000)) {
            func_004E1AE8(arg0->unk6E);
            arg0->unk6E = -1;
        }
    } else {
        if (arg0->unk6D != 0xFF && s2 == 0 && !(arg0->unk74 & 0x8000) && !(arg0->unk36 & 4)) {
            arg0->unk6E = func_004E1F90(arg0->unk6D, 4, arg0);
        }
    }
}
