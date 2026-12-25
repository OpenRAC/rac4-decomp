#include "common.h"
#include "names/resident_data.h"

extern void func_01F04E28(s32);
extern void *web_manager;

/* Passes the word at offset 0x30D0 of the global object to func_01F04E28. */
void func_01EEFA5C(void) {
    func_01F04E28(*(s32 *)((u8 *)web_manager + 0x30D0));
}
