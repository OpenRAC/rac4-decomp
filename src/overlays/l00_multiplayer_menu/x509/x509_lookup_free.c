/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* C adapted from rac3 func_L39_00505DD0 (L39); names from relocations vs retail. */
#include "common.h"
#include "names/levels.h"


extern void crypto_free(void *);

typedef struct S_00505D50 S_00505D50;

typedef struct {
    s32 f0;
    s32 (*init)(S_00505D50 *);
} T_00505D50;

struct S_00505D50 {
    s32 f0;
    s32 f4;
    T_00505D50 *type;
    s32 fC;
    s32 f10;
};

typedef struct S_00505DD0 S_00505DD0;
typedef struct {
    s32 f0;
    s32 (*init)(S_00505DD0 *);
    void (*free)(S_00505DD0 *);
} T_00505DD0;
struct S_00505DD0 {
    s32 f0;
    s32 f4;
    T_00505DD0 *type;
};

/* Releases a lookup object: calls its type release handler if present, then frees it. Null is
   ignored. */
void X509_LOOKUP_free(S_00505DD0 *lookup) {
    if (lookup == 0) {
        return;
    }
    if (lookup->type != 0 && lookup->type->free != 0) {
        lookup->type->free(lookup);
    }
    crypto_free(lookup);
}
