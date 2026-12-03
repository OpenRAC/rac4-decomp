#include "common.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
    s32 f4;
} Type1;

typedef struct {
    u8 pad0[0x2C];
    Type1 *f2C;
} Type2;

typedef struct {
    u8 pad0[0x218];
    s32 f218;
} Type3;

extern void func_L00_006FF428(u8 *table, s32 arg1);
extern void func_L00_006FF458(u8 *arg0, s32 arg1);
extern void func_L00_00700650(s32 arg0);
extern void func_L00_007023C8(s32 arg0);
extern u8 D_172160[];

// Checks the record of the struct at +0x26E4 against the counter at D_172160+0x218, dispatches on its byte at +3, then calls func_L00_00700650 when the check passes.
void func_L41_00613E10(u8 *arg0) {
    Type2 *p;
    Type1 *rec;
    s32 result;
    s32 b;

    func_L00_007023C8(*(s32 *)(arg0 + 0x26E4));
    p = *(Type2 **)(arg0 + 0x26E4);
    rec = p->f2C;
    b = arg0[0x2F10];
    if (rec != 0) {
        if (((Type3 *)D_172160)->f218 >= rec->f4 && b == rec->f1) {
            switch (rec->f3) {
            case 1:
                func_L00_006FF428((u8 *)p, b);
                result = 1;
                break;
            case 2:
                func_L00_006FF458((u8 *)p, b);
                result = 1;
                break;
            default:
                result = ((Type3 *)D_172160)->f218 > rec->f4 + 0x4B0;
                break;
            }
            if (result != 0) {
                func_L00_00700650(*(s32 *)(arg0 + 0x26E4));
            }
        }
    }
}
