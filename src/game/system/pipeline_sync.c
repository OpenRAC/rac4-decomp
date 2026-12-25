#include "common.h"
#include "cpu.h"
#include "names/game.h"

/* Waits until the pipeline is empty. */
void pipeline_sync(void) {
    CpuSyncP();
}
