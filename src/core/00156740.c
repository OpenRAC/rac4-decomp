/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"

typedef struct {
    char p0[8];
    void *f8;
} Part;

typedef struct {
    Part f0;
    char pC[0x6C];
    Part f78;
} Type1;

void func_01EF58F4(void *);
extern s32 D_0016FFB8[];
extern s32 D_00170020[];
extern s32 D_00170078[];

/* Ends a base part: its own table, then the object is freed when bit 0 of the flags is set. */
static inline void end_base(Part *part, s32 flags) {
    part->f8 = D_00170020;
    if (flags & 1) {
        func_01EF58F4(part);
    }
}

/* Ends the second part: back to its own table. */
static inline void end_second(Part *part) {
    part->f8 = D_00170078;
}

/* Destructor of the whole object: its own table (D_0016FFB8, the one that names this function), then the second part's
   destructor and the first part's, which put their tables back and free the object. */
void func_00156740(Type1 *object, s32 flags) {
    object->f0.f8 = D_0016FFB8;
    end_second(&object->f78);
    end_base(&object->f0, flags);
}
