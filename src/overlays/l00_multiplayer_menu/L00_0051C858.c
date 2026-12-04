/* cflags: @ee29 -O2 -G0 */
#include "menu_index.h"

extern s32 func_L00_004F84C8(s32, s32, s32, s32, s32);

void * func_L00_0051C858(u32 index)
{
    MenuIndexQuery query;
    MenuIndexResult *result;

    if (index < 0x8CU) {
        if (index != 0 && D_004A0640[index].active == 0) {
            func_L00_004F84C8(8, 0x67, 0x65, 0, 0);
            return 0;
        }
        return &D_004A0640[index];
    }

    if (D_004A1888[0] == NULL) {
        return 0;
    }
    query.kind = 3;
    query.payload = query.payloadData;
    query.index = index;
    result = (MenuIndexResult *)func_L00_004F8BE0(D_004A1888[0], (s32)&query);
    if (result != NULL) {
        return result->entry;
    }
    func_L00_004F84C8(8, 0x67, 0x65, 0, 0);
    return 0;
}
