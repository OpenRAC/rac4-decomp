#include "common.h"
#include "names/levels.h"

// For type 1, `X509_NAME_hash`(`x509_get_subject_name`(+0x4)); else 0.

typedef struct X509Object {
    s32 object_type;
    s32 certificate;
} X509Object;

extern s32 x509_get_subject_name(s32 arg0);
extern s32 X509_NAME_hash(s32 arg0);

/* Returns the subject name hash of a stored certificate object, or 0 for other object types. */
s32 x509_object_hash(X509Object *object) {
    if (object->object_type != 1) {
        return 0;
    }
    return X509_NAME_hash(x509_get_subject_name(object->certificate));
}
