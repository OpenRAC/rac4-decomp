#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    s32 state;
    u8 p4[4];
    s32 remaining;
    s32 timestamp;
} NetFileRequest;

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);

static inline void update_remaining(NetFileRequest *object, s32 state)
{
    if (object->state == state || object->state == state + 6) {
        --object->remaining;
    } else {
        object->remaining = 0;
    }
}

/* Sets a file request's state. Entering states 2 to 7 counts down the retries when it repeats
   the same operation and clears them otherwise; entering a waiting state 8 to 13 stamps the
   time. */
void net_file_request_set_state(NetFileRequest *request, s32 state)
{
    switch (state) {
        case 0:
        case 1:
            break;
        case 3:
            update_remaining(request, 3);
            break;
        case 4:
            update_remaining(request, 4);
            break;
        case 5:
            update_remaining(request, 5);
            break;
        case 6:
            update_remaining(request, 6);
            break;
        case 7:
            update_remaining(request, 7);
            break;
        case 2:
            update_remaining(request, 2);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            request->timestamp = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
            break;
        default:
            state = 0;
            break;
    }
    request->state = state;
}
