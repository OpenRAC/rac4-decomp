/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 w[12];
} Info;

typedef struct {
    s32 valid;
    s32 failed;
    Info info;
} NetworkStatus;

extern void func_01ED5590(s32);
extern void func_01ED55B0(Info *);

/* Forward valid status data and report its result. */
void func_01ED5658__pal(NetworkStatus *status)
{
    if (status->failed != 0) {
        func_01ED5590(2);
        return;
    }
    if (status->valid == 0) {
        func_01ED5590(2);
        return;
    }
    func_01ED55B0(&status->info);
    /* Only the two error paths tail-call the status setter. */
    do {
        func_01ED5590(1);
    } while (0);
}
