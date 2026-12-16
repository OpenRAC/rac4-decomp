#ifndef PAL_L00_SCORE_STATE_H
#define PAL_L00_SCORE_STATE_H

#include "pal/score_display.h"

typedef struct { s16 h[9]; } ScoreEntry;
typedef struct { s16 h[10]; } ScoreShorts;
typedef struct { s32 w[5]; } ScoreWords;
typedef struct { s16 h[5]; } ScoreHalfRow;
typedef struct { s32 w[10]; } ScoreBlock;

typedef struct {
    u8 pad0[0x80];
    s32 f80[8];
} ScoreSlots;

typedef struct {
    ScoreBlock f0;
    ScoreWords f28[12];
    ScoreHalfRow f118[6];
    ScoreBlock f154;
    u8 pad17C[0x28];
    ScoreBlock f1A4;
    ScoreWords f1CC[3];
    ScoreShorts f208;
} ScorePayload;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    u8 pad18[0x90];
    ScoreEntry fA8[4][10];
    ScorePayload f378;
    u8 pad594[0xC4];
    ScoreSlots *f658;
} ReceivedScoreState;

typedef union {
    Score display;
    ReceivedScoreState received;
} PalScoreState;

extern PalScoreState D_L00_0036C740;

#endif
