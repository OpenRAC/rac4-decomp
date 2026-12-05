#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 (*fC)(void *);
} ActionCallback;

extern ActionCallback *func_L00_005DEBD0(s32, s32, s32);
extern u8 *D_222694;
extern s32 D_2226E0;
extern u16 *D_288A20[];

s32 func_L08_00670E70(s32 arg0, s32 *arg1) {
    s32 result = -1;
    s32 count;
    s32 total;
    u16 *p;
    u8 *obj;
    ActionCallback *cb;

    if (arg0 != -1) {
        count = 0;
        total = 0;
        p = D_288A20[arg0];
        if ((arg0 & 0xFF) != 0xFF && D_2226E0 >= arg0 && p != 0) {
            do {
                obj = D_222694 + ((*p & 0x7FFF) << 8);
                if (obj == 0) break;
                cb = func_L00_005DEBD0(*(s16 *)(obj + 0xBC), 0xC, 0x28);
                if (cb != 0) {
                    total++;
                    if (cb->fC(obj) == 0) count++;
                }
                p++;
                if ((arg0 & 0xFF) == 0xFF) break;
                if (D_2226E0 < arg0) break;
                if (p == 0) break;
            } while (*(s16 *)(p - 1) >= 0 || p == D_288A20[arg0]);
        }
        if (arg1 != 0) *arg1 = total;
        result = count;
    }
    return result;
}
