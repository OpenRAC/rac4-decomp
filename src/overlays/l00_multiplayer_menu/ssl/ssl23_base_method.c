/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004BFB18 */

typedef struct Type1 Type1;

extern Type1 ssl23_client_method_data;
extern void ssl23_init_method(void);

/* Initializes the connection method storage and returns its address. */
Type1 *ssl23_base_method(void)
{
    ssl23_init_method();
    return &ssl23_client_method_data;
}
