#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern void flush_cache(s32);
extern s32 snd_dispatch_callbacks(void);
extern void *disc_read_start_methods[];
extern void *disc_read_is_done_methods[];
extern void *disc_read_cancel_methods[];
extern void *disc_read_finish_methods[];
extern s32 disc_read_request_short[];

// Advances the one-slot state machine at `disc_read_request_short` by a frame, adding fparg0 to its accumulator.
void disc_read_update(f32 fparg0) {
    void *temp_s1;
    void *temp_s2;

    snd_dispatch_callbacks();
    if (disc_read_request_short[1] == 0) {
        if (disc_read_request_short[2] & 1) {
            if (((s32 (*)(void *, void *))disc_read_start_methods[disc_read_request_short[5]])((u8 *)disc_read_request_short + 0x20, (u8 *)disc_read_request_short + 0x30) != 0) {
                disc_read_request_short[1] = 1;
                disc_read_request_short[2] = disc_read_request_short[2] & 0xFFFFFFFE;
                *(f32 *)disc_read_request_short = 0.0f;
            } else {
                disc_read_request_short[1] = 3;
            }
        } else if (disc_read_request_short[2] & 4) {
            disc_read_request_short[2] = disc_read_request_short[2] & 0xFFFFFFFB;
        }
    }
    if (disc_read_request_short[1] == 1) {
        *(f32 *)disc_read_request_short = *(f32 *)disc_read_request_short + fparg0;
        if (disc_read_request_short[2] & 4) {
            if (((s32 (*)(void *, void *))disc_read_cancel_methods[disc_read_request_short[5]])((u8 *)disc_read_request_short + 0x20, (u8 *)disc_read_request_short + 0x30) != 0) {
                disc_read_request_short[1] = 4;
            }
            disc_read_request_short[2] = disc_read_request_short[2] & 0xFFFFFFFB;
        } else if (disc_read_request_short[2] & 8) {
            disc_read_request_short[1] = 3;
            disc_read_request_short[2] = disc_read_request_short[2] & 0xFFFFFFF7;
        } else if (((s32 (*)(void *, void *))disc_read_is_done_methods[disc_read_request_short[5]])((u8 *)disc_read_request_short + 0x20, (u8 *)disc_read_request_short + 0x30) != 0) {
            disc_read_request_short[1] = 2;
        }
    }
    if (disc_read_request_short[1] == 2) {
        if (((s32 (*)(void *, void *))disc_read_finish_methods[disc_read_request_short[5]])((u8 *)disc_read_request_short + 0x20, (u8 *)disc_read_request_short + 0x30) != 0) {
            flush_cache(0);
            if (disc_read_request_short[3] != 0) {
                ((void (*)(s32, s32))disc_read_request_short[3])(disc_read_request_short[4], 0);
                disc_read_request_short[1] = 0;
            } else {
                disc_read_request_short[1] = 0;
            }
        } else {
            disc_read_request_short[1] = 0;
            disc_read_request_short[2] = disc_read_request_short[2] | 1;
        }
    }
    if (disc_read_request_short[1] == 4) {
        temp_s1 = (u8 *)disc_read_request_short + 0x20;
        temp_s2 = (u8 *)disc_read_request_short + 0x30;
        if (((s32 (*)(void *, void *))disc_read_is_done_methods[disc_read_request_short[5]])(temp_s1, temp_s2) != 0) {
            if (((s32 (*)(void *, void *))disc_read_finish_methods[disc_read_request_short[5]])(temp_s1, temp_s2) != 0) {
                flush_cache(0);
                if (disc_read_request_short[3] != 0) {
                    ((void (*)(s32, s32))disc_read_request_short[3])(disc_read_request_short[4], 2);
                    disc_read_request_short[1] = 0;
                } else {
                    disc_read_request_short[1] = 0;
                }
            } else {
                disc_read_request_short[1] = 3;
            }
        }
    }
    if (disc_read_request_short[1] == 3) {
        if (disc_read_request_short[3] != 0) {
            ((void (*)(s32, s32))disc_read_request_short[3])(disc_read_request_short[4], 1);
        }
        disc_read_request_short[1] = 0;
    }
}
