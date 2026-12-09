#include "common.h"

extern void *D_00220D14;
extern s32 D_002233A4;
extern s32 D_00223408;
extern void func_L00_005C1758(s32 a0, s32 a1, s32 a2);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_00709AC8(void *);
extern s32 func_L00_00719A28(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern s32 func_L00_007647B0(s32 identifier);
extern s32 func_L00_0077BB60(u8 *arg0, u8 *arg1, s32 arg2);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x185];
} Type1;

/* Shows the menu text for the connection state, retrying the query until it reports 0x10, then calls func_L00_007647B0 when the first query succeeded. */
void func_L00_00751828(s32 arg0, s32 arg1) {
    Type1 rec;
    s32 s0;
    s32 s1;
    s32 s2;
    s32 s3;
    s32 s4;

    s3 = (s32)D_00220D14;
    s2 = func_L00_0077BB60((u8 *)*(s32 *)((u8 *)D_002233A4 + 0x68), (u8 *)arg1, 0);
    if (s2 != 0) {
        rec.f8 = arg0;
        rec.f4 = 1;
        rec.f0 = D_00223408;
        func_L00_005C1758((s32)rec.f1B, arg1, 0x180);
        s1 = 0;
        rec.f1B[0x17F] = 0;
        s4 = 1;
        do {
            s2 = func_L00_00709AC8(&rec);
            if (s2 == 0) {
                s0 = func_L00_005C9F50(0x2ED6);
                if ((func_L00_00719A28((void *)s3, s0, func_L00_005C9F50(0x3430), 0x18, 0, 0, 0, 0.6f) ^ 0x10) == 0) {
                    s1 = s4;
                }
            } else {
                s1 = 1;
            }
        } while (s1 == 0);
    } else {
        s0 = func_L00_005C9F50(0x3114);
        func_L00_00719A28((void *)s3, s0, func_L00_005C9F50(0x3115), 4, 0, 0, 0, 0.6f);
    }
    if (s2 != 0) {
        func_L00_007647B0(0xC3);
    }
}
