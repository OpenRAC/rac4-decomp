/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; } Type1;
extern s32 func_00126BA0(Type1 *);
/* Creates a binary semaphore with one permit for a lock. Returns 0, 2 for null or 0x384 when
   creation fails. */
s32 dme_create_semaphore(u8 *lock) {
    Type1 params;
    s32 semaphore;
    if (lock == NULL) {
        return 2;
    }
    *(s32 *)(lock + 0x10) = 0;
    params.f4 = 1;
    params.f8 = 1;
    semaphore = func_00126BA0(&params);
    if (semaphore == -1) {
        return 0x384;
    }
    *(s32 *)(lock + 0xC) = semaphore;
    return 0;
}
