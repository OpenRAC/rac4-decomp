/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char p0[8];
    void *vtable;
} Part;

typedef struct {
    Part base_part;
    char pC[0x6C];
    Part second_part;
} Type1;

void svsock_free(void *);
extern s32 rtcomm_socket_vtable[];
extern s32 sv_socket_vtable[];
extern s32 sv_socket_interface_vtable[];

/* Ends a base part: its own table, then the object is freed when bit 0 of the flags is set. */
static inline void end_base(Part *part, s32 flags) {
    part->vtable = sv_socket_vtable;
    if (flags & 1) {
        svsock_free(part);
    }
}

/* Ends the second part: back to its own table. */
static inline void end_second(Part *part) {
    part->vtable = sv_socket_interface_vtable;
}

/* Destructor of the whole object: its own table (`rtcomm_socket_vtable`, the one that names this function), then the second part's
   destructor and the first part's, which put their tables back and free the object. */
void rtcomm_socket_destructor(Type1 *object, s32 flags) {
    object->base_part.vtable = rtcomm_socket_vtable;
    end_second(&object->second_part);
    end_base(&object->base_part, flags);
}
