/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct KeyNode {
    struct KeyNode *next;
    struct KeyNode *prev;
    char _p8[8];
    s32 field10;
    s32 field14;
    s32 field18;
} KeyNode;

typedef struct {
    KeyNode *head;
    u8 rest[0x100];
} Glob;

extern Glob *dme_key_store;
extern void libc_memset(void *, s32, s32);
extern KeyNode *dme_find_key_node(s32 id);
extern s32 dme_heap_alloc(s32 *out, s64 id);
extern s32 rt_set_context_blocks(s32 arg0, s32 arg1);

/* Adds a key node for id arg0 with value arg1 to the circular registry and loads its default key
   blocks. Returns 0 (also when the id exists) or -1 on allocation failure. */
s32 rt_create_key_context(s32 id, s32 value) {
    s32 new_block;
    KeyNode *node;
    KeyNode *head;
    KeyNode *tail;

    if (dme_find_key_node(id) != 0) {
        return 0;
    }
    dme_heap_alloc(&new_block, 0x30);
    node = (KeyNode *)new_block;
    libc_memset(node, 0, 0x30);
    if (node == 0) {
        return -1;
    }
    node->field14 = value;
    node->field10 = id;
    node->field18 = 0;
    head = dme_key_store->head;
    if (head != 0) {
        tail = head->next;
        node->next = tail;
        tail->prev = node;
    } else {
        dme_key_store->head = node;
    }
    dme_key_store->head->next = node;
    node->prev = dme_key_store->head;
    if (id == -1) {
        rt_set_context_blocks(-1, (s32)dme_key_store + 0x104);
    } else if (id < 0) {
        rt_set_context_blocks(id, (s32)dme_key_store + 4);
    } else {
        rt_set_context_blocks(id, (s32)dme_key_store + 0x84);
    }
    return 0;
}
