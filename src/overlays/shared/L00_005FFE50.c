#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 snd_dispatch_callbacks(void);
extern void func_00600288(void *, f32);
extern u8 D_003E4E10[];
extern f32 frame_delta_seconds;

// Set bit 1 of byte 7 in each 0x50-byte record of D_003E4E10 (three records) whose byte 8 is nonzero; when apply is set, call func_00600288 with arg0 and `snd_dispatch_callbacks`.
void func_L00_005FFE50(s32 arg0, s32 apply) {
    u8 *record = D_003E4E10;
    u8 *records_end = D_003E4E10 + 0xF0;
    do {
        if (record[8] != 0) {
            record[7] |= 2;
        }
        record += 0x50;
    } while ((s32) record < (s32) records_end);
    if (apply != 0) {
        func_00600288((void *) arg0, frame_delta_seconds);
        snd_dispatch_callbacks();
    }
}
