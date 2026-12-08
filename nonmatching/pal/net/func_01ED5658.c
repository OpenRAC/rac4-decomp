/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
/*
 * PAL near match. SIZE ours 84 / disc 92.
 *
 * The two early status calls use sibling jumps. The last status call also tail-jumps in this draft, while retail calls it and returns locally.
 * 1/4 checked references match at their offsets; 3 displacement or address-pair differences.
 *
 * Reproduce from the clone root after copying this file:
 * python tools/check_func.py --version pal func_01ED5658 nonmatching/pal/net/func_01ED5658.c --diff
 */
#include "common.h"

typedef struct {
    s32 words[12];
} Info;

typedef struct {
    s32 valid;
    s32 failed;
    Info info;
} NetworkStatus;

extern void func_01ED5590(s32);
extern void func_01ED55B0(Info *);

/* Forward valid status data and report its result. */
void func_01ED5658(NetworkStatus *status)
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
    func_01ED5590(1);
}
