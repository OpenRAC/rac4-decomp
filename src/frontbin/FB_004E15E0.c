/* cflags: -Wuninitialized */
#include "common.h"

typedef struct {
    u32 first;
    u8 gap[44];
    u32 saved;
    u32 clear;
} GlobalView;
extern GlobalView D_001DFA70;

typedef struct {
    u32 first;
    u32 second;
    u8 tail[8];
} Record;
extern Record D_00323480[];

/* Clears the first two words of 64 records, copies the first word at D_001DFA70 to its saved
   slot and zeroes the slot after it. Returns -1. */
s32 func_FB_004E15E0(void) {
    Record *entry = D_00323480;
    s32 remaining = 63;

    D_001DFA70.clear = 0;
    D_001DFA70.saved = D_001DFA70.first;
    do {
        entry->first = 0;
        remaining--;
        entry->second = 0;
        entry++;
    } while (remaining >= 0);
    return remaining;
}
