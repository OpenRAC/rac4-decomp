#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void ssl2_init_base_method(void);
extern char ssl2_base_method_data[];

/* Initializes the SSLv2 method table and returns it. */
void *ssl2_base_method(void) {
    ssl2_init_base_method();
    return ssl2_base_method_data;
}
