#include "common.h"

extern s32 func_L00_00709980(void);
extern void func_L00_007099A0(s32 arg0);
extern s32 func_L00_007099F0(void);
extern void *func_L00_00709A50(u32 arg0);
extern void func_007099C8(s32 arg0);
extern void func_00709A20(void);

typedef struct {
    s32 w[0x67];
    s32 f19C;
} Rec;

/* Copies the 0x1A0-byte record at arg0 into a new slot; the callback's result picks the handler. */
void func_L00_00709C18(s32 *arg0) {
    void *e;
    s32 r;

    e = func_L00_00709A50(*arg0);
    if (e != 0) {
        r = (*(s32 (**)(s32, s32 *, s32))((u8 *)e + 8))(0, arg0, *(s32 *)((u8 *)e + 0xC));
        if (r == 0) {
            Rec *a = (Rec *)func_L00_00709980();
            if (a == 0) {
                func_L00_007099F0();
                a = (Rec *)func_L00_00709980();
            }
            if (a != 0) {
                *a = *(Rec *)arg0;
                a->f19C = 0;
            }
            func_L00_007099A0((s32)a);
        } else if (r == 1) {
            Rec *b = (Rec *)func_L00_00709980();
            if (b == 0) {
                func_00709A20();
                b = (Rec *)func_L00_00709980();
            }
            if (b != 0) {
                *b = *(Rec *)arg0;
                b->f19C = 0;
            }
            func_007099C8((s32)b);
        }
    }
}
