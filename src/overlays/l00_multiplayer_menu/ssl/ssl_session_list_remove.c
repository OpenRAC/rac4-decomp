#include "pal/menu_session.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004CBE68 (src/levels/39_multiplayer_menu/L39_004CA568.c, GPL-3.0), the same code in both games. */

/* Unlinks a session from the context's doubly linked session list, handling the head and tail
   cases. Does nothing if the session is not linked. */
void ssl_session_list_remove(PalMenuSessionOwner *ctx, PalMenuSession *session)
{
    PalMenuSession *next_session = session->fC8;
    PalMenuSession *prev_session;
    if (next_session != 0 && (prev_session = session->fC4) != 0) {
        if (next_session == (PalMenuSession *)&ctx->f2C) {
            if (prev_session == (PalMenuSession *)&ctx->f28) {
                ctx->f28 = 0;
                ctx->f2C = 0;
            } else {
                ctx->f2C = prev_session;
                session->fC4->fC8 = next_session;
            }
        } else if (prev_session == (PalMenuSession *)&ctx->f28) {
            ctx->f28 = next_session;
            session->fC8->fC4 = prev_session;
        } else {
            next_session->fC4 = prev_session;
            session->fC4->fC8 = session->fC8;
        }
        session->fC8 = 0;
        session->fC4 = 0;
    }
}
