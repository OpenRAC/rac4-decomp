#ifndef PAL_MULTIPLAYER_SEARCH_SCREEN_H
#define PAL_MULTIPLAYER_SEARCH_SCREEN_H

#include "common.h"

typedef struct SearchScreen SearchScreen;

typedef struct {
    u8 pad00[0x140];
    void (*f140)(SearchScreen *);
} SearchScreenMethods;

struct SearchScreen {
    u8 pad00[0x58];
    SearchScreenMethods *f58;
    u8 pad5C[0x210];
    u8 hide;
    u8 pad26D[3];
    s32 generation;
    s32 count;
    s32 ids[64];
    u8 pad378[0x3C0];
    char *names[64];
    u8 pad838[0x62C];
    f32 fE64;
    f32 fE68;
};

#endif
