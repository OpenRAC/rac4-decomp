/* cflags: @divpad -Wa,-mips4 */
#include "common.h"
#include "pal/profile_001721E0.h"
extern Type4 D_00172160;

typedef struct {
    s32 start;
    s32 end;
    s32 item;
    f32 acc;
} Slot005482D8;

extern u8 *D_003367B8[10];
extern Slot005482D8 D_00355180[];
extern s32 func_0053F550(void *);
extern void func_005128B0(void *, f32);
extern s32 func_00547E30(void *inventory, s32 item);
extern void func_00547F58(void *inventory, s32 item, s32 n);

void func_00546D90(s32 i) {
    u8 *pl = D_003367B8[i];
    s32 item;
    s32 n;
    s32 k;
    f32 f;
    f32 a;
    f32 b;

    if (pl == NULL || pl[0x266D] == 0) {
        return;
    }
    item = *(s32 *)(pl + 0x2318);
    a = (f32)(s32)(D_00172160.region20.words.f218 - D_00355180[i].start) / 1000.0f;
    b = (f32)(D_00355180[i].end - D_00355180[i].start) / 1000.0f;
    n = (s32)a - (s32)b;
    if (item != D_00355180[i].item) {
        D_00355180[i].item = item;
        D_00355180[i].acc = 0;
    }
    if (n <= 0) {
        return;
    }
    if (*(f32 *)(pl + 0x2E20) <= 0.0f) {
        return;
    }
    {
        s32 t = *(s32 *)(pl + 0x25CC);
        if (t == 0x39 || t == 0x68 || t == 0x6A || t == 0x76 || t == 0x7A || t == 0x7B || t == 0x7E
            || t == 0x7F || t == 0x94 || t == 0x99) {
            return;
        }
    }
    if (func_0053F550(pl) != 0) {
        return;
    }
    f = n;
    func_005128B0(pl, f + f);
    D_00355180[i].acc += func_00547E30(*(void **)(pl + 0x26E4), item) * 0.05f * f;
    k = D_00355180[i].acc;
    if (k != 0) {
        func_00547F58(*(void **)(pl + 0x26E4), item, k);
        D_00355180[i].acc -= k;
    }
}
