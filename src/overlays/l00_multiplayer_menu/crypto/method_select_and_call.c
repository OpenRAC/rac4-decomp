/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct DispatchMethod DispatchMethod;
typedef DispatchMethod *(*Type2)(void);

extern void *func_00517808(void);
extern s32 bn_num_bits(void *);
extern Type2 range_table_lookup(s32, s32);

struct DispatchMethod {
    u8 f0[0x18];
    s32 (*f18)(DispatchMethod **, void *, s32, s32, s32);
};

/* When the request code is 1 and flag 1 is clear, first replaces the object's method table with
   one chosen by the bit length of number, then calls the method at offset 0x18. */
s32 method_select_and_call(DispatchMethod **object, void *number, s32 request, s32 flags, s32 a4)
{
    Type2 fallback = *(Type2 *)((u8 *)func_00517808() + 0xC);
    DispatchMethod *table = *object;

    if (request == 1 && table != 0 && !(flags & 1)) {
        Type2 select = range_table_lookup(bn_num_bits(number), 2);

        DispatchMethod *replacement;

        if (select != 0) {
            table = replacement = select();
        } else {
            table = replacement = fallback();
        }
        *object = replacement;
    }

    return table->f18(object, number, request, flags, a4);
}
