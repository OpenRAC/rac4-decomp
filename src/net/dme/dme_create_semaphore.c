/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { s32 f0; s32 max_count; s32 initial_count; s32 fC; s32 f10; s32 f14; } SemaphoreParams;
extern s32 create_sema(SemaphoreParams *);
/* Creates a binary semaphore with one permit for a lock. Returns 0, 2 for null or 0x384 when
   creation fails. */
s32 dme_create_semaphore(u8 *lock) {
    SemaphoreParams params;
    s32 semaphore;
    if (lock == NULL) {
        return 2;
    }
    *(s32 *)(lock + 0x10) = 0;
    params.max_count = 1;
    params.initial_count = 1;
    semaphore = create_sema(&params);
    if (semaphore == -1) {
        return 0x384;
    }
    *(s32 *)(lock + 0xC) = semaphore;
    return 0;
}
