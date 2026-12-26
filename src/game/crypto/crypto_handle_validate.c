#include "pal/menu_record_validation.h"
#include "names/game.h"
#include "names/game_data.h"
extern char crypto_handle_signature[];
static __inline__ int eq(Node *a, Node *b) { return a == b; }
/* Returns 0 when node is a live cipher context (it points to itself and holds the expected
   marker), otherwise 0x204. */
int crypto_handle_validate(Node *node) {
    Node *self_pointer;
    if (!node) goto error;
    self_pointer = node->self;
    if (!eq(self_pointer, node)) goto error;
    if (self_pointer->value == crypto_handle_signature) node = 0;
    else error: node = (Node *)0x204;
    return (int)node;
}
