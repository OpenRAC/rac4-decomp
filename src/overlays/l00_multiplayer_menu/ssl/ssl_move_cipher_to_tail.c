#include "common.h"
#include "names/levels.h"
/* Moves a node of the doubly linked cipher list to its tail, updating the head and tail
   pointers. */
void ssl_move_cipher_to_tail(void **head, void *node, void **tail) {
    void *prev;
    void *next;

    if (node != *tail) {
        if (node == *head) {
            *head = (*(void **)((u8 *)(node) + 0xC));
        }
        prev = (*(void **)((u8 *)(node) + 0x10));
        if (prev != NULL) {
            (*(void **)((u8 *)(prev) + 0xC)) = (void *) (*(void **)((u8 *)(node) + 0xC));
        }
        next = (*(void **)((u8 *)(node) + 0xC));
        if (next != NULL) {
            (*(void **)((u8 *)(next) + 0x10)) = (void *) (*(void **)((u8 *)(node) + 0x10));
        }
        (*(void **)((u8 *)(*tail) + 0xC)) = node;
        (*(void **)((u8 *)(node) + 0x10)) = (void *) *tail;
        (*(void **)((u8 *)(node) + 0xC)) = NULL;
        *tail = node;
    }
}
