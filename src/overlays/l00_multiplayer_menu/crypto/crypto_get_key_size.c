#include "common.h"
#include "names/levels.h"

// Option 1 forwards arg2 as request 0x103 to the object at +0x1C; others return 0x2722.

typedef struct KeyOperation {
    char _p0[0x1C];
    s32 context;
} KeyOperation;

extern s32 crypto_method_query(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* For attribute 1, queries the key method for its size into out and returns the status; other
   attributes return 0x2722. */
s32 crypto_get_key_size(KeyOperation *operation, s32 attribute, s32 out) {
    s32 ret;

    if (attribute == 1) {
        ret = crypto_method_query(operation->context, 0x103, 0, out);
    } else {
        ret = 0x2722;
    }
    return ret;
}
