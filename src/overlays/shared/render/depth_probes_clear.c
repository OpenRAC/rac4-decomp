#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void func_005BCAE0(void *p, s32 v, s32 n);
extern s32 depth_probes[];
extern s32 depth_probe_pending_count;

// Clears the 0x600-byte table at 0x23C030 and zeroes the counter at 0x222230.
void depth_probes_clear(void) {
    func_005BCAE0(depth_probes, 0, 0x600);
    depth_probe_pending_count = 0;
}
