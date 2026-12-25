#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 voice_headset_is_open(void);
extern s32 func_00161778(void);
extern s32 func_00152DB8(s32, void *);
extern s32 func_00161708(s32 arg0, s32 arg1, s32 arg2);
extern char D_2130B0[];
extern char D_21A8B0[];
extern s32 D_21DBFC;
extern s32 D_0021E090;
s32 D_0021E058 = 0;
s32 voice_playback_queued_us = 0;
s32 D_0021E07C = 0;
s32 D_0021E078 = 0;
s32 D_0021E084 = 0;
s32 D_0021E08C = 0;

/* Services the headset: asks which direction is ready, hands it the next part of that ring and,
   for playback, adds the queued duration in microseconds to `voice_playback_queued_us`. */
void func_00161CF0(void) {
    char *buffer;
    s32 direction;
    s32 temp_v1;
    s32 temp_v0_2;
    s32 temp_v1_2;
    s32 temp_a3;
    s32 temp_a2;
    s32 temp_a0;
    s32 temp_a1;
    s32 var_a1;
    s32 size;
    s32 var_v1;
    s32 *temp_v1_3;

    if (voice_headset_is_open() == 0) {
        return;
    }
    if (func_00152DB8(1, &D_21DBFC) == 1) {
        return;
    }
    direction = func_00161778();
    if (direction == -1) {
        return;
    }
    if (direction == 0) {
        temp_v1 = D_0021E058;
        D_0021E058 = 0;
        temp_v0_2 = D_0021E084 - temp_v1;
        D_0021E084 = temp_v0_2;
        if (temp_v0_2 == 0) {
            temp_v1_2 = D_0021E08C + 1;
            if (temp_v1_2 >= 0) {
                var_v1 = ((temp_v1_2 ^ 8) == 0) ? 0 : temp_v1_2;
            } else {
                var_v1 = 8;
            }
            D_0021E08C = var_v1;
            D_0021E084 = 0x140;
        }
        size = D_0021E084;
        buffer = (D_0021E08C * 0x140) + D_21A8B0;
    } else {
        temp_a3 = D_0021E07C;
        temp_v1_3 = &D_0021E058 + D_0021E090;
        temp_a2 = *temp_v1_3;
        *temp_v1_3 = 0;
        temp_a0 = D_0021E078 - temp_a2;
        buffer = (temp_a3 * 0x780) + D_2130B0;
        D_0021E078 = temp_a0;
        if (temp_a0 == 0) {
            temp_a1 = temp_a3 + 1;
            if (temp_a1 >= 0) {
                var_a1 = ((temp_a1 ^ 0x10) == 0) ? 0 : temp_a1;
            } else {
                var_a1 = 0x10;
            }
            D_0021E07C = var_a1;
            D_0021E078 = 0x780;
        }
        size = D_0021E078;
    }
    func_00161708(direction, (s32)buffer, size);
    if (direction == 1) {
        voice_playback_queued_us = voice_playback_queued_us + ((size / 320) * 0x4E20);
    }
}
