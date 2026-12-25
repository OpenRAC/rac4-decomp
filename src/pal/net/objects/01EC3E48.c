/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/pal/net.h"

extern s32 func_01EC3460(void);
extern s32 func_01EC3498(void);

/* Retrieves the two words stored in a state-8 record under the lock. */
s32 func_01EC3E48__pal(s32 id, u32 *out)
{
    s32 err = func_01EC3460();
    s32 ret;
    NetSession *p;
    if (err != 0)
        return err;
    ret = 2;
    p = (NetSession *)net_session_find(id);
    if (p != 0) {
        ret = 0xCB2D;
        if (p->f8 == 8) {
            ret = 0;
            out[0] = p->f80;
            out[1] = p->f84;
        }
    }
    func_01EC3498();
    return ret;
}
