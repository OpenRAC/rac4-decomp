/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/levels.h"
extern void func_004FAD28(void *);
extern void crypto_attrs_free(void *);
/* Runs the method's cleanup, frees the context's attributes and frees the context itself if flag
   bit 0 is set. */
void crypto_method_ctx_free(void *object) {
    u8 *p = object;
    u8 *method = *(u8 **)p;
    void (*cleanup)(void);
    if (method != 0) {
        cleanup = *(void (**)(void))(method + 4);
        cleanup();
    }
    if (*(void **)(p + 4) != 0) crypto_attrs_free(*(void **)(p + 4));
    if ((*(s32 *)(p + 0xC) & 1) == 0) return;
    func_004FAD28(object);
}
