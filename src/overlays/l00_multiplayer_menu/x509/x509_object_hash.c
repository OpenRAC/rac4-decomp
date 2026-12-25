#include "common.h"
#include "names/levels.h"

// For type 1, `X509_NAME_hash`(func_L00_00508600(+0x4)); else 0.

typedef struct Type1 {
    s32 f0;
    s32 f4;
} Type1;

extern s32 func_L00_00508600(s32 arg0);
extern s32 X509_NAME_hash(s32 arg0);

/* Returns the subject name hash of a stored certificate object, or 0 for other object types. */
s32 x509_object_hash(Type1 *object) {
    if (object->f0 != 1) {
        return 0;
    }
    return X509_NAME_hash(func_L00_00508600(object->f4));
}
