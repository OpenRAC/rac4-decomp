/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct MenuNode MenuNode;
struct MenuNode {
    u64 f0;
    u8 *f8;
    char _pC[4];
    s32 f10;
    u8 f14;
    u8 f15;
    char _p16[2];
    MenuNode *f18;
    MenuNode *f1C;
    MenuNode *f20;
    char _p24[4];
};

typedef struct {
    u32 count;
    u32 cap;
    MenuNode *items;
} Type3;

extern s32 ber_node_alloc(Type3 *p, s32 *out);
extern s32 ber_read_header_menu(MenuNode *node, u8 *data, u32 len);

/* Parses BER encoded data into a tree of nodes in the node table, linking parents, siblings and
   children. Stores the bytes used and returns 0 or an error status. */
s32 ber_parse_tree(Type3 *pool, u8 *input, s64 length, u64 *bytes_used) {
    u8 *p = input;
    u8 *end = p + (s32)length;
    u8 *limit = end;
    MenuNode *previous = 0;
    MenuNode *node;
    MenuNode *parent;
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
            f2 = node->f14 & 2;
            f20 = node->f14 & 0x20;
            p += node->f15;
            if (previous_index == -1) {
                previous = 0;
            } else {
                previous = &pool->items[previous_index];
            }
            if (is_child) {
                node->f18 = previous;
                if (previous != 0) {
                    previous->f20 = node;
                    if (!indefinite) {
                        end = previous->f8 + (u32)previous->f0;
                        if (end < previous->f8) {
                            state = 3;
                    goto done;
                        }
                    }
                    indefinite = previous->f14 & 2;
                } else {
                    indefinite = 0;
                }
                node->f1C = 0;
            } else {
                node->f18 = previous->f18;
                node->f1C = 0;
                previous->f1C = node;
            }
            previous = node;
            is_child = 0;
            previous_index = idx;
            if (previous->f10 == 0 && previous->f0 == 0 && (previous->f14 & 0xC0) == 0) {
                state = 2;
                if (indefinite) {
                    previous->f18->f0 = p - previous->f18->f8;
                    break;
                }
                state = 0xB;
                goto done;
            }
            if (f20 && (f2 || node->f0 != 0)) {
                indefinite = f2;
                is_child = 1;
            } else {
                p += (u32)node->f0;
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
            parent = previous->f18;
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
            parent = parent->f18;
            if (parent != 0) {
                indefinite = parent->f14 & 2;
                if (indefinite) {
                    end = limit;
                } else {
                    end = parent->f8 + (u32)parent->f0;
                    if (end < parent->f8) {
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
