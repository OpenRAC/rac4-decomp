#include "common.h"
#include "names/pal/levels.h"

typedef struct Type2 {
    u8 p0[4];
    u32 tag;
    u8 p8[0xD4 - 8];
    struct Type2 *next_free;
} Type2;

typedef struct Type1 {
    u8 p0[8];
    Type2 *free_head;
    u32 next_serial;
} Type1;

/* Pop one free node and stamp its high handle bits, skipping all ones. */
Type2 *net_file_request_alloc(Type1 *arg0)
{
    Type2 *node = arg0->free_head;
    u32 stamp;
    if (node != NULL) {
        arg0->free_head = node->next_free;
        node->next_free = NULL;
        stamp = arg0->next_serial++;
        node->tag = (node->tag & 0xFFF) | (stamp << 12);
        if (node->tag == 0xFFFFFFFF) {
            u32 stamp2 = arg0->next_serial++;
            node->tag = (node->tag & 0xFFF) | (stamp2 << 12);
        }
    }
    return node;
}
