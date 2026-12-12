#include "common.h"
#include "pal/player_slots.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x6C];
    s32 goal;
    s32 seconds;
    s32 area;
    s32 test;
    s32 requireAll;
    s32 count;
    s32 timer;
} Vars;

extern s32 D_0021DE3C, D_0021DE98, D_0021EC58;
extern s32 D_0021E8A4, D_0021E8A8;
u8 *D_L01_00221C98 = NULL;
extern s32 func_L01_0058A000(void *);
extern s32 func_L01_00491F08(void *);
extern s32 func_0047C378(vu0_q, s32);
extern s32 func_00472518(void *, s32, s32);
extern void func_L01_00491FB0(void *, s32);
extern const char *func_0045E850(s32);
extern void func_L01_005DBFC8(s32, s32, s32, s32);
extern void func_L01_005D74F0(s32, s32, s32);
extern s32 func_L01_00585BB0(void *);
extern void func_005271E8(void *);
extern void func_00527310(void *);
extern void func_00473A88(void *, u8, s32);

static inline s32 inside(u8 *p, Vars *v)
{
    u8 result = 0;
    if ((v->area == -1 || func_0047C378(*(vu0_q *)(p + 0xA0), v->area)) &&
        (v->test == -1 || func_00472518(p + 0xA0, v->test, 0))) {
        result = 1;
    }
    return result;
}

/* Update the active objective and its per-player HUD counters. */
void func_L01_00491C08(u8 *moby)
{
    Vars *v;
    u8 *p;
    s32 i;
    s32 active;
    if (D_0021DE3C == 2 || func_L01_0058A000(moby) || func_L01_00491F08(moby)) return;
    v = *(Vars **)(moby + 0xAC);
    if ((D_0021DE98 == 1 || D_0021DE98 == 21) && D_0021EC58 == 25) {
        u8 *other;
        s32 j;
        for (j = 0, other = D_003660F8[0]; j < PAL_PLAYER_SLOT_COUNT; other = D_003660F8[++j]) {
            if (other) {
                *(f32 *)(other + 0x2E24) *= 10.0f;
                *(f32 *)(other + 0x2E28) *= 10.0f;
            }
        }
    }
    if (moby[0x20] != 1) return;
    active = 0;
    for (i = 0, p = D_003660F8[0]; i < PAL_PLAYER_SLOT_COUNT; p = D_003660F8[++i]) {
        if (p) {
            if ((u8)inside(p, v)) active = 1;
            else if (v->requireAll) {
                active = 0;
                break;
            }
        }
    }
    func_L01_00491FB0(moby, active);
    if (active) {
        if (v->goal >= 0) {
            func_L01_005DBFC8(0, (s32)func_0045E850(0x25A9), v->count < v->goal ? v->count : v->goal, v->goal);
            if (!D_0021E8A4 && D_0021E8A8 == 1)
                func_L01_005DBFC8(1, (s32)func_0045E850(0x25A9), v->count < v->goal ? v->count : v->goal, v->goal);
        }
        if (v->seconds >= 0) {
            func_L01_005D74F0(0, (s32)func_0045E850(0x255D), v->timer);
            if (!D_0021E8A4 && D_0021E8A8 == 1)
                func_L01_005D74F0(1, (s32)func_0045E850(0x255D), v->timer);
        }
    }
    if (func_L01_00585BB0(moby)) {
        s32 j;
        u8 *last = NULL;
        for (j = 0, p = D_003660F8[0]; j < PAL_PLAYER_SLOT_COUNT; p = D_003660F8[++j]) {
            if (p) {
                func_005271E8(p);
                last = p;
            }
        }
        if (last) func_00527310(last);
        D_L01_00221C98 = NULL;
        func_00473A88(moby, 2, -1);
    }
}
