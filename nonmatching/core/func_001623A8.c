/* Not matching yet: BYTES 231/408 (tools/try_func.py func_001623A8 --diff). Not part of the build. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} S;

extern s32 D_00172168[];
extern s32 D_2120D0[];
extern s32 D_212710[];
extern s32 D_212738[];

extern s32 func_001614A8(void);
extern s32 func_00161690(s32, s32);
extern s32 func_00162908(s32);
extern s32 func_001630D8(s32, s32);
extern s32 func_00163218(s32);

void func_001623A8(S *arg0) {
    u32 s0;
    s32 s2;
    u32 s5;
    s32 a0;
    s32 v0;
    s32 one;

    if (func_001614A8() != 0) {
        one = 1;
        s2 = arg0->unk4;
        if (D_00172168[0] == 0) {
            s2 = func_00162908(s2);
        }
        if (s2 != -1) {
            if (arg0 != 0) {
                a0 = arg0->unkC;
                if (a0 != 0) {
                    if (arg0->unk0 == one) {
                        s0 = 0;
                        s5 = arg0->unk8;
                        if (D_212738[s2] != 0) {
                            arg0->unk10 = a0;
                        } else {
                            v0 = D_212710[s2];
                            if (v0 != -1) {
                                s2 = v0;
                                goto block18;
                            }
                            v0 = func_00163218(a0);
                            if (v0 == -1) {
                                arg0->unk10 = arg0->unkC;
                            } else {
                                s32 *p = D_212710;
                                s32 i = 9;
                                do {
                                    if (*p == v0) *p = -1;
                                    i--;
                                    p++;
                                } while (i >= 0);
                                D_212710[s2] = v0;
                                s2 = v0;
block18:
                                if (arg0->unkC == 0) {
                                    arg0->unk10 = s0;
                                } else {
                                    do {
                                        func_001630D8(s2, s5 + s0);
                                        s0 += 8;
                                    } while (s0 < (u32)arg0->unkC);
                                    arg0->unk10 = s0;
                                }
                            }
                        }
                    } else {
                        D_2120D0[1] = one;
                        arg0->unk10 = func_00161690(arg0->unk8, arg0->unkC);
                        D_2120D0[3] = s2;
                    }
                }
            }
        }
    } else {
        arg0->unk10 = arg0->unkC;
    }
}
