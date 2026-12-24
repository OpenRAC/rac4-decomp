#ifndef CPU_H
#define CPU_H

/*
 * The EE's ordering, interrupt, cache and system register instructions, which compiled
 * functions of the libraries hold and the compiler has no C form for: inline
 * functions with one instruction each (a macro where a number must be part of it), as in rac1-decomp and rac3-decomp.
 * Functions call these, never write the asm themselves, and only where the disc
 * has the instruction. `volatile`: each must stay, and stay in its place.
 */
static __inline__ void CpuSync(void) { __asm__ __volatile__("sync"); }
static __inline__ void CpuSyncP(void) { __asm__ __volatile__("sync.p"); }
static __inline__ void CpuEnableInt(void) { __asm__ __volatile__("ei"); }
static __inline__ void CpuDisableInt(void) { __asm__ __volatile__("di"); }

/* COP0 Status ($12). */
static __inline__ unsigned int CpuGetStatus(void) {
    unsigned int status;
    __asm__ __volatile__("mfc0 %0, $12" : "=r"(status));
    return status;
}

/* COP0 Count ($9), the cycle counter. */
static __inline__ unsigned int CpuGetCount(void) {
    unsigned int count;
    __asm__ __volatile__("mfc0 %0, $9" : "=r"(count));
    return count;
}

/* cache op, way(line): 0x10 loads the tag of a data cache line into TagLo, 0x14 writes the line back and drops it, 0x16 drops it. */
#define CpuCache(op, way, line) __asm__ __volatile__("cache %0, %1(%2)" : : "i"(op), "i"(way), "r"(line))

/* COP0 TagLo ($28), the tag that cache 0x10 has read. */
static __inline__ unsigned int CpuGetTagLo(void) {
    unsigned int tag;
    __asm__ __volatile__("mfc0 %0, $28" : "=r"(tag));
    return tag;
}

#endif /* CPU_H */
