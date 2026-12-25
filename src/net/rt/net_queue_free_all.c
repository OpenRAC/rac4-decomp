/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

/* Calls func_01EB6428 on queue for each node of the list at queue+0xC, following the link word at +4. */
extern void func_01EB6428(void *, void *);

/* Calls func_01EB6428 on the queue `queue` for each node in its list. */
void net_queue_free_all(s32 *queue) {
    s32 *node;
    s32 *current;

    if (queue != NULL) {
        if (queue[2] != 0 && queue[0] != 0) {
            node = (s32 *)queue[3];
            if (node != NULL) {
                current = node;
                do {
                    func_01EB6428(queue, current);
                    node = (s32 *)node[1];
                    current = node;
                } while (node != NULL);
            }
        }
    }
}
