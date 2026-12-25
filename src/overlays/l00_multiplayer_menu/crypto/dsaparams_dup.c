#include "common.h"
#include "names/levels.h"

extern void func_L00_0051B2A8(void);
extern void d2i_dsa_params(void);
extern void ASN1_dup(void *, void *, void *);

/* Returns an independent copy of DSA parameters made through an ASN.1 encode and decode. */
void dsaparams_dup(void *params) {
    ASN1_dup(func_L00_0051B2A8, d2i_dsa_params, params);
}
