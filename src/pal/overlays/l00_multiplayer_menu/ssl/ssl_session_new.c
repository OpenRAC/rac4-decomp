/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

#include "pal/l00_hash_table.h"
#include "pal/menu_session.h"
#include "names/pal/core.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Type2 Type2;
typedef struct Type3 Type3;

extern Type3 *ssl_session_ex_data_class;
extern void *libc_memset(void *, s32, s32);
extern void ERR_put_error_pal(s32, s32, s32, const char *, s32);
extern Type2 *ssl_time_new_pal(void);
extern void crypto_new_ex_data(Type3 *, PalMenuSession *, s32 *);

// Allocates a session and initializes its defaults and extension data.
PalMenuSession *ssl_session_new(void)
{
    Type2 *time;
    PalMenuSession *node = crypto_malloc(sizeof(*node));

    if (node == NULL) {
        ERR_put_error_pal(0x14, 0xBD, 0x21, NULL, 0);
        return NULL;
    }

    libc_memset(node, 0, sizeof(*node));
    node->f98 = 1;
    node->fA0 = 0x130;
    time = ssl_time_new_pal();
    node->fC4 = NULL;
    node->fC8 = NULL;
    node->fA8 = time;
    crypto_new_ex_data(ssl_session_ex_data_class, node, &node->fBC);
    return node;
}
