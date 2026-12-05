/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004BCC38). */

typedef struct {
    void **b;
    s32 (*comp)(void *, void *);
    unsigned long (*hash)(void *);
    unsigned int num_nodes;
    unsigned int num_alloc_nodes;
    unsigned int p;
    unsigned int pmax;
    char _p1C[4];
    unsigned long up_load;
    unsigned long down_load;
    unsigned long num_items;
    unsigned long num_expands;
    unsigned long num_expand_reallocs;
    unsigned long num_contracts;
    unsigned long num_contract_reallocs;
    unsigned long num_hash_calls;
    unsigned long num_comp_calls;
    unsigned long num_insert;
    unsigned long num_replace;
    unsigned long num_delete;
    unsigned long num_no_delete;
    unsigned long num_retrieve;
    unsigned long num_retrieve_miss;
    unsigned long num_hash_comps;
    int error;
} Type2;

extern void *func_L00_004FACD8(s32);

/* OpenSSL lh_insert, natural form (Type2 is the file's LHASH). */
typedef struct Type3 {
    void *data;
    struct Type3 *next;
    unsigned long hash;
} Type3;

extern void func_L00_004F8CD8(Type2 *);
extern Type3 **func_L00_004F8F78(Type2 *, void *, unsigned long *);

void *func_L00_004F8A38(Type2 *lh, void *data) {
    unsigned long hash;
    Type3 *nn, **rn;
    void *ret;

    lh->error = 0;
    if (lh->up_load <= (lh->num_items * 256 / lh->num_nodes)) {
        func_L00_004F8CD8(lh);
    }
    rn = func_L00_004F8F78(lh, data, &hash);
    if (*rn == 0) {
        if ((nn = (Type3 *)func_L00_004FACD8(sizeof(Type3))) == 0) {
            lh->error++;
            return 0;
        }
        nn->data = data;
        nn->next = 0;
        nn->hash = hash;
        *rn = nn;
        ret = 0;
        lh->num_insert++;
        lh->num_items++;
    } else {
        ret = (*rn)->data;
        (*rn)->data = data;
        lh->num_replace++;
    }
    return ret;
}
