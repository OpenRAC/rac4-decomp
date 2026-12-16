/* cflags: @ee29 -O2 -G0 */
#include "common.h"

#include "menu_index.h"

extern void func_L00_004F84C8(s32 group, s32 code, s32 reason, const char *file, s32 line);

/* Look up the selected menu slot's second value. */
s32 func_L00_0051C9C8(u32 index)
{
    MenuIndexQuery query;
    MenuIndexResult *result;

    if (index < 0x8CU) {
        if (index != 0 && D_004A0640[index].active == 0) {
            func_L00_004F84C8(8, 0x66, 0x65, NULL, 0);
            return 0;
        }
        return D_004A0640[index].value;
    }

    if (D_004A1888[0] == NULL) {
        return 0;
    }
    query.kind = 3;
    query.payload = query.payloadData;
    query.index = index;
    result = (MenuIndexResult *)func_L00_004F8BE0(D_004A1888[0], (s32)&query);
    if (result != NULL) {
        return result->entry->value;
    }
    func_L00_004F84C8(8, 0x66, 0x65, NULL, 0);
    return 0;
}
