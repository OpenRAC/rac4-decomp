/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x50];
    s32 (*f50)();
};
struct Type1 {
    char _p0[0x8];
    Type2 *f8;
};

/* Calls the default-timeout method of the connection's protocol. */
void ssl_get_default_timeout(Type1 *ssl) {
    ssl->f8->f50();
}
