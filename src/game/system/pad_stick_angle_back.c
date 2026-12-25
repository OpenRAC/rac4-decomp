#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

// Returns a float from a 30-entry table, the entry picked from frames_back clamped to the table's lower value.
extern s32 main_pad[];

/* Returns the left stick angle that a pad recorded the given number of frames ago, limited to
   the history it has. A null pad means the first pad. */
f32 pad_stick_angle_back(s32 frames_back, void *pad) {
    void *source;
    s32 count;
    s32 index;
    s32 rem;

    if (pad != 0) {
        source = pad;
    } else {
        source = (void *)main_pad;
    }

    count = *(s32 *)((u8 *)source + 0x190);
    index = *(s16 *)((u8 *)source + 0x18E);

    if (count < frames_back) {
        frames_back = count;
    }

    index = index - frames_back;
    index = index + 0x1E;
    rem = index % 30;

    return *(f32 *)((u8 *)source + (rem << 2) + 0x258);
}
