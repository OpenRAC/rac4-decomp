/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(void *, const u8 *);
extern s32 libc_strlen(u8 *);
extern void assert_fail(const char *, s32);
extern u8 str_system[];
extern u8 str_cplugin_manager_cpp[];

// Walks the record blocks of the table at registry; each record `libc_strlen` accepts is looked up, then dispatched through its owner's vtable.
void web_plugin_manager_dispatch_event(void **registry, void *widget, s32 event) {
    s32 fp = 0;
    s32 sp0 = event;
    s32 var_s5;
    s32 var_s6;
    void **var_s1;
    char *temp_v0;
    u8 *temp_s3;
    s32 temp_s7;
    u8 *var_s0;
    void *temp_a0;
    void *fn;

    if (*(s32 *)((char *)registry + 0x28) > 0) {
        var_s1 = registry;
        do {
            var_s6 = 0;
            var_s5 = 0;
loop_3:
            temp_v0 = (char *)*var_s1 + var_s5;
            var_s5 += 0x24;
            temp_s3 = (u8 *)(temp_v0 + 4);
            temp_s7 = *(s32 *)temp_v0;
            if (libc_strlen(temp_s3) != 0) {
                var_s0 = str_system;
                if (widget != NULL) {
                    fn = ((void **)((void **)widget)[0x2C])[0xF];
                    var_s0 = ((u8 *(*)(void *))fn)(widget);
                }
                if (var_s0 == NULL) {
                    assert_fail((const char *)str_cplugin_manager_cpp, 0x45);
                }
                if (libc_strcmp(temp_s3, var_s0) == 0 && temp_s7 == sp0) {
                    temp_a0 = *var_s1;
                    fn = ((void **)((void **)temp_a0)[0x18D])[4];
                    ((void (*)(void *, void *, s32))fn)(temp_a0, widget, sp0);
                }
                var_s6 += 1;
                if (var_s6 < 0x20) {
                    goto loop_3;
                }
            }
            fp += 1;
            var_s1 += 1;
        } while (fp < *(s32 *)((char *)registry + 0x28));
    }
}
