/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
/*
 * PAL SCES_532.85 near miss. This file is outside the build.
 *
 * Stock verdict: SIZE ours 292 / disc 248.
 *
 * Best p2.c: SIZE 292/248. The scratch reconstruction uses the shared string and diagnostic
 * APIs. Bounds and null checks expand the body: retail logs a null provider result and
 * continues, derives an uncapped copy size from the provider, and immediately dereferences the
 * object returned by 01EEE2DC.
 *
 * PAL method tables at 00170588, 00170638 and 001706F8 bind 01EF989C or 01EFBBC8, the two
 * known direct callers. Slot 0x50 of the first table is 00156BBC, a getter for pointer field
 * 0xB4. The other tables use 01EFC550, returning the inline buffer at request + 0xB8 and
 * logging lengths >= 0x200. The diagnostic can return if handled, and the 01EEE2DC accessor
 * logs missing objects before loading the value again. An exact safe candidate needs caller
 * invariants establishing nonnull provider and response pointers plus input length and storage
 * lifetime. The shared response accessor also needs a consistent pointer-return contract.
 *
 * Reproduce from the clone root:
 * python3 tools/check_func.py --version pal func_01EEF6A8 nonmatching/pal/net/func_01EEF6A8.c --diff
 */
#include "core_string.h"
#include "network_diagnostic.h"
#include "network_string.h"

typedef struct Request Request;
typedef struct {
    char pad0[0x50];
    char *(*f50)(Request *);
    char pad54[4];
    u32 (*f58)(Request *);
    u32 (*f5C)(Request *);
    u32 (*f60)(Request *);
    u32 (*f64)(Request *);
} RequestOps;
struct Request { char pad0[0xB0]; const RequestOps *ops; };
typedef struct Response Response;
typedef struct { char pad0[0x34]; void (*f34)(Response *, char *); } ResponseOps;
struct Response { char pad0[0xD8]; const ResponseOps *ops; };
typedef struct {
    char pad0[0x24];
    s32 f24;
    char pad28[0x88];
    u32 fB0;
    u32 fB4;
    char fB8[0x3000];
    u32 f30B8;
    u32 f30BC;
    Request *f30C0;
} State;

extern char D_0019C400[];
extern s32 func_01EEE2DC(void);

// Copies the request into state and passes its name to the response callback.
void func_01EEF6A8(State *state, Request *request)
{
    char *name;
    u32 status;
    u32 length;
    Response *response;

    state->f24 = 1;
    state->f30C0 = request;
    name = request->ops->f50(request);
    if (name == NULL) {
        func_01F0C090(D_0019C400, 0x57E);
        return;
    }
    status = request->ops->f58(request);
    length = func_0011AB04(name);
    if (length >= sizeof(state->fB8)) {
        length = sizeof(state->fB8) - 1;
    }
    func_01EEDCD0(state->fB8, name, length + 1);
    state->fB0 = request->ops->f5C(request);
    state->fB4 = request->ops->f60(request);
    state->f30BC = status;
    state->f30B8 = request->ops->f64(request);
    response = (Response *)func_01EEE2DC();
    if (response != NULL) {
        response->ops->f34(response, name);
    }
}
