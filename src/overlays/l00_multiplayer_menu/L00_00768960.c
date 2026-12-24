#include "common.h"

typedef struct {
    u16 x0;
    u8 pad2[0x13];
    char x15[0x13];
    s32 x28;
    char x2C[0xC8];
} Req;

extern void func_0011A9EC(void *, void *);
extern void func_L00_005C1758(char *, char *, s32);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A050(void);
extern void func_0015B548(s32 val);
extern s32 func_0015B558(void);
extern s32 func_01ED4F98(void *, void *, s32);
extern s32 func_L00_00774650(u8 *, s32);
extern s32 func_L00_0076B4E8(u8 *, s32, s32);
extern u16 D_002217E0[];
extern u8 *D_002233A4;
extern s32 D_00172160[];
extern u8 D_0015D010[];

// Sends a request holding an id, the player name and 0xC8 bytes of data, waits for the reply and returns 1 on success.
s32 func_L00_00768960(u8 *arg0, s32 arg1, char *arg2) {
    Req buf;
    s32 r;
    u8 *obj = D_002233A4;
    void *name = *(void **)(obj + 0x64);
    s32 v;

    buf.x0 = D_002217E0[0];
    func_0011A9EC(buf.x15, name);
    buf.x28 = arg1;
    func_L00_005C1758(buf.x2C, arg2, 0xC8);
    arg0[0x90] = 1;
    obj[0] = 1;
    *(s32 *)(obj + 8) = (s32)func_0012FEB0(func_0012E370(), 0x24000);
    func_0015B548(func_01ED4F98(&buf, D_0015D010, 0));
    r = 1;
    while (arg0[0x90] != 0) {
        if (func_0015B558() != 0 || D_00172160[0xB1] != 0) {
            *(s32 *)(obj + 0x10) = 0x20;
            if (*(s32 *)(obj + 0x14) == 0) {
                *(s32 *)(obj + 0x14) = 0x20;
            }
            r = 0;
            break;
        }
        obj[0x1C] = 1;
        func_0015A050();
        obj[0x1C] = 0;
        if (func_L00_00774650(obj, 1) == 0) {
            r = 0;
            break;
        }
    }
    obj[0] = 0;
    arg0[0x90] = 0;
    if (r != 0) {
        v = *(s32 *)(arg0 + 0x94);
        if (v == -0x3DE) {
            v = 0x23;
        } else if (v != 0) {
            v = 0x20;
        } else {
            goto skip;
        }
        *(s32 *)(obj + 0x10) = v;
        if (*(s32 *)(obj + 0x14) == 0) {
            *(s32 *)(obj + 0x14) = v;
        }
        r = 0;
    skip:
        if (r != 0 && arg0[0x4F8] != 0 && arg0[0x500] == 0) {
            r = func_L00_0076B4E8(arg0, arg0[0x4F0], *(s32 *)(arg0 + 0x4F4));
        }
    }
    return r;
}
