/* cflags: @ee32-040921 -O2 -G0 */
#include "net_session.h"
#include "names/pal/net.h"

extern s32 func_01EC3460(void);
extern s32 func_01EC3498(void);
extern s32 rt_socket_handle(s32, s32 *);

/* Looks up a record and reads the nested result under the lock. */
s32 func_01EC4290__pal(s32 id, s32 *out)
{
    s32 err = func_01EC3460();
    s32 ret;
    NetSession *p;
    if (err != 0)
        return err;
    p = (NetSession *)net_session_find(id);
    if (p == 0 || out == 0)
        goto missing;
    if (p->f9C != 0)
        goto read_result;
    ret = 2;
unlock:
    func_01EC3498();
    return ret;
read_result:
    ret = rt_socket_handle(p->f9C->f1C, out);
    goto unlock;
missing:
    ret = 2;
    goto unlock;
}
