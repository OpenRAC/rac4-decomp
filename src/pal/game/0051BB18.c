#include "common.h"

typedef struct {
    s32 f0;
    s32 value;
    s32 limit;
    u32 fC;
    f32 f10[4];
} __attribute__((packed, aligned(4))) WeaponStatSlot;
const WeaponStatSlot *func_00548D68(s32 kind, s32 level);

extern s32 func_0045D950(s16 a, s16 b, s32 c);
extern s32 func_00472560(s32 a0);
extern void func_00496CB0(s32 a0, s32 a1);
extern s32 func_00512748(u8 *);
extern s16 func_00547D58(s32 arg0, s32 arg1);
extern void func_00548040(u8 *a0, s32 a1, s32 a2);
extern s32 func_00548078(u8 *a0, s32 a1);
extern s32 func_005481A8(void *inventory, s32 slot, s32 amount);
extern void *func_00548D28(s32 arg0, s32 arg1);
extern s32 func_00548DD8(s32, s32);
extern void func_0054A9C0(s32 a0, s32 a1, s32 a2);
extern s32 D_0021DE98;
extern s32 D_0021E078;
extern s32 D_0021EE54;
extern s32 D_0021EE58;
extern u8 D_001F1480[];
extern s32 D_3367B8[];
extern u8 D_354630[];

// Applies a hit or effect to the hero at arg0 from the record arg1, scoring it into the two tables at D_354630.
void func_0051BB18(u8 *arg0, u8 *arg1) {
    void *var_s5;
    const WeaponStatSlot *var_s4;
    void *var_s6;
    void *p;
    u8 *temp_a1;
    u8 *base;
    u16 *temp_v0_5;
    u16 *temp_v0_6;
    u8 *tbl2;
    s32 off;
    s32 temp_v0;
    s32 temp_v0_4;
    s32 temp_v1_2;
    s32 temp_v1_3;
    s32 temp_s0;
    s32 temp_a0_2;
    s32 var_s1;
    s32 var_a2;
    s32 var_v1;
    s32 temp_hi;
    s32 temp_v1;
    s32 idx;
    WeaponStatSlot tmp;

    if (D_0021EE54 == 1) {
        if (arg1 != NULL) {
            s32 temp_a0 = (s8) arg1[3];
            var_s6 = NULL;
            if (temp_a0 > 0) {
                var_s6 = func_00548D28(temp_a0, 0);
            }
            temp_v0 = func_00547D58(*(s32 *) (arg0 + 0x26E4), (s8) arg1[3]);
            temp_a0_2 = (s8) arg1[3];
            if (temp_a0_2 > 0) {
                var_s4 = func_00548D68(temp_a0_2, temp_v0);
            } else {
                var_s4 = NULL;
            }
            temp_v1 = (s8) arg1[2];
            var_s5 = NULL;
            if (temp_v1 >= 0) {
                var_s5 = (void *) D_3367B8[temp_v1];
            }
            if ((var_s5 != NULL) && (*(s32 *) ((u8 *) var_s5 + 0x2F14) != *(s32 *) (arg0 + 0x2F14))) {
                if (*(s32 *) (arg1 + 0xC) & 8) {
                    var_s1 = *(s8 *) ((u8 *) D_0021E078 + 0x45);
                    p = D_0021E078;
                } else if (*(s32 *) (arg1 + 0xC) & 2) {
                    var_s1 = *(s8 *) ((u8 *) D_0021E078 + 0x48);
                    p = D_0021E078;
                } else if (*(s32 *) (arg1 + 0xC) & 0x10) {
                    var_s1 = *(s8 *) ((u8 *) D_0021E078 + 0x47);
                    p = D_0021E078;
                } else if (*(s32 *) (arg1 + 0xC) & 4) {
                    var_s1 = *(s8 *) ((u8 *) D_0021E078 + 0x49);
                    p = D_0021E078;
                } else {
                    if (*(s32 *) (arg1 + 0xC) & 1) {
                        var_s1 = *(s8 *) ((u8 *) D_0021E078 + 0x46);
                    } else {
                        var_s1 = *(s8 *) ((u8 *) D_0021E078 + 0x44);
                    }
                    p = D_0021E078;
                }
                if ((*(s32 *) (arg1 + 0xC) & 0x20) && (temp_v0_4 = *(s8 *) ((u8 *) p + 0x4A)) != 0) {
                    temp_v1_2 = *(s32 *) (arg0 + 0x2F20);
                    var_s1 *= temp_v0_4;
                    if (temp_v1_2 != 0) {
                        *(s32 *) (arg0 + 0x2F20) = 0;
                        var_s1 += (temp_v1_2 * temp_v0_4) - temp_v1_2;
                    }
                } else {
                    *(s32 *) (arg0 + 0x2F20) = var_s1;
                }
                idx = func_00512748(arg0);
                base = D_354630;
                temp_a1 = base + 0x56C;
                temp_v0_5 = (u16 *) (temp_a1 + idx * 2);
                *temp_v0_5 += var_s1;
                off = func_00512748(arg0) * 2;
                tbl2 = base + 0x580;
                temp_v0_6 = (u16 *) (tbl2 + off);
                *temp_v0_6 += var_s1;
            }
            *(u16 *) (arg0 + 0x406) = 0xFA;
            if ((var_s6 != NULL) && (temp_v1_3 = (s8) arg1[3], temp_v1_3 != -1)) {
                if ((temp_v1_3 != 1) && (var_s4 != NULL) && (var_s4->f0 == 0) && (*(u8 *) ((u8 *) D_0021E078 + 0x32) == 0) && (*(s32 *) (arg0 + 0x25CC) != 0x99)) {
                    var_v1 = 1;
                    if (var_s5 != NULL) {
                        s32 t = 1;
                        if (*(s32 *) ((u8 *) var_s5 + 0x2F14) == func_00512748(arg0)) {
                            t = 0;
                        }
                        var_v1 = t;
                    }
                    if (var_v1 != 0) {
                        temp_s0 = (s8) arg1[3];
                        if ((temp_s0 > 0) && ((temp_s0 < 0x14) || (temp_s0 == 0xC8)) && (func_00548DD8(*(s32 *) (arg0 + 0x26E4), temp_s0) == 0)) {
                            func_005481A8(*(void **) (arg0 + 0x26E4), temp_s0, 1);
                            if ((*(u8 *) (arg0 + 0x266D) != 0) && (D_0021EE54 == 0) && (D_0021EE58 == 0)) {
                                u8 *g1;
                                s32 bit1;
                                temp_hi = (D_0021DE98 - 1) % 20;
                                bit1 = 1 << temp_hi;
                                g1 = D_001F1480;
                                if (!(*(s32 *) (g1 + 0x4A9C) & bit1) && !(*(s32 *) (g1 + 0x25A0) & bit1)) {
                                    u8 *g2;
                                    s32 bit2;
                                    if (func_00472560(0x64) < 0x32) {
                                        func_0045D950(0x2F56, 0x637, 2);
                                    } else {
                                        func_0045D950(0x29AB, 0x322, 2);
                                    }
                                    bit2 = 1 << ((D_0021DE98 - 1) % 20);
                                    g2 = D_001F1480;
                                    *(s32 *) (g2 + 0x4A9C) |= bit2;
                                    *(s32 *) (g2 + 0x25A0) |= bit2;
                                }
                            }
                            tmp = *func_00548D68(temp_s0, func_00547D58(*(s32 *) (arg0 + 0x26E4), temp_s0));
                            if (func_00548078(*(u8 **) (arg0 + 0x26E4), temp_s0) == tmp.limit) {
                                var_a2 = 0;
                                if (*(s32 *) (arg0 + 0x2318) == temp_s0) {
                                    var_a2 = *(s32 *) (arg0 + 0x22F0);
                                }
                                func_0054A9C0(*(s32 *) (arg0 + 0x26E4), temp_s0, var_a2);
                                func_00548040(*(u8 **) (arg0 + 0x26E4), temp_s0, tmp.limit);
                                if (*(u8 *) (arg0 + 0x266D) != 0) {
                                    func_00496CB0(((s32 (*)(u8 *)) (*(void **) (*(u8 **) (arg0 + 0x14) + 0x4C)))(arg0), 0x2330);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
