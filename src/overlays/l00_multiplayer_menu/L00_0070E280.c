#include "common.h"

typedef struct {
    s32 f0;
    u8 pad4[0x28];
} Type1;

typedef struct {
    u8 pad0[8];
    s32 f8;
} Type2;

extern void func_L00_007106C0(void);
extern void func_L00_0070E978(s32 arg0);
extern s32 func_L00_0070E748(s32 arg0, u32 arg1, u32 arg2, s32 arg3, const char *arg4);

extern Type1 D_003B1738[];
extern s32 D_002233A4;
extern char D_002233B8;
s32 D_00220B18 = 0;
u32 D_00220B20 = 0;
u32 D_00220B24 = 0;
u8 D_00220B28 = 0;

static __inline__ u8 func_L00_0070E280_equal(s32 arg0, s32 arg1)
{
    u8 result;

    return result = arg0 != -1 && arg0 == arg1;
}

// Dispatches the saved reply for status 2 when the request ID matches a slot.
s32 func_L00_0070E280(s32 arg0, Type2 *arg1)
{
    s32 result = 1;
    s32 ok;
    s32 id;
    s32 cur;
    u8 same;
    s32 i;
    s32 want;
    s64 found;
    s64 key;

    func_L00_007106C0();
    if (arg0 == 2) {
        id = D_003B1738[0].f0;
        ok = 0;
        if (id != -1) {
            ok = result;
        }
        if (ok != 0) {
            cur = **(s32 **)((u8 *)D_002233A4 + 0x34);
            same = func_L00_0070E280_equal(cur, id);
            if (same != 0) {
                want = arg1->f8;
                key = want;
                i = 0;
                do {
                    found = D_003B1738[i].f0 == key;
                    i++;
                } while (i < 5 && found == 0);
                if (found != 0) {
                    if (D_00220B18 == 1) {
                        func_L00_0070E978(want);
                    } else if (D_00220B18 == 2) {
                        func_L00_0070E748(arg1->f8, D_00220B20, D_00220B24, D_00220B28, &D_002233B8);
                    }
                }
            }
        }
        result = 2;
    }
    return result;
}
