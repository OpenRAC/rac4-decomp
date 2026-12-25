#include "common.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x8];
    s32 f8;
    u8 padC[0xC];
    s32 f18;
    u8 pad1C[0x4];
    void (*f20)(s32);
    u8 pad24[0x8];
    u8 f2C;
    u8 pad2D[0x3];
    s32 f30;
    u8 pad34[0x10];
    s32 f44;
    s32 f48;
    s32 f4C;
    u8 f50;
    u8 f51;
    u8 pad52[0x2];
} Type1;

extern s32 func_L00_006F5890(void *);
extern s32 func_L00_006F5BF0(void *, f32 *, f32 *);
extern void func_L00_006F6550(void *, s32, u8, u8);
extern void func_L00_006F6610(void *, s32, u8, u8);
extern void func_L00_006F66E8(void *, u8, u8);
extern s32 D_172160[];
extern s32 *hero_count_ptr;
extern s32 game_frame_count;
s32 D_00220708 = 0;
f32 D_0022070C = 0;

/* Run the record's callback, then pick a new owner for it once the timers allow. */
void func_L00_006F59D0(Type1 *rec)
{
    f32 out[2];
    s32 ok;
    s32 owner;

    if (rec->f18 == 0) {
        return;
    }
    if (rec->f20 != 0) {
        rec->f20(rec->f18);
    }
    if (rec->f2C == 0 || rec->f8 == 2 || D_00220708 + 3000 >= D_172160[0x86]) {
        return;
    }
    if (rec->f44 == -1) {
        rec->f44 = func_L00_006F5890(rec);
    }
    ok = 1;
    if (*hero_count_ptr >= 3) {
        s32 slot = ((rec->f18 >> 8) ^ game_frame_count) & 0xF;

        ok = slot == 0;
    }
    if (!ok || rec->f44 != D_172160[4]) {
        return;
    }
    if (rec->f30 + 3000 < D_172160[0x86] || rec->f48 == -1) {
        owner = func_L00_006F5BF0(rec, &out[0], &out[1]);
        if (rec->f48 == -1) {
            if (owner != -1) {
                func_L00_006F6550(rec, owner, rec->f51, D_172160[4]);
                rec->f4C = -1;
                rec->f48 = owner;
                rec->f51++;
                return;
            }
        } else if (owner == -1) {
            func_L00_006F66E8(rec, rec->f51, D_172160[4]);
            rec->f48 = owner;
            rec->f4C = owner;
            rec->f51++;
            return;
        }
        if (rec->f48 != owner && rec->f48 != -1 && owner != -1) {
            if (out[1] > D_0022070C && (out[0] < D_0022070C || out[0] < out[1] * 0.5f)) {
                func_L00_006F6610(rec, owner, rec->f51, D_172160[4]);
                rec->f4C = rec->f48;
                rec->f48 = owner;
                rec->f51++;
            }
        }
    }
}
