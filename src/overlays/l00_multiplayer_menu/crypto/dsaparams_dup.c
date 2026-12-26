#include "common.h"
#include "names/levels.h"

extern void i2d_dsa_params(void);
extern void d2i_dsa_params(void);
extern void ASN1_dup(void *, void *, void *);

/* Returns an independent copy of DSA parameters made through an ASN.1 encode and decode. */
void dsaparams_dup(void *params) {
    ASN1_dup(i2d_dsa_params, d2i_dsa_params, params);
}
