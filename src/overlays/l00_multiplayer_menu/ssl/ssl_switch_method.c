/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_004C4908 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


typedef struct V_004C4908 {
    s32 id;
    s32 (*create)(void *);
    void (*f8)(void *);
    void (*free)(void *);
} V_004C4908;
typedef struct {
    char _p0[8];
    V_004C4908 *method;
} C_004C4908;

/* Changes the connection's method. When the protocol version differs, frees the old state and
   creates the new one. Then runs the method's clear slot and returns the creation result (1
   otherwise). */
s32 ssl_switch_method(C_004C4908 *ssl, V_004C4908 *method) {
    s32 ret = 1;

    if (ssl->method != method) {
        if (ssl->method->id == method->id) {
            ssl->method = method;
        } else {
            ssl->method->free(ssl);
            ssl->method = method;
            ret = method->create(ssl);
        }
    }
    ssl->method->f8(ssl);
    return ret;
}
