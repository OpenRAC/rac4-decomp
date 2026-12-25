#include "common.h"
#include "names/core.h"

extern s32 voice_headset_is_open(void);
extern s32 func_00161690(s32 arg0, s32 arg1);
extern s32 func_00162908(s32 arg0);
extern s32 func_001630D8(s32 arg0, void *arg1);
extern s32 func_00163218(void);
extern s32 D_00172168[];
extern s32 D_2120D0[];
extern s32 D_212710[];
extern s32 D_212738[];

typedef struct {
    s32 f0;
    s32 f4;
    u8 *f8;
    u32 fC;
    u32 f10;
} Type1;

// Dispatches a data transfer request to either the slot-based channel processor or func_00161690.
void func_001623A8(Type1 *arg0) {
    s32 ok;
    s32 id;
    s32 slot;
    s32 tmp;
    s32 i;
    u32 off;
    u8 *buf;

    if (voice_headset_is_open() == 0) {
        arg0->f10 = arg0->fC;
        return;
    }
    ok = 1;
    id = arg0->f4;
    if (D_00172168[0] == 0) {
        id = func_00162908(id);
    }
    if (id == -1 || arg0 == 0 || arg0->fC == 0) {
        return;
    }
    if (arg0->f0 == ok) {
        off = 0;
        slot = -1;
        buf = arg0->f8;
        if (D_212738[id] != 0) {
            arg0->f10 = arg0->fC;
            return;
        }
        if (D_212710[id] != -1) {
            slot = D_212710[id];
        } else {
            tmp = func_00163218();
            if (tmp != -1) {
                for (i = 0; i < 10; i++) {
                    if (D_212710[i] == tmp) {
                        D_212710[i] = -1;
                    }
                }
                D_212710[id] = tmp;
                slot = tmp;
            } else {
                arg0->f10 = arg0->fC;
                return;
            }
        }
        for (; off < arg0->fC; off += 8) {
            func_001630D8(slot, buf + off);
        }
        arg0->f10 = off;
    } else {
        D_2120D0[1] = ok;
        arg0->f10 = func_00161690((s32)arg0->f8, arg0->fC);
        D_2120D0[3] = id;
    }
}
