/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct BerNode BerNode;
struct BerNode {
    u64 content_length;
    u8 *content;
    char _pC[4];
    s32 tag;
    u8 flags;
    u8 header_size;
    char _p16[2];
    BerNode *parent;
    BerNode *next_sibling;
    BerNode *first_child;
    char _p24[4];
};

typedef struct {
    u32 count;
    u32 cap;
    BerNode *items;
} BerNodePool;

extern s32 ber_node_alloc(BerNodePool *p, s32 *out);
extern s32 ber_read_header_menu(BerNode *node, u8 *data, u32 len);

/* Parses BER encoded data into a tree of nodes in the node table, linking parents, siblings and
   children. Stores the bytes used and returns 0 or an error status. */
s32 ber_parse_tree(BerNodePool *pool, u8 *input, s64 length, u64 *bytes_used) {
    u8 *p = input;
    u8 *end = p + (s32)length;
    u8 *limit = end;
    BerNode *previous = 0;
    BerNode *node;
    BerNode *parent;
    s32 state = 1;
    s32 indefinite = 0;
    s32 is_child = 1;
    s32 previous_index = -1;
    s32 idx;
    s32 f20;
    s32 f2;

    for (;;) {
        switch (state) {
        case 1:
            state = ber_node_alloc(pool, &idx);
            if (state != 0) {
                goto done;
            }
            node = &pool->items[idx];
            state = ber_read_header_menu(node, p, end - p);
            if (state != 0) {
                goto done;
            }
            f2 = node->flags & 2;
            f20 = node->flags & 0x20;
            p += node->header_size;
            if (previous_index == -1) {
                previous = 0;
            } else {
                previous = &pool->items[previous_index];
            }
            if (is_child) {
                node->parent = previous;
                if (previous != 0) {
                    previous->first_child = node;
                    if (!indefinite) {
                        end = previous->content + (u32)previous->content_length;
                        if (end < previous->content) {
                            state = 3;
                    goto done;
                        }
                    }
                    indefinite = previous->flags & 2;
                } else {
                    indefinite = 0;
                }
                node->next_sibling = 0;
            } else {
                node->parent = previous->parent;
                node->next_sibling = 0;
                previous->next_sibling = node;
            }
            previous = node;
            is_child = 0;
            previous_index = idx;
            if (previous->tag == 0 && previous->content_length == 0 && (previous->flags & 0xC0) == 0) {
                state = 2;
                if (indefinite) {
                    previous->parent->content_length = p - previous->parent->content;
                    break;
                }
                state = 0xB;
                goto done;
            }
            if (f20 && (f2 || node->content_length != 0)) {
                indefinite = f2;
                is_child = 1;
            } else {
                p += (u32)node->content_length;
                if (p < input) {
                    state = 3;
                    goto done;
                }
            }
            if (end < p) {
                state = 2;
                    goto done;
            }
            state = p == end ? 2 : 1;
            if (f2 && !f20) {
                state = 0xC;
                    goto done;
            }
            break;
        case 2:
            parent = previous->parent;
            is_child = 0;
            previous_index += parent - previous;
            previous = parent;
            if (parent == 0) {
                state = 0;
                if (bytes_used != 0) {
                    *bytes_used = p - input;
                }
                goto done;
            }
            parent = parent->parent;
            if (parent != 0) {
                indefinite = parent->flags & 2;
                if (indefinite) {
                    end = limit;
                } else {
                    end = parent->content + (u32)parent->content_length;
                    if (end < parent->content) {
                        state = 3;
                        goto done;
                    }
                }
            } else {
                indefinite = 0;
                end = limit;
            }
            if (end < p) {
                state = 2;
                goto done;
            }
            state = end == p ? 2 : 1;
            break;
        }
    }
done:
    return state;
}
