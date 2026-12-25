#include "common.h"

typedef struct Type2 {
    char _p0[0x4];
    s32 count;
    char _p8[0x60 - 0x8];
    s32 wanted_event;
    char _p64[0x68 - 0x64];
    s32 wanted_class;
} Type2;

typedef struct Type1 {
    char _p0[0x20];
    u8 state;
    char _p21[0xAC - 0x21];
    Type2 *vars;
    char _pB0[0xBC - 0xB0];
    s16 class_id;
} Type1;

extern s32 func_L00_005C8CF0(s32);
extern s32 func_L01_00497878(Type1 *arg0);

/* For a class 0x2682 objective tracker, adds one when the event number equals the one it waits
   for and the class derived from the third argument matches (-1 accepts any). */
void func_L01_00498CC8(Type1 *tracker, s32 event, s32 arg2) {
    Type2 *vars;
    s32 ok;

    if (tracker->class_id == 0x2682) {
        vars = tracker->vars;
        if (tracker->state == 0) {
            func_L01_00497878(tracker);
        }
        if (vars->wanted_event != 0) {
            ok = 1;
            if (vars->wanted_class != -1) {
                if (vars->wanted_class != func_L00_005C8CF0(arg2)) {
                    ok = 0;
                }
            }
            if (vars->wanted_event != event) {
                ok = 0;
            }
            if (ok) {
                vars->count++;
            }
        }
    }
}
