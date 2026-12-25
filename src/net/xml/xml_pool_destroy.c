/* cflags: @ee296 -Os -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Node { char _p0[0x10]; struct Node *f10; } Node;
extern void (*xml_free_func)(void *);
/* Frees every block of a pool chain. */
void xml_pool_destroy(Node *block) {
    while (block != 0) {
        Node *next = block->f10;
        xml_free_func(block);
        block = next;
    }
}
