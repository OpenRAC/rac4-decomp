#include "common.h"
#include "names/levels.h"

// Clears bit 1 in field at offset 0xE0
void aim_angles_invalidate(void *arg0) {
    u16 *addr = (u16 *)((u32)arg0 + 0xE0);
    *addr = *addr & 0xFFFD;
}
