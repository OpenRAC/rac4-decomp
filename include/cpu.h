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

/*
 * $gp, as Sony's library code reads and switches it, the same helpers as in rac3-decomp. GCC has no C form for it:
 * $gp is a fixed register.
 * - CpuGetGp(): a copy of $gp in another register, `daddu rd, $gp, $0`.
 * - CpuGp(): $gp itself, for a store of the register, `sw $gp, ...`: a $28 register variable, here only.
 * - CpuSwapGp(p): $gp set to p and its old value returned, the two moves together.
 * - CpuStoreGp(p): $gp stored at p where the code behind it loads its values from memory again.
 * - CpuLoadGp(p), CpuSetGp(p): the switch around a callback whose $gp is in memory, and the way back.
 * - CpuUseGp(p): $gp from memory and nothing kept, in an interrupt handler: the return from the interrupt restores it.
 */
static __inline__ void *CpuGetGp(void) { void *r; __asm__ __volatile__("move %0, $28" : "=r"(r)); return r; }
static __inline__ void *CpuGp(void) { register void *gp __asm__("$28"); return gp; }
static __inline__ void *CpuSwapGp(void *p) {
    void *old;
    __asm__ __volatile__("move %0, $28\n\tmove $28, %1" : "=&r"(old) : "r"(p) : "memory");
    return old;
}
static __inline__ void CpuStoreGp(void **p) { __asm__ __volatile__("sw $28, %0" : "=m"(*p) : : "memory"); }
static __inline__ void *CpuLoadGp(void **p) {
    void *old;
    __asm__ __volatile__("move %0, $28\n\tlw $28, %1" : "=&r"(old) : "m"(*p) : "memory");
    return old;
}
static __inline__ void CpuUseGp(void **p) { __asm__ __volatile__("lw $28, %0" : : "m"(*p)); }
static __inline__ void CpuSetGp(void *p) { __asm__ __volatile__("move $28, %0" : : "r"(p) : "memory"); }

#endif /* CPU_H */
