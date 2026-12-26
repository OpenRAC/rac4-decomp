#include "common.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad00[0x18];
    s32 f18;
} Record;

/* Returns the word at +0x18, which in a type-7 guber is its moby. */
s32 guber_type7_get_moby(Record *record) {
    return record->f18;
}
