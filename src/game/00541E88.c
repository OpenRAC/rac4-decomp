/* cflags: -ffast-math */
#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x250 - 0x14];
    u8 x250;
    u8 pad251[0x258 - 0x251];
    s32 x258;
    u8 pad25C[0x1606 - 0x25C];
    s16 x1606;
    s16 x1608;
} Profile;

typedef struct {
    u8 pad0[0x2F60];
    f32 x2F60;
    f32 x2F64;
} Clock;

typedef struct {
    s32 x0;
    void *x4;
} Link;

typedef struct {
    u8 pad0[0x2F28];
    Link *x2F28;
} Player;

typedef struct {
    u8 b[0xC0];
} Rec;

extern Clock D_00339500;
extern Profile D_00172160;
extern s32 *D_0021DDA4;
extern u8 *D_0021DFE8;
extern s32 D_0021EE54;
extern u8 D_00171D38[];
extern Rec D_002121A0[];
extern u8 D_002124F0[];

extern s32 func_00526470(void *);
extern void func_00453718(void *, const void *, s32);
extern Player *func_00510BE8(s32);
extern void func_0015C750(s32);
extern void func_0015B370(void);
extern void func_01E9E798(void);
extern void func_0015C760(void);

/* Counts two timers up or down, never below zero. When one passes its limit, copies each player's profile and the
 * settings to their buffers, points at the copies, and then runs the four calls that use them. The body stands in do { } while (0): it gives the counted uses that the
 * order of the saved registers needs. */
void func_00541E88(void) {
    Clock *clock;
    s32 i;
    Player *p;
    Link *l;

    clock = &D_00339500;
    if (*D_0021DDA4 > 0) {
        do {
            if (func_00526470(clock) == 0) {
                clock->x2F64 += 0.016666668f;
                clock->x2F60 += 0.016666668f;
            } else {
                f32 hold = clock->x2F64 - 0.0016666668f;
                f32 tap = clock->x2F60 - 0.015000001f;

                clock->x2F64 = hold < 0.0f ? 0.0f : hold;
                clock->x2F60 = tap < 0.0f ? 0.0f : tap;
            }
            if (D_00172160.x1606 < clock->x2F64 || D_00172160.x1608 < clock->x2F60) {
                clock->x2F64 = 0;
                clock->x2F60 = 0;
                D_0021EE54 = 1;
                D_00171D38[5] = 0;
                for (i = 0; i < *D_0021DDA4; i++) {
                    p = func_00510BE8(i);
                    if (p != 0 && (l = p->x2F28) != 0 && l->x4 != 0) {
                        func_00453718(&D_002121A0[i], l->x4, 0xC0);
                    }
                }
                func_00453718(D_002124F0, D_0021DFE8, 0x1C4);
                D_0021DFE8 = D_002124F0;
                func_0015C750(D_00172160.f10);
                func_0015B370();
                func_01E9E798();
                func_0015C760();
                D_00172160.x250 = D_00172160.x258 = 1;
                for (i = 0; i < *D_0021DDA4; i++) {
                    p = func_00510BE8(i);
                    if (p != 0 && (l = p->x2F28) != 0) {
                        l->x4 = &D_002121A0[i];
                    }
                }
            }
        } while (0);
    }
}
