/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void voice_begin_mode_three(void *arg0);
extern void voice_end_mode_three(void *arg0);
extern s32 voice_vu_reload_program(void);
extern void voice_synthesize_mix(f32, s32, f32, s32, f32, s32, s32, s32, s32, s32, s32);
extern void voice_decode_three_frames(void *, void *, void *, void *, void *, s32, s32, s32, void *, void *, s32, s32, s32, void *, void *, s32, s32, s32);
extern s32 voice_vu_mode[];

/* Checks three decoder handles and their requests, decodes one frame of each and mixes them into
   one output; returns 0 or the first failing check code. */
s32 voice_decode_mix_checked(void *decoder0, void *decoder1, void *decoder2, void *request0, void *request1, void *request2) {
    s64 k0;
    s64 k1;
    u8 t18;
    u8 u18;
    u16 w0;
    u16 w1;
    f32 sp50;
    s32 sp54;
    f32 sp58;
    s32 sp5C;
    f32 sp60;
    s32 sp64;

    if (decoder0 == 0) {
        return 0x17D4;
    }
    k0 = *(s64 *)decoder0;
    if (k0 != 0xFACE) {
        return 0x17D4;
    }
    t18 = *((u8 *)decoder0 + 0x18);
    if (t18 != 0xB) {
        return 0x17E3;
    }
    if (decoder1 == 0) {
        return 0x17D4;
    }
    k1 = *(s64 *)decoder1;
    if (k1 != k0) {
        return 0x17D4;
    }
    u18 = *((u8 *)decoder1 + 0x18);
    if (u18 != t18) {
        return 0x17E3;
    }
    if (decoder2 == 0) {
        return 0x17D4;
    }
    if (*(s64 *)decoder2 != k1) {
        return 0x17D4;
    }
    if (*((u8 *)decoder2 + 0x18) != u18) {
        return 0x17E3;
    }
    if (request0 == 0) {
        return 0x181A;
    }
    if (*(s32 *)((u8 *)request0 + 0x8) == 0) {
        return 0x17F2;
    }
    if (*(s32 *)request0 == 0) {
        return 0x17ED;
    }
    w0 = *(u16 *)((u8 *)request0 + 0xE);
    w1 = *(u16 *)((u8 *)request0 + 0xC);
    if (!(w0 < w1)) {
        return 0x1801;
    }
    if (!(*(u16 *)((u8 *)request0 + 0x12) < w1)) {
        return 0x1806;
    }
    if (!(*((u8 *)request0 + 0x10) < 8)) {
        return 0x17F7;
    }
    if (!(*((u8 *)request0 + 0x14) < 8)) {
        return 0x17FC;
    }
    if (request1 == 0) {
        return 0x181A;
    }
    if (*(s32 *)((u8 *)request1 + 0x8) == 0) {
        return 0x17F2;
    }
    if (*(s32 *)request1 == 0) {
        return 0x17ED;
    }
    w0 = *(u16 *)((u8 *)request1 + 0xE);
    w1 = *(u16 *)((u8 *)request1 + 0xC);
    if (!(w0 < w1)) {
        return 0x1801;
    }
    if (!(*(u16 *)((u8 *)request1 + 0x12) < w1)) {
        return 0x1806;
    }
    if (!(*((u8 *)request1 + 0x10) < 8)) {
        return 0x17F7;
    }
    if (!(*((u8 *)request1 + 0x14) < 8)) {
        return 0x17FC;
    }
    if (request2 == 0) {
        return 0x181A;
    }
    if (*(s32 *)((u8 *)request2 + 0x8) == 0) {
        return 0x17F2;
    }
    if (*(s32 *)request2 == 0) {
        return 0x17ED;
    }
    w0 = *(u16 *)((u8 *)request2 + 0xE);
    w1 = *(u16 *)((u8 *)request2 + 0xC);
    if (!(w0 < w1)) {
        return 0x1801;
    }
    if (!(*(u16 *)((u8 *)request2 + 0x12) < w1)) {
        return 0x1806;
    }
    if (!(*((u8 *)request2 + 0x10) < 8)) {
        return 0x17F7;
    }
    if (!(*((u8 *)request2 + 0x14) < 8)) {
        return 0x17FC;
    }

    *(void **)((u8 *)decoder0 + 0x28) = request0;
    *(void **)((u8 *)decoder1 + 0x28) = request1;
    *(void **)((u8 *)decoder2 + 0x28) = request2;
    if (voice_vu_mode[0] == 3) {
        voice_begin_mode_three(decoder2);
        voice_begin_mode_three(decoder1);
        voice_begin_mode_three(decoder0);
    }
    voice_vu_reload_program();
    voice_decode_three_frames(decoder0, decoder1, decoder2, &sp50, &sp54, 0, 0, 0, &sp58, &sp5C, 0, 0, 0, &sp60, &sp64, 0, 0, 0);
    voice_synthesize_mix(sp50, sp54, sp58, sp5C, sp60, sp64, 0xA0, *(s32 *)request0, *(s32 *)((u8 *)decoder0 + 0x1C), *(s32 *)((u8 *)decoder1 + 0x1C), *(s32 *)((u8 *)decoder2 + 0x1C));
    if (voice_vu_mode[0] == 3) {
        voice_end_mode_three(decoder2);
        voice_end_mode_three(decoder1);
        voice_end_mode_three(decoder0);
    }
    return 0;
}
