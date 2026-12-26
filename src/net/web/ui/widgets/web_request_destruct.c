/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct WebRequest WebRequest;
struct WebRequest {
    char _p0[0x264];
    void *vtable;
};

void web_request_free(void *);
extern s32 web_request_vtable[];

/* Destructor: sets the virtual table at +0x264 and frees the object when bit 0 of flag is set. */
void web_request_destruct(WebRequest *self, s32 flag) {
    s32 temp_a1;

    temp_a1 = flag & 1;
    self->vtable = web_request_vtable;
    if (temp_a1 != 0) {
        web_request_free(self);
    }
}
