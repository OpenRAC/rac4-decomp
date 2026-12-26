/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type2 {
    char _p0[0x50];
    s32 (*get_default_timeout)();
};
struct Type1 {
    char _p0[0x8];
    Type2 *method;
};

/* Calls the default-timeout method of the connection's protocol. */
s32 ssl_get_default_timeout(Type1 *ssl) {
    return ssl->method->get_default_timeout();
}
