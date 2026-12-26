#include "common.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct S_6EF9E0 S_6EF9E0;
struct S_6EF9E0 {
    u8 pad[88];
    S_6EF9E0 *next;
};
extern S_6EF9E0 guber_event_pool[];
/* Retail reaches it through $gp ($gp = 0x2259FF). */
S_6EF9E0 *guber_event_free_list = 0;
extern void guber_event_clear(S_6EF9E0 *);

/* PAL: from rac3-decomp's func_L39_00662528 */
void guber_event_pool_init(void) {
    s32 i;
    for (i = 0; i < 256; i++) {
        guber_event_clear(&guber_event_pool[i]);
    }
    for (i = 254; i >= 0; i--) {
        guber_event_pool[i].next = &guber_event_pool[i + 1];
    }
    guber_event_free_list = guber_event_pool;
}
