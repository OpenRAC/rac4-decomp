/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    u32 handle;
    s16 index, volume, flags, state, pending;
    u8 padE[2];
    s16 ready;
    u8 pad12[6];
    s32 timer;
    u8 pad1C[0x5C];
} Track;

typedef struct {
    u8 pad0[7];
    u8 disabled;
    u8 pad8[0x24];
    s16 phase;
    s16 pad2E;
    s32 duration;
    s32 fade;
    s32 wait;
    s16 next;
    s16 queued;
    u8 pad40[4];
    Track current;
    Track other;
} Playback;

extern Track D_00206A14[];
extern Playback D_002069D0[];
extern s32 D_0021EE54;
f32 D_0021F3C0 = 1.0f;
s32 D_0021F3C8 = 0;
s32 D_0021F3CC = 6;

extern s32 func_00472590(s32, s32);
extern void func_00489030(s32, s32, s32);
extern void func_00489130(s32, s32, s32);
extern s32 func_00453CE8(s32 *);
extern s32 func_00489D30__pal(s32, s32, s32, s32);
extern void func_001589A8(s32, s32, s32, s32, s32, s32, s32, s64);
extern void func_00488F30(s32, s32, s32);
extern void func_00159308(s32);
extern void func_00158988(s32, s32, s32, s32, s32, s32);
extern void func_004894D8(Track *);
extern void func_00489E28(s32, long);

void func_0048A1F8(void)
{
    s32 index, delta, volume;
    u32 handle;
    Track *track;

    if (D_002069D0[0].disabled) {
        return;
    }
    if (!(D_002069D0[0].current.pending & 0x8000) && !(D_002069D0[0].current.state & 0x8000)) {
        if (!D_002069D0[0].current.handle && (D_002069D0[0].current.flags & 1) && D_002069D0[0].next == -1) {
            if (D_0021EE54 == 1) {
                delta = func_00472590(1, D_0021F3CC - 2);
                index = (D_002069D0[0].current.index - D_0021F3C8 * 2 + delta * 2) % (D_0021F3CC * 2) + D_0021F3C8 * 2;
            } else {
                index = D_002069D0[0].current.index;
            }
            func_00489030(index, D_002069D0[0].current.flags, D_002069D0[0].current.volume);
        } else if (!D_0021EE54 && D_002069D0[0].current.handle && D_002069D0[0].current.handle != 0xFFFFFFFF && D_002069D0[0].current.state == 8) {
            func_00489130(D_002069D0[0].current.index, D_002069D0[0].current.flags, D_002069D0[0].current.volume);
        }
    }
    if (func_00453CE8(&D_002069D0[0].wait) && D_002069D0[0].next != -1 && D_002069D0[0].phase == 0) {
        if (D_002069D0[0].current.index != D_002069D0[0].next) {
            if (D_002069D0[0].queued == -1) {
                if (D_002069D0[0].current.state & 0x8000) {
                    D_002069D0[0].phase = 3;
                    D_002069D0[0].current.state = 5;
                } else {
                    D_002069D0[0].other.timer = D_002069D0[0].fade = 12;
                    D_002069D0[0].phase = 6;
                }
                D_002069D0[0].wait = 250;
            } else if (func_00489D30__pal(D_002069D0[0].next, D_002069D0[0].queued, D_002069D0[0].current.flags, D_002069D0[0].current.volume)) {
                D_002069D0[0].wait = 350;
            }
        } else {
            D_002069D0[0].next = -1;
        }
    }
    if (D_002069D0[0].current.state != 9 && D_002069D0[0].current.handle != 0xFFFFFFFF &&
        !(D_002069D0[0].current.pending & 0x8000) && !(D_002069D0[0].current.state & 0x8000) &&
        (D_002069D0[0].queued == -1 || (!(D_002069D0[0].other.pending & 0x8000) && !(D_002069D0[0].other.state & 0x8000)))) {
        switch (D_002069D0[0].phase) {
        case 6: {
            s32 amount;

            amount = D_002069D0[0].current.volume;
            amount *= D_002069D0[0].other.timer;
            amount /= D_002069D0[0].fade;
            track = &D_002069D0[0].current;
            handle = track->handle;
            track->handle = 0xFFFFFFFF;
            func_001589A8(handle, 5, amount, 0, 0, 0, (s32)func_00489E28, (s32)track);
            if (func_00453CE8(&D_002069D0[0].other.timer)) {
                D_002069D0[0].phase = 3;
                D_002069D0[0].current.state = 5;
            }
            break;
        }
        case 2:
            volume = D_002069D0[0].current.volume * (D_002069D0[0].fade - (D_002069D0[0].duration - D_002069D0[0].other.timer)) / D_002069D0[0].fade;
            if (volume <= 0 || ((D_002069D0[0].other.state != 4 || D_002069D0[0].other.ready == 0) && !D_002069D0[0].other.handle) ||
                !D_002069D0[0].current.handle) {
                D_002069D0[0].phase = 3;
                D_002069D0[0].current.state = 5;
            } else if (D_002069D0[0].current.state != 9) {
                track = &D_002069D0[0].current;
                handle = track->handle;
                track->handle = 0xFFFFFFFF;
                func_001589A8(handle, 5, volume, 0, 0, 0, (s32)func_00489E28, (s32)track);
            }
            break;
        case 3:
            if (!D_002069D0[0].current.state && (D_002069D0[0].other.ready || !D_002069D0[0].other.handle)) {
                func_00488F30(D_002069D0[0].next, D_002069D0[0].current.flags, D_002069D0[0].current.volume);
                D_002069D0[0].next = -1;
                D_002069D0[0].phase = 4;
            }
            break;
        case 4:
            if (D_002069D0[0].current.state == 3 && (D_002069D0[0].other.timer < D_002069D0[0].fade || D_002069D0[0].other.state != 4 ||
                                          (!D_002069D0[0].other.ready && !D_002069D0[0].other.handle))) {
                func_00159308(D_002069D0[0].current.handle);
                D_002069D0[0].current.state = 4;
                D_002069D0[0].phase = 5;
            }
            break;
        case 5:
            if (D_002069D0[0].other.state != 4 || !D_002069D0[0].other.ready) {
                D_002069D0[0].phase = 0;
            }
            break;
        }
    }
    volume = (s32)(D_0021F3C0 * 1024.0f);
    if (D_00206A14[0].state == 4 && D_00206A14[0].handle != 0xFFFFFFFF) {
        func_00158988(D_00206A14[0].handle, 1, volume, 0, 0, 0);
    }
    func_004894D8(D_00206A14);
    func_004894D8(D_00206A14 + 1);
}
