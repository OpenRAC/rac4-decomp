/* Not matching yet: BYTES 19/708 (tools/try_func.py func_L41_003BD5A8 --diff). Not part of the build. */
typedef struct {
    u8 pad00[0xC];
    s32 (*fC)(void);
    void (*f10)(void);
} ActionCallback;

typedef struct {
    s32 f0;
    u8 pad04[8];
    s32 fC;
    u8 pad10[0x54];
    s32 f64;
    u8 pad68[0x52C];
    u8 f594[10];
    u8 f59E[10];
    u8 f5A8[10];
    f32 f5B4[10];
    s16 f5DC[10];
    u8 f5F0[10];
} HoldScore;

typedef struct {
    u8 pad00[0x250];
    u8 f250;
    u8 pad251[7];
    s32 f258;
    u8 pad25C[0x3E0];
    s16 f63C;
} Game;

extern ActionCallback *func_L00_005DEBD0(s32, s32, s32);
extern void func_L41_005CE1D8(void);
extern void func_L41_0061E808(s32, void *, void *, void *);
extern u8 *D_00222794;
extern u8 *D_002227AC;
extern HoldScore D_0036D600;
extern Game D_172160[];
extern u8 *D_0021DFF0;

/* Set up the hold match on the first frame, then advance each player's hold timer. */
void func_L41_003BD5A8(u8 *arg0) {
    s32 i;

    if (D_172160->f63C != 0) {
        D_0036D600.f0 = -1;
    }
    if (arg0[0x20] == 0) {
        u8 *m;
        u8 *vars;
        s32 limit;

        for (m = D_00222794; m < D_002227AC; m += 0x100) {
            if (*(s16 *)(m + 0xBC) == 0x2566) {
                m[0x64] = 0;
                m[0x65] = 0;
            }
        }
        if (D_172160->f258 != 0) {
            vars = *(u8 **)(arg0 + 0xAC);
        } else {
            vars = *(u8 **)(arg0 + 0xAC);
        }
        limit = *(s8 *)(D_0021DFF0 + 0x18) * 60000;
        if (limit <= 0) {
            limit = -1;
        }
        func_L41_0061E808(limit, vars, vars + 0x1A8, vars + 0x1F8);
        arg0[0x20] = 1;
        arg0[0x30] = 0xFF;
        return;
    }
    if (D_0036D600.f64 == 0) {
        for (i = 0; i < D_0036D600.fC; i++) {
            if ((D_0036D600.f5B4[i] < 60.0f || *(s8 *)(D_0021DFF0 + 0x28) != 0) && D_0036D600.f5A8[i] == 0) {
                if (D_0036D600.f594[i] == 0) {
                    if (D_0021DFF0[0x28] == 0) {
                        if (D_0036D600.f5F0[i] != 0) {
                            D_0036D600.f5B4[i] += D_0036D600.f5DC[i] * (1.0f / 60.0f);
                        } else {
                            D_0036D600.f5B4[i] = 0.0f;
                        }
                    } else {
                        if (D_0036D600.f5F0[i] != 0) {
                            D_0036D600.f5B4[i] = 60.0f;
                        } else {
                            D_0036D600.f5B4[i] = 0.0f;
                        }
                    }
                } else if (D_0036D600.f59E[i] == 0) {
                    if (D_0021DFF0[0x28] == 0) {
                        if (D_0036D600.f5F0[i] >= 2) {
                            D_0036D600.f5B4[i] += D_0036D600.f5DC[i] * (1.0f / 60.0f);
                        } else {
                            D_0036D600.f5B4[i] = 0.0f;
                        }
                    } else {
                        if (D_0036D600.f5F0[i] >= 2) {
                            D_0036D600.f5B4[i] = 60.0f;
                        } else {
                            D_0036D600.f5B4[i] = 0.0f;
                        }
                    }
                } else {
                    if (D_0021DFF0[0x28] == 0) {
                        if (D_0036D600.f5F0[i] < 5) {
                            D_0036D600.f5B4[i] = 0.0f;
                        } else {
                            D_0036D600.f5B4[i] += D_0036D600.f5DC[i] * (1.0f / 60.0f);
                        }
                    } else {
                        if (D_0036D600.f5F0[i] >= 5) {
                            D_0036D600.f5B4[i] = 60.0f;
                        } else {
                            D_0036D600.f5B4[i] = 0.0f;
                        }
                    }
                }
            }
            if (D_0036D600.f5B4[i] >= 60.0f) {
                D_0036D600.f5B4[i] = 60.0f;
            }
        }
        if (D_172160->f250 != 0 && *(s8 *)(D_0021DFF0 + 0x23) != 0) {
            ActionCallback *cb = func_L00_005DEBD0(0x2075, 0, 0x24);

            if (cb != NULL && cb->fC != NULL && cb->f10 != NULL && cb->fC() <= 0) {
                cb->f10();
            }
        }
    }
    func_L41_005CE1D8();
}
