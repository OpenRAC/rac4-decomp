#include "common.h"

#define TIMER0_COUNT (*(volatile u32 *)0x10000800)

extern s32 D_0021E6A8, D_0021E6AC, D_0021E730, D_0021E6B4, D_002222C4, D_0021E69C;
extern s32 D_0021DDB4, D_0021DDA0, D_00222188, D_0022218C, D_00222E14, D_00222DE8;
extern s32 *D_0021DDA4;
extern u64 D_0021DA00;
extern f32 D_00222190, D_00222194, D_00222198, D_0022219C;
extern s32 D_00222E50[];
extern void (*D_002221E8[])(void);
extern void (*D_002221F8[])(void);
extern u8 D_00172160[];
typedef struct {
    u8 f0[0x11];
    u8 f11;
} FileLoad;
extern FileLoad D_001711A8;
extern u8 D_001170D0[];
extern s32 D_00171D38[];
typedef struct {
    s32 f0[6];
    s32 f18;
} Session;
extern Session D_00346950;
s32 D_0021E1F0 = 5;

extern s32 func_00138D70(s32);
extern s32 func_00157F98(void);
extern void func_0015BBF8(void);
extern void func_00162720(void);
extern void func_0043D4C0(void);
extern void func_00449BF8(s32, s32, s32, s32);
extern void func_00454338(void);
extern void func_00459430(void);
extern void func_004596E0(void);
extern void func_004597B8(s32);
extern void func_00464B60(void);
extern void func_00466310(void);
extern void func_0046F998(void);
extern void func_0047EFA8(void);
extern void func_004E5590(void);
extern void func_004E7450(u8 *);
extern void func_004E7638(void);
extern void func_004E7688(void);
extern void func_004E7708(void);
extern void func_004E7830(s32);
extern void func_L00_005940A0(void);
extern void func_L00_00595720(void);
extern void func_L00_00595E28(void);
extern void func_L00_00595E48(void);
extern void func_L00_00595E68(void);
extern void func_L00_00595E88(void);
extern void func_L00_00595EA8(s32, s32 *);
extern void func_L00_00595F48(s32, s32, s32, s32);
extern void func_L00_00596268(void);
extern void func_L00_0059F8D0(s32);
extern void func_L00_005B2BD0(void);
extern void func_L00_005E0ED0(void);
extern void func_L00_005E1890(void);
extern void func_L00_005F5028(void);
extern void func_L00_0061E1B0(void);
extern void func_L00_00696418(void);

/* Whether a file load asks to leave the loop. */
static __inline__ s32 load_leaves(FileLoad *load) {
    return load->f11;
}

/* Whether the session asks to leave the loop. */
static __inline__ s32 session_leaves(Session *session) {
    return session->f18;
}

/* The split-screen main loop: runs while there is more than one view and nothing asks to leave it.
   Each frame draws the views in the order func_L00_00595EA8 gives, then paces the frame against the
   hardware timer. */
void func_L00_005962F8(void) {
    s32 order[8];
    s32 count;

    func_004E5590();
    if (D_0021E6A8 == 1) {
        D_00222E14 = 0x8000;
        D_00222E50[0] = D_00222DE8;
        D_00222E50[1] = D_00222DE8 + 0x80000;
    } else {
        D_00222E14 = 0x8000;
        D_00222E50[0] = D_00222DE8;
        D_00222E50[1] = D_00222DE8 + 0x80000;
    }
    D_002221E8[0] = func_L00_00595E28;
    D_002221E8[1] = func_L00_00595E48;
    D_002221E8[2] = func_L00_00595E68;
    D_002221E8[3] = func_L00_00595E88;
    D_002221F8[0] = 0;
    D_002221F8[1] = 0;
    D_002221F8[2] = 0;
    D_002221F8[3] = 0;
    func_004E7830(1);
    func_004E7638();
    while (D_0021DDB4 == 0 && D_0021E6A8 != 0 && D_0021E6AC == -1) {
        D_0021DA00 += TIMER0_COUNT;
        TIMER0_COUNT = 0;
        D_0021DDA0 = 1;
        func_00157F98();
        func_L00_005B2BD0();
        D_00222188 = 0xFF;
        switch (D_0021E6A8) {
        case 1:
            func_L00_00595EA8(2, &order[0]);
            func_L00_00595F48(order[0], order[0] + 1, 1, 0);
            func_00454338();
            func_L00_00595F48(order[1], order[1] + 1, 0, 1);
            break;
        case 2:
            func_L00_00595EA8(3, &order[4]);
            func_L00_00595F48(order[4], order[4] + 3, 1, 0);
            func_00454338();
            func_L00_00595F48(order[5], order[5] + 3, 0, 0);
            func_00454338();
            func_L00_00595F48(order[6], order[6] + 3, 0, 1);
            break;
        case 3:
        default:
            func_L00_00595EA8(4, &order[0]);
            func_L00_00595F48(order[0], order[0] + 6, 1, 0);
            func_00454338();
            func_L00_00595F48(order[1], order[1] + 6, 0, 0);
            func_00454338();
            func_L00_00595F48(order[2], order[2] + 6, 0, 0);
            func_00454338();
            func_L00_00595F48(order[3], order[3] + 6, 0, 1);
            break;
        }
        func_L00_0059F8D0(0);
        func_L00_005940A0();
        if (D_0021E1F0 != 0) {
            func_00449BF8(0, 0, 0, 0x80);
            D_0021E1F0--;
            D_00222190 = D_00222194 = D_00222198 = D_0022219C = 1.0f;
        }
        func_004E7830(1);
        func_004E7708();
        func_004E7688();
        func_004E7450(D_001170D0);
        func_L00_005F5028();
        D_0021E730 = 1;
        func_L00_00596268();
        func_L00_0059F8D0(0);
        {
            s32 limit = 0x251C;
            s32 pal = D_00171D38[0];

            count = TIMER0_COUNT;
            if (pal != 0) {
                limit = 0x2D00;
            }
            if (count < limit) {
                func_00138D70(0);
            }
        }
        if (*D_0021DDA4 >= 3) {
            D_0021E730 = 0;
        }
        D_00172160[0x1680] = 1;
        func_00162720();
        func_0015BBF8();
        func_L00_00596268();
        D_00172160[0x1680] = 0;
        if (*D_0021DDA4 >= 2) {
            func_0043D4C0();
        }
        {
            s32 limit = 0x4B00;
            s32 pal = D_00171D38[0];

            count = TIMER0_COUNT;
            if (pal != 0) {
                limit = 0x5A00;
            }
            if (limit < count) {
                D_0021DDA0 = 2;
                func_L00_0059F8D0(0);
                func_L00_00596268();
                if (*D_0021DDA4 >= 2) {
                    func_0043D4C0();
                }
            }
        }
        if (D_0021E6B4 == 0) {
            func_00466310();
            func_00464B60();
            func_L00_0061E1B0();
        }
        D_002222C4++;
        func_0047EFA8();
        func_L00_00595720();
        func_0046F998();
        func_L00_005E0ED0();
        func_L00_005E1890();
        func_004596E0();
        func_004597B8(1);
        func_00459430();
        func_004E7830(1);
        func_00138D70(0);
        D_0022218C++;
        func_004E7708();
        func_004E7688();
        func_L00_00696418();
        if (load_leaves(&D_001711A8) != 0 || D_0021E69C != 0 || D_0021DDB4 != 0 || session_leaves(&D_00346950) != 0) {
            return;
        }
    }
}
