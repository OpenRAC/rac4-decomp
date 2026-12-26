#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct StreamedMoby StreamedMoby;
struct StreamedMoby {
    char _p0[0x24];
    s32 moby_class;
};

extern s32 streamed_moby_class_number_short_view[];
#define D_1DFC84 (D_1DFC84_[0])

/* Gives a moby the class loaded in the second streamed slot. */
void moby_set_streamed_class(StreamedMoby *moby) {
    moby->moby_class = (s32) streamed_moby_class_number;
}
