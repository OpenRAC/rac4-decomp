/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
typedef struct {
    u8 *obj;
    s32 color;
    s32 kind;
    f32 fade;
    u8 pad10[16];
} DeathEntry;
typedef struct { s32 first, second; } DeathColorPair;
extern DeathEntry D_00227920[];
extern s32 D_002210C8;

f32 D_0021E830 = 1.0f;
DeathColorPair D_0021E808 = {0x0D300D, 0x102510};
DeathColorPair D_0021E810 = {0xFF8040, 0x8F1010};
DeathColorPair D_0021E818 = {0x407FFF, 0x0020FF};
DeathColorPair D_0021E820 = {0xA0A0FF, 0x1515FF};
DeathColorPair D_0021E828 = {0xDE5CED, 0xE01FC8};
extern void func_004757A0(f32 *, f32, f32);
extern int func_0047BDC0(vu0_q, f32, f32 *);
extern void func_0042A6F0(u8 *, DeathColorPair *, s32, f32, s32);
extern u8 **func_004765B0(u8 *);
extern void func_004700B0(u8 *, s32, s32, s32);
extern void func_0042ACC8(u8 *, DeathColorPair *, f32);
extern void func_0042B2D8(u8 *);
extern void func_0042B4F0(u8 *);
extern void func_0042B700(s32, s32);
extern void func_0046BDD0(u8 *);
static __inline__ void death_entry_finish(s32 i, u8 *obj) {
    if (*(void (**)(u8 *))D_00227920[i].pad10 != 0) {
        s32 c = D_00227920[i].color;
        func_004700B0(obj, c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF);
        obj[0x23] = 0x80;
        *(u16 *)(obj + 0x34) &= ~2;
        (*(void (**)(u8 *))D_00227920[i].pad10)(obj);
    } else {
        func_0046BDD0(obj);
    }
    {
        s32 n = D_002210C8;
        D_002210C8 = n - 1;
        D_00227920[i] = *(D_00227920 + n - 1);
    }
}

/* Fades out every dying object in the list, tints it by its kind, then removes it. */
void func_0042A228(void) {
    s32 i;
    u8 *obj;
    f32 *fade;
    DeathColorPair *colors;
    vu0_q bounds;
    vu0_q w;
    u8 **linked_moby;

    for (i = 0; i < D_002210C8; i++) {
        switch (D_00227920[i].kind) {
        case 0: case 1: case 2: case 6: case 7:
            obj = D_00227920[i].obj;
            if (D_00227920[i].fade != 0.0f) {
                colors = 0;
                func_004757A0(&D_00227920[i].fade, 0.0f, D_0021E830 * (1.0f / 60.0f));
                bounds = vu0_set_w(*(vu0_q *)(obj + 0x10), vu0_w_const(0x40A0));
                switch (D_00227920[i].kind) {
                case 0: colors = &D_0021E818; break;
                case 1: colors = &D_0021E810; break;
                case 2: colors = &D_0021E820; break;
                case 6: colors = &D_0021E828; break;
                case 7: colors = &D_0021E808; break;
                }
                if (func_0047BDC0(bounds, 96.0f, NULL) >= 0) {
                    func_0042A6F0(obj, colors, 0, D_00227920[i].fade, D_00227920[i].kind);
                    linked_moby = func_004765B0(obj);
                    if (linked_moby != 0 && *linked_moby != 0) {
                        func_0042A6F0(*linked_moby, colors, 0, D_00227920[i].fade, D_00227920[i].kind);
                    }
                }
                func_0042B700(i, colors[1].first);
                break;
            }
            death_entry_finish(i, obj);
            break;
        case 3:
            obj = D_00227920[i].obj;
            fade = &D_00227920[i].fade;
            if (*fade != 0.0f) {
                func_004757A0(fade, 0.0f, D_0021E830 * (1.0f / 60.0f));
                func_0042ACC8(obj, &D_0021E810, *fade);
                func_0042B700(i, D_0021E810.second);
                break;
            }
            death_entry_finish(i, obj);
            break;
        case 4:
            obj = D_00227920[i].obj;
            fade = &D_00227920[i].fade;
            if (*fade != 0.0f) {
                func_004757A0(fade, 0.0f, D_0021E830 * (1.0f / 60.0f));
                if (0.9f <= *fade) {
                    ((void (*)(u8 *, DeathColorPair *, f32))func_0042B2D8)(obj, &D_0021E810, *fade);
                    linked_moby = func_004765B0(obj);
                    if (linked_moby != 0 && *linked_moby != 0) {
                        ((void (*)(u8 *, DeathColorPair *, f32))func_0042B2D8)(*linked_moby, &D_0021E810, *fade);
                    }
                }
                func_0042B700(i, D_0021E810.second);
                break;
            }
            death_entry_finish(i, obj);
            break;
        case 5:
            obj = D_00227920[i].obj;
            fade = &D_00227920[i].fade;
            if (*fade != 0.0f) {
                func_004757A0(fade, 0.0f, D_0021E830 * (1.0f / 60.0f));
                if (0.9f <= *fade) {
                    ((void (*)(u8 *, DeathColorPair *, f32))func_0042B4F0)(obj, &D_0021E810, *fade);
                    linked_moby = func_004765B0(obj);
                    if (linked_moby != 0 && *linked_moby != 0) {
                        ((void (*)(u8 *, DeathColorPair *, f32))func_0042B4F0)(*linked_moby, &D_0021E810, *fade);
                    }
                }
                func_0042B700(i, D_0021E810.second);
                break;
            }
            death_entry_finish(i, obj);
            break;
        }
    }
}
