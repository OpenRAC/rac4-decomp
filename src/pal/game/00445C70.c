/* cflags: -O2 -G8 */
#include "common.h"
#include "pal/global_0021DE54.h"
#include "pal/global_002215D0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

struct Flags {
    u8 pad0[0x1A0];
    u64 buttons;
};

typedef struct {
    s32 offset, size;
} Resource;

typedef struct {
    u8 pad0[0x69C];
    s32 base;
    Resource intro[6];
    Resource pages[9];
} Table;

typedef struct {
    s32 buffers[3];
    u8 padC[0x10];
    s16 current;
    s16 page;
    u8 pad20[0x2];
    s16 index;
    s16 previous;
    s16 changed;
    s16 phase;
    u8 pad2A[0x2];
    s32 delay;
    s32 remaining;
    s32 step;
    u8 pad38[0x340];
    s32 stride;
    s32 base;
    f32 position;
    f32 speed;
    s32 width;
    f32 scale;
    s32 height;
} State;

extern State D_00235A40;
extern char D_0023A900[];
extern s16 D_002069D4[];
extern s32 screen_info[];
extern s32 D_002370D8[];
extern u8 D_00171E75[];
extern Table D_001C20C0;
extern f32 D_002212D0;
s32 D_0021EBA8 = -1;

extern s32 popup_queue_show_next(char *);
extern void func_004455F8(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_00446EC0(s32, s32, s32, s32, s32, s32, s32, s32, s32 *, s32, s32);
extern void func_001634A8(s32);
extern u32 func_00163808(s32, u32, u32, u32, u32, s32, s32);
extern u32 voice_stream_play(s32, s32, s32, void *, u32);
extern void func_00446988(void);
extern s32 func_00453CE8(s32 *);
extern f32 moby_random_points_in_volumes(f32 *, f32, f32);
/* This wrapper returns the status from func_00453CE8 unchanged. */
extern s32 func_00447090__pal(void);
extern void func_004470B0(void);
extern s32 func_0048A230(s32, s32, s32 *);
extern s32 func_0048ADB0(void *, u32, f32);
extern s32 func_004E17B8(void);
extern s32 func_004800B0(s32, s32);

/* Configure the scrolling entries, alternate page buffers, and finish the fade. */
void func_00445C70(void)
{
    s32 values[10];
    s32 index;

    if ((u16)(D_00235A40.phase - 1) < 6 && (D_0021DE54->buttons & 0xF000000000UL))
        D_00235A40.phase = 7;

    switch (D_00235A40.phase) {
    case 0:
        D_00235A40.phase = 2;
        D_00235A40.changed = 0;
        break;
    case 1:
        if (!popup_queue_show_next(D_0023A900))
            D_00235A40.phase = 2;
        break;
    case 2:
        if (D_002069D4[0])
            break;
        index = 0;
        func_004455F8(values, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0, 0x378C, 0x378C, 1, 0, 160, 0, 1, values, 4, index++);
        func_004455F8(values, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32);
        func_00446EC0(0x378C, 0x378D, 0x3822, 2, 40, 80, 1, 10, values, 2, index++);
        func_004455F8(values, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x378C, 0, 0, 3, 40, 80, 0, 0, values, 0, index++);
        func_004455F8(values, 32, 32, 32, 32, 32, 32, 32, 32, 32, 32);
        func_00446EC0(0x378C, 0x3823, 0x3826, 4, 40, 80, 1, 10, values, 2, index++);
        func_004455F8(values, 100, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0, 0x3859, 0x3859, 5, 0, 160, 0, 1, values, 1, index++);
        func_004455F8(values, 100, 100, 100, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3859, 0x385A, 0x385C, 6, 40, 80, 1, 6, values, 5, index++);
        func_004455F8(values, 80, 80, 80, 80, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3859, 0x385D, 0x3860, 7, 40, 80, 1, 6, values, 5, index++);
        func_004455F8(values, 80, 80, 80, 80, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3859, 0x3861, 0x3864, 8, 40, 80, 1, 6, values, 5, index++);
        func_004455F8(values, 90, 90, 110, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3859, 0x3865, 0x3867, 9, 40, 80, 1, 6, values, 5, index++);
        func_004455F8(values, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3859, 0x3868, 0x3868, 10, 40, 80, 1, 6, values, 5, index++);
        func_004455F8(values, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3859, 0x3869, 0x3869, 11, 40, 80, 1, 6, values, 5, index++);
        func_004455F8(values, 60, 60, 170, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3859, 0x386A, 0x386C, 12, 40, 80, 1, 6, values, 5, index++);
        func_004455F8(values, 190, 80, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3859, 0x386D, 0x386E, 13, 40, 80, 1, 6, values, 5, index++);
        func_004455F8(values, 95, 110, 95, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3859, 0x386F, 0x3871, 14, 40, 80, 1, 6, values, 5, index++);
        func_004455F8(values, 170, 100, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3859, 0x3872, 0x3873, 15, 40, 80, 1, 6, values, 5, index++);
        func_004455F8(values, 210, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3859, 0x3874, 0x3874, 16, 40, 80, 1, 6, values, 5, index++);
        func_004455F8(values, 210, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3859, 0x3875, 0x3875, 17, 40, 80, 1, 6, values, 5, index++);
        func_004455F8(values, 220, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3876, 0x3877, 0x3877, 18, 40, 80, 1, 4, values, 5, index++);
        func_004455F8(values, 120, 120, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3876, 0x3878, 0x3879, 19, 40, 80, 1, 4, values, 5, index++);
        func_004455F8(values, 65, 65, 65, 65, 65, 0, 0, 0, 0, 0);
        func_00446EC0(0x387D, 0x387E, 0x3882, 20, 40, 80, 1, 5, values, 5, index++);
        func_004455F8(values, 120, 120, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x387A, 0x387B, 0x387C, 21, 40, 80, 1, 2, values, 5, index++);
        func_004455F8(values, 100, 100, 110, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3883, 0x3884, 0x3886, 22, 40, 80, 1, 3, values, 5, index++);
        func_004455F8(values, 100, 110, 100, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3883, 0x3887, 0x3889, 23, 40, 80, 1, 3, values, 5, index++);
        func_004455F8(values, 80, 100, 140, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3883, 0x388A, 0x388C, 24, 40, 80, 1, 3, values, 5, index++);
        func_004455F8(values, 90, 100, 115, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3883, 0x388D, 0x388F, 25, 40, 80, 1, 3, values, 5, index++);
        func_004455F8(values, 100, 100, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3883, 0x3890, 0x3891, 26, 40, 80, 1, 2, values, 5, index++);
        func_004455F8(values, 140, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0, 0x38A5, 0x38A5, 27, 0, 140, 0, 1, values, 3, index++);
        func_004455F8(values, 140, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0, 0x3892, 0x3892, 28, 0, 140, 0, 1, values, 3, index++);
        func_004455F8(values, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0, 0x3853, 0x3853, 29, 0, 170, 0, 1, values, 3, index++);
        func_004455F8(values, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0, 0x3854, 0x3854, 30, 0, 170, 0, 1, values, 3, index++);
        func_004455F8(values, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0, 0x3894, 0x3894, 31, 0, 110, 0, 1, values, 5, index++);
        func_004455F8(values, 60, 60, 60, 60, 60, 0, 0, 0, 0, 0);
        func_00446EC0(0x3895, 0x3896, 0x389A, 32, 40, 80, 1, 5, values, 5, index++);
        func_004455F8(values, 70, 70, 70, 100, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3895, 0x389B, 0x389E, 33, 40, 80, 1, 4, values, 5, index++);
        func_004455F8(values, 70, 70, 70, 100, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3895, 0x389F, 0x38A2, 34, 40, 80, 1, 4, values, 5, index++);
        func_004455F8(values, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0x3895, 0x38A3, 0x38A4, 35, 40, 80, 0, 1, values, 10, index++);
        func_004455F8(values, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        func_00446EC0(0, 0x38A6, 0x38A6, 36, 0, 110, 0, 1, values, 6, index++);
        D_002370D8[0] = index;
        D_00235A40.position = screen_info[0] * 1.2f;
        D_00235A40.speed = 0.1305483f;
        D_00235A40.scale = 0.03f;
        D_00235A40.index = -1;
        D_00235A40.previous = -1;
        D_00235A40.step = -1;
        D_00235A40.base = 383;
        D_00235A40.stride = 8;
        D_00235A40.width = 8;
        D_00235A40.height = 18;
        D_00235A40.page = 0;
        D_00235A40.current = 0;
        D_00235A40.delay = 0;
        D_00235A40.remaining = 0;
        func_001634A8(1);
        func_00163808(0, D_00235A40.buffers[2], D_001C20C0.intro[D_00171E75[0]].offset + D_001C20C0.base,
                      D_001C20C0.intro[D_00171E75[0]].size, 0, 0, 0);
        D_00235A40.phase = 3;
        D_0021EBA8 = voice_stream_play((s32)&D_002215D0__pal, 10, 6, NULL, 4);
        break;
    case 3:
        if (!D_002069D4[0]) {
            func_00446988();
            D_00235A40.phase = 4;
        }
        break;
    case 4:
        func_001634A8(1);
        func_00163808(0, D_00235A40.buffers[D_00235A40.current], D_001C20C0.pages[D_00235A40.page].offset + D_001C20C0.base,
                      D_001C20C0.pages[D_00235A40.page].size, 0, 0, 0);
        D_00235A40.phase = 5;
        break;
    case 5:
        if (!D_002069D4[0] && func_00453CE8(&D_00235A40.delay)) {
            D_00235A40.changed = 1;
            D_00235A40.current ^= 1;
            if (++D_00235A40.page >= 9)
                D_00235A40.page -= 9;
            func_001634A8(1);
            func_00163808(0, D_00235A40.buffers[D_00235A40.current], D_001C20C0.pages[D_00235A40.page].offset + D_001C20C0.base,
                          D_001C20C0.pages[D_00235A40.page].size, 0, 0, 0);
            D_00235A40.phase = 6;
        }
        break;
    case 6:
        moby_random_points_in_volumes(&D_002212D0, 0.0f, 0.080000006f);
        if (func_00447090__pal()) {
            func_004470B0();
            if (D_00235A40.phase != 7 && D_00235A40.step % 3 == 2)
                D_00235A40.phase = 5;
        }
        break;
    case 7:
        if (func_0048A230((s32)&D_002215D0__pal, D_0021EBA8, NULL))
            func_0048ADB0(&D_002215D0__pal, D_0021EBA8, 1.0f);
        while (func_0048A230((s32)&D_002215D0__pal, D_0021EBA8, NULL))
            func_004E17B8();
        func_004800B0(0, 0);
        D_00235A40.phase = 0;
        break;
    }
    func_004E17B8();
}
