#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct GuberEvent GuberEvent;
struct GuberEvent {
    u8 pad[88];
    GuberEvent *next;
};
extern GuberEvent guber_event_pool[];
GuberEvent *guber_event_free_list = 0;
extern void guber_event_clear(GuberEvent *);

/* from rac3-decomp's func_L39_00662528 */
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
