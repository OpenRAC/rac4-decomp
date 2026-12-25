#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/core.h"
#include "names/game.h"

typedef struct {
    char _p0[4];
    u16 f4;
    u8 f6;
    char _p7[1];
    u8 f8;
    char _p9[3];
    s16 fC;
    char _pE[4];
    u16 f12;
    u8 *f14;
    u32 f18;
    char _p1C[0x14];
    s32 f30[6];
    char _p48[2];
    u16 f4A;
} Rec;

typedef struct {
    u32 f0;
    void *f4;
    u16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    u8 f10;
    char _p11[3];
    s32 f14;
    s32 f18;
    void *f1C;
    union { vu0_q q; f32 f[4]; } f20;
    vu0_q f30;
    s32 f40;
    char _p44[0x10];
    s32 f54;
    char _p58[0x28];
} Voice;

typedef struct {
    char _p0[0x2C0];
    Voice f2C0[1];
} Voices;

extern Voices D_001D2200;
extern void func_0048ACC0(s32, s32, s32, s32 *, s32 *, s32 *);
extern s32 sound_voice_find_free(u8 *);
extern s32 func_004DFEC8(s32);
extern void snd_queue_command_2c(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s64 arg11);
extern void sound_stream_on_queued(s32, s64);

/* Copies a position and lifts it by BY. */
static inline void raise(vu0_q *pos, vu0_q from, f32 by) {
    *pos = from;
    ((f32 *)pos)[2] += by;
}

/* Starts the stream of a sound record: picks the volume group, takes a free voice, fills it in and queues the read. */
s32 func_0048AA30(s32 arg0, Rec *rec) {
    s32 buf[16];
    s32 start;
    s32 end;
    s32 group;
    s32 voice;
    s32 flags;
    s64 mode;
    s32 result = 0;

    func_0048ACC0(arg0, rec->f4, rec->f6, &start, &end, buf);
    switch (rec->f6) {
    case 0:
    case 1:
    case 2:
        if (rec->f14 != 0) {
            group = 8;
        } else {
            group = (rec->f12 & 1) ? 6 : 7;
        }
        break;
    case 6:
        group = (rec->f12 >> 2) & 1;
        break;
    case 4:
        group = 0;
        break;
    case 3:
    case 5:
    default:
        group = 2;
        break;
    }
    if (start != 0) {
        voice = (u8)sound_voice_find_free(rec->f14);
        if (voice != 0xFF) {
            flags = 0;
            rec->fC = func_004DFEC8(voice);
            D_001D2200.f2C0[voice].f4 = rec->f30;
            D_001D2200.f2C0[voice].f8 = rec->f4A;
            D_001D2200.f2C0[voice].fA = -1;
            D_001D2200.f2C0[voice].fC = 0x400;
            D_001D2200.f2C0[voice].f1C = rec->f14;
            D_001D2200.f2C0[voice].f40 = 0;
            D_001D2200.f2C0[voice].f18 = 0;
            D_001D2200.f2C0[voice].f30 = 0;
            if (rec->f14 != 0) {
                raise(&D_001D2200.f2C0[voice].f20.q, *(vu0_q *)(rec->f14 + 0x10), 1.0f);
            } else {
                flags = 0x11;
                qzero_r(&D_001D2200.f2C0[voice].f20.q);
            }
            D_001D2200.f2C0[voice].f0 = 0xFFFFFFFF;
            D_001D2200.f2C0[voice].f54 = flags;
            D_001D2200.f2C0[voice].f10 = 8;
            D_001D2200.f2C0[voice].f14 = 0;
            D_001D2200.f2C0[voice].fE = 0;
            mode = (rec->f12 & 2) ? 5 : 1;
            snd_queue_command_2c(start, end, 0, 0, 0x400, 0, group, 0, 0, mode, (s32)sound_stream_on_queued, rec->f18);
            rec->f8 = 3;
            result = 1;
        }
    }
    return result;
}
