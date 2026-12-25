/* cflags: @ee32-040921 -O2 -G8 */
#include "net_session.h"
#include "names/net.h"

extern s32 func_01EC3460();
extern s32 func_01EC3498();

/* Under the lock, sets the word at +0x40 of both of the session's links. Returns 2 for an
   unknown session. */
s32 func_01EC40C8(s32 index, s32 value)
{
    s32 session = func_01EC3460();
    s32 result;
    u32 i;
    s32 *link_slot;

    if (session != 0) {
        return session;
    }
    result = 2;
    session = net_session_find(index);
    if (session != 0) {
        link_slot = (s32 *)(session + 0x94);
        i = 0;
        do {
            if (*link_slot != 0) {
                *(s32 *)(*link_slot + 0x40) = value;
            }
            link_slot++;
            i++;
        } while (i < 2);
        result = 0;
    }
    func_01EC3498();
    return result;
}
