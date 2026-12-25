#include "pal/l00_score_state.h"
#include "names/pal/game.h"

typedef struct {
    u8 f0;
    s32 f4;
    s32 f8;
    u8 fC;
    u8 fD;
    ScoreShorts fE;
    u8 f22[8];
    s32 f2C;
    s32 f30;
    s32 f34;
    ScoreEntry f38[4][10];
    ScoreBlock f308;
    ScoreWords f330[12];
    ScoreHalfRow f420[6];
    ScoreBlock f45C;
    ScoreBlock f484;
    ScoreWords f4AC[3];
} ScoreMessage;

extern u8 D_001729D8[];
extern u8 D_00172374[];
void match_finish(s32, s32);

/* Update scores and player slots according to the incoming message type. */
void func_L00_006FBA70(ScoreMessage *message)
{
    s32 i;
    ScoreEntry (*d)[10];
    ScorePayload *p;

    if (message->fC == 0x81) {
    } else if (message->fC == 0x80) {
        D_001729D8[0] = 0x40;
    } else if (message->fC == 0x82) {
        d = D_L00_0036C740.received.fA8;
        for (i = 0; i < 9; i++) {
            d[0][i] = message->f38[0][i];
            d[1][i] = message->f38[1][i];
            d[2][i] = message->f38[2][i];
            d[3][i] = message->f38[3][i];
        }
        p = &D_L00_0036C740.received.f378;
        p->f0 = message->f308;
        p->f28[0] = message->f330[0];
        p->f28[1] = message->f330[1];
        p->f28[2] = message->f330[2];
        p->f28[3] = message->f330[3];
        p->f28[4] = message->f330[4];
        p->f28[5] = message->f330[5];
        p->f28[6] = message->f330[6];
        p->f28[7] = message->f330[7];
        p->f28[8] = message->f330[8];
        p->f28[9] = message->f330[9];
        p->f28[10] = message->f330[10];
        p->f28[11] = message->f330[11];
        p->f118[0] = message->f420[0];
        p->f118[1] = message->f420[1];
        p->f118[2] = message->f420[2];
        p->f118[3] = message->f420[3];
        p->f118[4] = message->f420[4];
        p->f118[5] = message->f420[5];
        p->f154 = message->f45C;
        p->f1A4 = message->f484;
        p->f1CC[0] = message->f4AC[0];
        p->f1CC[1] = message->f4AC[1];
        p->f1CC[2] = message->f4AC[2];
        p->f208 = message->fE;
        D_L00_0036C740.received.f10 = message->f2C;
        D_L00_0036C740.received.f14 = message->f30;
        match_finish(message->f0, message->f34);
    } else {
        D_L00_0036C740.received.f8 = message->fC;
        D_L00_0036C740.received.fC = message->fD;
        D_L00_0036C740.received.f0 = message->f4;
        D_L00_0036C740.received.f4 = message->f8;
        D_00172374[0] = 0;
        for (i = 0; i < 8; i++) {
            D_L00_0036C740.received.f658->f80[i] = message->f22[i];
        }
    }
}
