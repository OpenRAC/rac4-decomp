#include "common.h"

extern s32 D_0021DE3C;
extern s32 D_0021DE40;
extern u8 *D_00222E14;

extern void func_L01_003D0D58(u8 *);
extern s32 func_L00_005A1078(void);
extern s32 func_00453CE8(void *);
extern s32 func_L01_005706F8(s32);
extern s32 func_L01_0056C038(void *, void *);
extern void func_L01_003D0A30(u8 *, s32 *, s32 *);
extern s32 func_L01_003D0EC8(u8 *, s32, s32);
extern void func_00474368(u8 *, s32, s32);
extern void func_0047D970(u8 *, s32);

static inline s32 once(u8 *moby) {
    if ((moby[0xBE] ^ 1) & 1) {
        moby[0xBE] |= 1;
        return 1;
    }
    return 0;
}

void func_L01_003D0660(u8 *moby) {
    u8 *vars;
    s32 ok;
    u8 low;
    u8 hit;
    u8 x94;
    s32 flag;
    s32 t;
    s32 pos[2];

    vars = *(u8 **)(moby + 0xAC);
    switch (moby[0x20]) {
    case 0:
        func_L01_003D0D58(moby);
        func_00474368(moby, 1, -1);
        break;
    case 1:
        if (func_L00_005A1078() != 0) {
            return;
        }
        if (D_0021DE3C == 2) {
            return;
        }
        if (*(s32 *)(vars + 0x80) != -1) {
            func_00453CE8(vars + 0x80);
        }
        if ((D_0021DE40 & 0xF) != (((s32)moby >> 8) & 0xF)) {
            return;
        }
        if (once(moby) && moby[0x68] != 2) {
            *(s32 *)(vars + 0x80) = (f32)*(s32 *)(vars + 0x74) * 50.0f;
        }
        ok = 0;
        if (*(s32 *)(vars + 0x70) == -1 || func_L01_005706F8(*(s32 *)(vars + 0x70)) != 0) {
            ok = 1;
        }
        low = 0;
        if (ok) {
            low = (u32)(*(s32 *)(vars + 0x80) + 1) < 2;
        }
        hit = 0;
        t = moby[0xBE] & 4;
        flag = t != 0;
        if (func_L01_0056C038(vars, 0) != 0) {
            hit = low;
            x94 = vars[0x94];
        } else {
            x94 = vars[0x94];
        }
        if (x94 != 0) {
            if (!flag) {
                return;
            }
            if (!hit) {
                return;
            }
        } else {
            if (flag) {
                goto go;
            }
            if (!hit) {
                return;
            }
        }
    go:
        func_L01_003D0A30(moby, &pos[0], &pos[1]);
        if (pos[0] == -1) {
            return;
        }
        if (func_L01_003D0EC8(moby, pos[0], pos[1]) == 0) {
            return;
        }
        if (*(s32 *)(vars + 0x78) != -1) {
            s32 n = vars[0x93];
            if ((u8)n >= 2) {
                if ((u8)n != 0xFF) {
                    vars[0x93] = n - 1;
                }
                func_00474368(moby, 2, -1);
                break;
            }
        }
        func_00474368(moby, 3, -1);
        break;
    case 2:
        if (once(moby)) {
            *(s32 *)(vars + 0x80) = (f32)*(s32 *)(vars + 0x78) * 50.0f;
        }
        if (func_00453CE8(vars + 0x78) != 0) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 3:
        if (once(moby) && *(s32 *)(vars + 0x7C) >= 0) {
            func_0047D970(D_00222E14 + (*(s32 *)(vars + 0x7C) << 8), 0);
        }
        *(u16 *)(moby + 0x34) |= 2;
        break;
    }
}
