#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_006DD770 (src/levels/39_multiplayer_menu/L39_006DC228.c, GPL-3.0), the same code in both games. */

extern void *mp_session;
extern void *mp_session;
extern void *mp_session;
extern void *mp_session;
extern void *mp_session;
typedef struct {
    s32 x[0x5C / 4];
} NewsTextResult;
typedef struct {
    u8 b0;
    NewsTextResult blk;
} NewsText;
typedef struct {
    char _p0[0x1D];
    u8 b1D;
    char _p1E[0x68 - 0x1E];
    NewsText *f54;
} Type3;
/* Reply callback for the text check: unless replies are suppressed, stores the 0x5C-byte result
   and ends the wait. */
void mp_news_text_reply(NewsTextResult *reply) {
    Type3 *lobby = (Type3 *)mp_session;
    NewsText *news = lobby->f54;
    if (lobby->b1D == 0) {
        news->b0 = 0;
        news->blk = *reply;
    }
}
extern void *mp_session;
extern void *mp_session;
extern void *mp_session;
extern void *mp_session;
extern void *mp_session;
extern void *mp_session;
extern void *mp_session;
extern void *mp_session;
extern void *mp_session;
extern void *mp_session;
extern void *mp_session;
