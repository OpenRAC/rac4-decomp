#include "common.h"

extern s32 func_00497458(s32 playerIndex, u32 previousState);
extern u8 func_00498100(s32 arg0);
extern s32 func_0053F550(void *object);

/* Returns 1 when the hero's lock, health and state checks all pass and it has no vehicle, else
   0. */
s64 func_004A7A70(u8 *hero) {
    s64 r;
    s32 v;
    s32 state;

    if (*(s32 *)(hero + 0x2EE0) != 0)
        return 0;
    r = 0;
    if (func_00497458(*(u8 *)(hero + 0x2FEA), 1) != 0) {
        if (func_00498100(*(u8 *)(hero + 0x2FEA)) == 0) {
            if (!(*(f32 *)(hero + 0x2E20) <= 0.0f)) {
                state = *(s32 *)(hero + 0x25CC);
                if (state == 0x39 || state == 0x68 || state == 0x6A || state == 0x76 ||
                    state == 0x7A || state == 0x7B || state == 0x7E || state == 0x7F ||
                    state == 0x94)
                    goto done;
                if (state == 0x99)
                    goto done;
                if (func_0053F550(hero) != 0)
                    goto done;
                v = !*(u32 *)(hero + 0x2EF4); r = v;
            }
        }
    }
done:
    return r;
}
