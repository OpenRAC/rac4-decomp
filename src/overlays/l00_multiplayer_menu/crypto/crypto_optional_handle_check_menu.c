#include "common.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct NodeResource {
    void (*release)(struct NodeResource *);
} NodeResource;

typedef struct Node {
    char pad00[0x14];
    char state[0x14];
    NodeResource *resource;
    char pad2C[4];
    void *value;
    struct Node *self;
} Node;

s32 crypto_handle_validate(Node *node);

// A missing optional node is valid. Translate the validator error for an invalid node.
s32 crypto_optional_handle_check_menu(Node *arg0) {
    s32 result = 0;
    if (arg0 != NULL) {
        result = crypto_handle_validate(arg0) == 0 ? 0 : 0x21B;
    }
    return result;
}
