/* SIZE ours 348 / disc 340.
 * The request and cache-range setup keep an additional saved register and schedule the global stores differently.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_001582A8 nonmatching/core/func_001582A8.c --diff
 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
} Request;
typedef void (*Callback)(u32, u64);

extern s32 func_0011D5D8(const char *, ...);
extern void func_00127438(void *, void *);
extern s32 func_00159488(s32);
extern s32 func_0012A918(void *);
extern s32 func_00157F98(void);
extern void func_00126E20(s32);
extern s32 func_0012A718(void *, s32, s32, void *, s32, void *, s32, void *, u64);

extern char D_001A4878[], D_001A48A8[], D_001A47F0[];
extern u8 D_1C1FC0[];
extern Request D_1C2000[];
extern u32 D_0021D9C0[], D_0021D9C4[];
extern u64 D_0021DD00[];
s32 D_0021DCF0 = 0;
s32 D_0021DCB0 = 0;
s32 D_0021DD20 = 0;
u32 D_21D9C0 = 0;
Callback D_0021DCF8 = 0;

void func_001582A8(s32 first, s32 second, Callback callback, u64 context)
{
    D_0021DCB0 = 0;
    if (D_0021DCF0) {
        if (!D_0021DD20)
            func_0011D5D8(D_001A4878);
        return;
    }
    if (func_00159488(1) == 1) {
        if (!D_0021DD20)
            func_0011D5D8(D_001A48A8);
        return;
    }

    D_21D9C0 = 0xFFFFFFFF;
    func_00127438(D_0021D9C0, D_0021D9C4);
    D_0021DCF8 = callback;
    D_1C2000[0].f0 = first;
    D_1C2000[0].f4 = second;
    D_0021DD00[0] = context;
    while (func_0012A918(D_1C1FC0)) {
        if (!D_0021DD20)
            func_0011D5D8(D_001A47F0);
        func_00157F98();
        func_00126E20(0);
    }
    D_0021DCF0 = 1;
    func_0012A718(D_1C1FC0, 3, 1, D_1C2000, 8, D_0021D9C0, 4, 0, 0);
}
