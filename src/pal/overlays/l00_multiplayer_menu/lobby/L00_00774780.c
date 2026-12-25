#include "request_status.h"
#include "pal/global_002234A4.h"
#include "pal/profile_001721E0.h"
#include "pal/l00_request_header.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    u16 operation;
    u8 pad02[0x13];
    char name[0x13];
    s32 option;
} Request;

typedef struct {
    u8 pad00[0x10];
    s32 result;
    s32 previousResult;
    u8 pad18[0x4C];
    char *name;
} Context;

extern char *libc_strcpy(void *, void *);
extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 net_send_request_1_2f(void *, void *, s32);
extern void func_0015D200(void);

s32 func_L00_00774780(u8 *state)
{
    Request request;
    s32 ok;
    Context *context;

    ok = 1;
    context = D_002234A4;
    *(s32 *)(state + 0xF94) = 0;
    request.operation = D_L00_002218C8[0];
    libc_strcpy(request.name, context->name);
    request.option = D_001721E0.region20.words.f124;
    state[0x12] = 1;
    *(s32 *)(state + 0x18) = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
    net_set_last_result(net_send_request_1_2f(&request, (void *)func_0015D200, 0));
    if (func_0015B558() != 0) {
        context->result = 0x39;
        if (context->previousResult == 0)
            context->previousResult = 0x39;
        ok = 0;
    }
    return ok;
}
