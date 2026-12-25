/* cflags: @ee29 */
#include "common.h"
#include "names/levels.h"

extern void crypto_free(void *);
typedef struct Type1 Type1;
struct Type1 { s32 f0; Type1 *f4; };
typedef struct { Type1 **f0; s32 f4,f8; u32 fC; } Type2;
/* Releases chained entries, the table, and its owner. */
void func_L00_004F89B0(Type2 *p) {
    u32 i;
    for (i=0; i<p->fC; i++) {
        Type1 *item=p->f0[i];
        while (item) {
            Type1 *next=item->f4;
            crypto_free(item);
            item=next;
        }
    }
    crypto_free(p->f0);
    crypto_free(p);
}
