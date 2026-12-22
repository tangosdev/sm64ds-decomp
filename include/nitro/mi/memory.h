#ifndef NITRO_MI_MEMORY_H
#define NITRO_MI_MEMORY_H

/* NitroSDK's mi_memory.c (nitro/mi/memory.h), defined in
 * src/engine/mi/MI_Memory.c, with the SDK's signatures. The parameters stay
 * unnamed, because a named parameter in a declaration costs every C++
 * includer a compiler @NNN number. The SDK spells the sizes u32 and the fill
 * values u16/u32/u8; the plain types here are the same ones, so that the C
 * files that typedef u32 themselves can include this without types.h. */

#ifdef __cplusplus
extern "C" {
#endif

void MIi_CpuClear16(unsigned short, void *, unsigned int);
void MIi_CpuCopy16(const void *, void *, unsigned int);
void MIi_CpuClear32(unsigned int, void *, unsigned int);
void MIi_CpuCopy32(const void *, void *, unsigned int);
void MIi_CpuClearFast(unsigned int, void *, unsigned int);
void MIi_CpuCopyFast(const void *, void *, unsigned int);
void MI_Copy32B(const void *, void *);
void MI_Copy36B(const void *, void *);
void MI_Copy48B(const void *, void *);
void MI_CpuFill8(void *, unsigned char, unsigned int);
void MI_CpuCopy8(const void *, void *, unsigned int);

/* The SDK's public inline wrappers, in its shape: Clear calls Fill, and Fill
 * calls MIi_CpuClear*(data, dest, size).
 *
 * The volatile in the three Fill bodies is a reconstruction workaround, not
 * the SDK's text. The ROM stores the fill value to the stack and loads it back
 * before 249 of its 252 calls to MIi_CpuClear16 / 32 / Fast; the other three
 * are _start's hand-written asm. The spill is in NitroSDK and NitroSystem code
 * (GX_Init, OS_CreateThread, the NNS_Fnd heaps' allocation fill) as well as
 * the game's, so this cartridge's 2004 SDK header produced it. Its real form
 * is unknown: the later public headers (SDK 3.2 in RushRE's Sonic Rush
 * Adventure, pret pokediamond and pmd-sky) compile these same SDK functions
 * without the spill under every flag, pragma and compiler build tried, and
 * only a volatile temporary for the value reproduces it. Replace these bodies
 * if a 2004-era public header turns up.
 *
 * The two-level shape is evidenced: mwcc gives each temporary its stack slot
 * when it expands the inline, a Clear's Fill one level after the direct
 * Fills, and the ROM's slot order agrees (func_02019440's Clear, Fill, Clear
 * and MenuText_ScrollRecordBoard's four fills). */
static inline void MI_CpuFill16(void *dest, unsigned short data, unsigned int size)
{
    volatile unsigned short v = data;
    MIi_CpuClear16(v, dest, size);
}

static inline void MI_CpuClear16(void *dest, unsigned int size)
{
    MI_CpuFill16(dest, 0, size);
}

static inline void MI_CpuFill32(void *dest, unsigned int data, unsigned int size)
{
    volatile unsigned int v = data;
    MIi_CpuClear32(v, dest, size);
}

static inline void MI_CpuClear32(void *dest, unsigned int size)
{
    MI_CpuFill32(dest, 0, size);
}

static inline void MI_CpuFillFast(void *dest, unsigned int data, unsigned int size)
{
    volatile unsigned int v = data;
    MIi_CpuClearFast(v, dest, size);
}

static inline void MI_CpuClearFast(void *dest, unsigned int size)
{
    MI_CpuFillFast(dest, 0, size);
}

static inline void MI_CpuClear8(void *dest, unsigned int size)
{
    MI_CpuFill8(dest, 0, size);
}

/* The SDK spells the copy wrappers as static inline functions too. They are
 * macros here because the ROM's calls evaluate their arguments as a direct
 * call does: an inline MI_CpuCopy16 computes a size expression ahead of the
 * destination (MBi_MakeGameInfo's two mystrlen copies), and the ROM does not. */
#define MI_CpuCopy16(src, dest, size)     MIi_CpuCopy16((src), (dest), (size))
#define MI_CpuCopy32(src, dest, size)     MIi_CpuCopy32((src), (dest), (size))
#define MI_CpuCopyFast(src, dest, size)   MIi_CpuCopyFast((src), (dest), (size))

#ifdef __cplusplus
}
#endif

#endif /* NITRO_MI_MEMORY_H */
