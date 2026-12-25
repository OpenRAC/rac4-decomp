/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/menu_session.h"
#include "names/pal/levels.h"

// Unlinks an already linked node, then inserts it at the head of the list.
void func_L00_005081E0__pal(PalMenuSessionOwner *owner, PalMenuSession *session)
{
    PalMenuSession *first;

    if (session->fC8 != NULL && session->fC4 != NULL) {
        ssl_session_list_remove(owner, session);
    }

    first = owner->f28;
    if (first == NULL) {
        owner->f28 = session;
        owner->f2C = session;
        session->fC4 = (PalMenuSession *)&owner->f28;
        session->fC8 = (PalMenuSession *)&owner->f2C;
    } else {
        session->fC8 = first;
        first->fC4 = session;
        session->fC4 = (PalMenuSession *)&owner->f28;
        owner->f28 = session;
    }
}
