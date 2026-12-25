#include "common.h"
#include "names/pal/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 pos;
    u8 pad20[0x8C];
    u8 *data;
} Moby;

typedef struct {
    u8 pad0[0x6C];
    s32 area;
    u8 pad70[4];
    s32 capture_seconds;
    u8 pad78[4];
    s32 time_left;
    s32 capture_frames_left;
} Data;

extern s32 func_00453CE8(s32 *);
extern s32 func_0047C548(void *);
extern u8 *func_0047C510(void *);
extern s32 area_contains_point(u128, s32);
extern void func_004E2EF0(s32, s32, void *);
extern s32 func_0045E850(s32);
extern void func_L01_005DBFC8(s32, s32, s32, s32);
extern void func_L01_005DBFA0(s32, s32, s32);
extern void *D_0028CB20[];
extern s32 D_0021E8A4;
extern s32 D_0021E8A8;

/* Per-frame update of a capture objective: tags the linked objects, checks whether one of
 * them is in range, advances the timer and shows the percentage to one or both players. */
void func_L01_004DFFF8(Moby *moby) {
    Data *vars = (Data *)moby->data;
    Moby *other;
    s32 occupied = 0;
    s32 i = 0;
    s32 old;
    s32 now;

    func_00453CE8((s32 *)((u8 *)vars + 0x7C));
    other = D_0028CB20[0];
    for (i = 0; other != 0; other = D_0028CB20[++i]) {
        if (func_0047C548(other) == 0x10) {
            u8 *p = func_0047C510(other);
            if (p != 0) {
                *(s32 *)(p + 0x30) = vars->area;
            }
        }
        if (func_0047C548(other) == 8 || func_0047C548(other) == 0x10) {
            if (area_contains_point(other->pos, vars->area) != 0) {
                occupied = 1;
                break;
            }
        }
    }
    old = (s32)((f32)vars->capture_frames_left / (f32)(s32)((f32)vars->capture_seconds * 50.0f) * 100.0f);
    if (occupied) {
        func_00453CE8((s32 *)((u8 *)vars + 0x80));
    }
    now = (s32)((f32)vars->capture_frames_left / (f32)(s32)((f32)vars->capture_seconds * 50.0f) * 100.0f);
    if (old != now) {
        func_004E2EF0(0, 0x110, moby);
    }
    func_L01_005DBFC8(0, func_0045E850(0x363C), now, 100);
    func_L01_005DBFA0(0, func_0045E850(0x255D), vars->time_left);
    if (D_0021E8A4 == 0 && D_0021E8A8 == 1) {
        func_L01_005DBFC8(1, func_0045E850(0x363C), now, 100);
        func_L01_005DBFA0(1, func_0045E850(0x255D), vars->time_left);
    }
}
