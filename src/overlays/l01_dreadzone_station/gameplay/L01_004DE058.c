#include "common.h"
#include "names/game.h"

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

extern s32 timer_tick(s32 *);
extern s32 func_0047BC10(void *);
extern u8 *func_0047BBD8(void *);
extern s32 area_contains_point(u128, s32);
extern void sound_play_moby(s32, s32, void *);
extern s32 text_get(s32);
extern void func_L01_005D7518(s32, s32, s32, s32);
extern void func_L01_005D74F0(s32, s32, s32);
extern void *D_0028CA20[];
extern s32 D_0021E824;
extern s32 D_0021E828;

/* Per-frame update of a capture objective: tags the linked objects, checks whether one of
 * them is in range, advances the timer and shows the percentage to one or both players. */
void func_L01_004DE058(Moby *moby) {
    Data *vars = (Data *)moby->data;
    Moby *other;
    s32 occupied = 0;
    s32 i = 0;
    s32 old;
    s32 now;

    timer_tick((s32 *)((u8 *)vars + 0x7C));
    other = D_0028CA20[0];
    for (i = 0; other != 0; other = D_0028CA20[++i]) {
        if (func_0047BC10(other) == 0x10) {
            u8 *p = func_0047BBD8(other);
            if (p != 0) {
                *(s32 *)(p + 0x30) = vars->area;
            }
        }
        if (func_0047BC10(other) == 8 || func_0047BC10(other) == 0x10) {
            if (area_contains_point(other->pos, vars->area) != 0) {
                occupied = 1;
                break;
            }
        }
    }
    old = (s32)((f32)vars->capture_frames_left / (f32)(s32)((f32)vars->capture_seconds * 60.0f) * 100.0f);
    if (occupied) {
        timer_tick((s32 *)((u8 *)vars + 0x80));
    }
    now = (s32)((f32)vars->capture_frames_left / (f32)(s32)((f32)vars->capture_seconds * 60.0f) * 100.0f);
    if (old != now) {
        sound_play_moby(0, 0x110, moby);
    }
    func_L01_005D7518(0, text_get(0x363C), now, 100);
    func_L01_005D74F0(0, text_get(0x255D), vars->time_left);
    if (D_0021E824 == 0 && D_0021E828 == 1) {
        func_L01_005D7518(1, text_get(0x363C), now, 100);
        func_L01_005D74F0(1, text_get(0x255D), vars->time_left);
    }
}
