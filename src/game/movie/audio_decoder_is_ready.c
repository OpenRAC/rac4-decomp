#include "common.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 state;
    u8 pad8[0x44];
    s32 wanted;
    s32 ready;
} Stream;

/* Says whether enough data is ready: all that is wanted in states 2 and 4, 4096 bytes in state 3, always in the others. */
s32 audio_decoder_is_ready(Stream *p) {
    switch (p->state) {
    case 2:
    case 4:
        return p->ready >= p->wanted;
    case 3:
        return p->ready >= 0x1000;
    }
    return 1;
}
