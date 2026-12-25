#include "common.h"
#include "names/levels.h"

extern s32 func_L00_00709980(void);
extern void func_L00_007099A0(s32 arg0);
extern s32 func_L00_007099F0(void);
extern void *mp_message_type_get(u32 arg0);
extern void func_007099C8(s32 arg0);
extern void func_00709A20(void);

typedef struct {
    s32 w[0x67];
    s32 f19C;
} Rec;

/* Calls the handler of the message type and, when it returns 0 or 1, copies the record into a
   free slot of the matching list, making room first if none is free. */
void mp_message_dispatch(s32 *record) {
    void *e;
    s32 r;

    e = mp_message_type_get(*record);
    if (e != 0) {
        r = (*(s32 (**)(s32, s32 *, s32))((u8 *)e + 8))(0, record, *(s32 *)((u8 *)e + 0xC));
        if (r == 0) {
            Rec *a = (Rec *)func_L00_00709980();
            if (a == 0) {
                func_L00_007099F0();
                a = (Rec *)func_L00_00709980();
            }
            if (a != 0) {
                *a = *(Rec *)record;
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
                *b = *(Rec *)record;
                b->f19C = 0;
            }
            func_007099C8((s32)b);
        }
    }
}
