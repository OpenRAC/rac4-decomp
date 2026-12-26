/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void lh_free(void *arg0);
extern void lh_doall(void *a1, void *a2);
extern void sk_free(void *);
extern void obj_name_cleanup_entry(void);
extern s32 obj_name_cleanup_type[];
extern s64 *obj_name_table[];
extern void *obj_name_cmp_funcs[];
extern void *obj_name_hash_funcs[];
extern void *obj_name_free_funcs[];

/* Removes the registered names of one type; with a negative type, all of them and the tables. */
void obj_name_cleanup(s32 arg0) {
    s64 *p;
    s64 saved;

    p = obj_name_table[0];
    if (p != 0) {
        saved = p[5];
        obj_name_cleanup_type[0] = arg0;
        p[5] = 0;
        lh_doall(p, (void *)obj_name_cleanup_entry);
        if (arg0 < 0) {
            lh_free(obj_name_table[0]);
            sk_free(obj_name_hash_funcs[0]);
            sk_free(obj_name_cmp_funcs[0]);
            sk_free(obj_name_free_funcs[0]);
            obj_name_table[0] = 0;
            obj_name_hash_funcs[0] = 0;
            obj_name_cmp_funcs[0] = 0;
            obj_name_free_funcs[0] = 0;
        } else {
            obj_name_table[0][5] = saved;
        }
    }
}
