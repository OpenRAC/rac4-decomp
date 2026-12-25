/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

typedef struct { u32 a; u32 b; } Type1;
extern void func_01EA8B78(Type1 *);
/* Returns the special send address of a connection, or a cleared address when connection is
   null. */
Type1 dme_get_target_address(u8 *connection) {
    Type1 address;
    func_01EA8B78(&address);
    if (connection != NULL) {
        address = *(Type1 *)(connection + 0x410);
    }
    return address;
}
