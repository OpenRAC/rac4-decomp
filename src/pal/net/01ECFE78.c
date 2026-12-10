/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"

typedef struct NetEndpoint NetEndpoint;
typedef struct NetChannel NetChannel;

typedef struct {
    u8 pad00[0x474];
    NetEndpoint *endpoint;
} NetSession;

typedef struct {
    NetSession *session;
    u32 index;
    u32 value;
} NetQueryResult;

typedef struct {
    u8 pad00[0x70];
    s32 (*query)(NetEndpoint *, u8, s32 *);
} NetQueryMethods;

extern NetQueryMethods *D_00167F3C;
extern s32 func_01EA42D8(s32);
extern NetChannel *func_01ED2458(NetSession *);

s32 func_01ECFE78__pal(NetSession *session, u32 index, NetQueryResult *output)
{
    s32 result = 0x17;
    s32 value = 0;

    if (output == NULL) {
        return result;
    }
    output->session = session;
    output->index = index;
    output->value = 0;
    if (session == NULL) {
        return result;
    }
    if (func_01ED2458(session) == NULL) {
        return 0x17;
    }
    result = func_01EA42D8(D_00167F3C->query(session->endpoint, (u8)index, &value));
    output->value = value;
    return result;
}
