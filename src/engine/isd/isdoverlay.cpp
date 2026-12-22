//cpp
/* isdoverlay.c: the IS-NITRO debugger's overlay table, from Nintendo's
 * IS-Debugger SDK. It is the only source file the ROM names. The string
 * "isdoverlay.c" at 0x020868fc is the FILE argument of every assert here,
 * and the assert expressions after it (0x0208690c..0x02086a30) give the
 * field and parameter names this file uses: m_header.m_nInfoCount,
 * m_info[i].m_VMA, m_info[i].m_SIZE, nVMA, nIndex and nWrapSize.
 *
 * The debugger keeps two tables, one for each processor, and data_020a9ec0
 * points at them. Only the two editors here read that pointer. The game's FS_LoadOverlayImage
 * copy (0x02018b64) records each overlay it loads with _ISDbgLib_RegistOverlayInfo, and
 * FS_EndOverlay removes it again with _ISDbgLib_UnregistOverlayInfo.
 *
 * Why these six functions are one file:
 * - mwccarm emits .text in reverse source order, and the assert line
 *   numbers agree: func_0206d940 asserts at line 0x42, func_0206d8c4 at
 *   0x55, _ISDbgLib_RegistOverlayInfo at 0x121..0x151 and _ISDbgLib_UnregistOverlayInfo at
 *   0x1a9..0x1ca. In ROM order these functions run cf98, d32c, d8c4, d940.
 * - The two editors are the only callers of the other four, and the
 *   isdoverlay.c strings are referenced from these six functions and
 *   nowhere else.
 * - Bottom edge: func_0206cf7c tests the debugger flags word for the
 *   print helpers below it. It asserts nothing and nothing here calls it.
 *   Top edge: func_0206d9cc and func_0206da18 are the hand-written IRQ
 *   primitives. CP15 starts at 0x0206da64.
 *
 * The cartridge has .exceptix records for all six functions
 * (0x0207385c..0x02073898), so the original file was built with
 * exceptions on. `#pragma exceptions on` is left out on purpose. rombuild
 * isolates a text-only multi-symbol object like this one and refuses any
 * section other than .text, the same refusal that keeps the pragma out of
 * NMWException.cpp. Without the pragma the records stay ROM bytes. The
 * .text is the same either way.
 *
 * The ROM calls the file .c. This one is .cpp because the shared headers
 * it uses (cstd.h's cstd::__assert, CP15.h's inlines) are C++. The extern
 * "C" block keeps the address names unmangled.
 */
#include "types.h"
#include "CP15.h"
#include "cstd.h"
#include "isdbglib.h"

/* Both editors need these in force: measured, dropping the two opt offs
 * resizes _ISDbgLib_UnregistOverlayInfo and _ISDbgLib_RegistOverlayInfo outright. mwccarm applies a
 * pragma's final state to the whole file, so they cover the four helpers as
 * well, and the helpers compile the same with them. optimize_for_size is the
 * reason func_0206d8c4 and func_0206d940 enter their loops at the test. */
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma optimize_for_size on

/* The table updates below are plain `+=`, `-=` and `&=` on the fields; the
 * (int *) casts they used to go through (LM / LM2, one of them laundering the
 * address through a 64-bit integer) made no difference to the object and are
 * gone. EB(t, n) is entry n of table t, reached as entry 0 of a table based n
 * entries further on; that one is load-bearing -- spelling those updates
 * `t->m_info[n]` instead costs _ISDbgLib_UnregistOverlayInfo ten words and resizes
 * _ISDbgLib_RegistOverlayInfo, so it is the form the ROM's address arithmetic takes. */
#define EB(t, n) ((struct OverlayTable *)((char *)(t) + ((n) << 4)))

namespace IRQ {
void SetFIQState(bool);
void SetIRQState(bool);
}

extern "C" {

struct OverlayInfo {
    u32 m_VMA;     /* load address */
    u32 romOffset; /* FS_LoadOverlayImage passes the overlay's ROM offset */
    u32 m_SIZE;
    u32 unused; /* zeroed on insert, never read */
};

/* An entry copied whole. C copies any struct with an ldm/stm block move,
 * and so does C++ for a class whose only member is an array. A class of
 * scalar members C++ copies member by member instead (notes/cpp-class-form.md).
 * The block move's register pressure is what gives _ISDbgLib_UnregistOverlayInfo and
 * _ISDbgLib_RegistOverlayInfo their 0x1c- and 0x44-byte frames. Copied as an
 * OverlayInfo, the same source compiles with 0x14 and 0x34, three
 * instructions short in each.
 * Kept (#821 r71): OverlayInfo gives the short frames above. The ROM unit
 * is isdoverlay.c, but this file includes C++ headers, so it cannot be built
 * as C for C's block move. */
struct OverlayInfoWords {
    u32 w[4];
};

inline void CopyInfo(struct OverlayInfo *d, const struct OverlayInfo *s) {
    *(struct OverlayInfoWords *)d = *(const struct OverlayInfoWords *)s;
}

/* The tag names are coined. The asserts name only m_header,
 * m_nInfoCount and m_info. */
struct OverlayTableHeader {
    u32 m_nInfoCount;
    int lock;  /* swp lock word, taken with 0x80 and released with 0 */
    int flags; /* bit 1 is set while an edit is in progress */
    int pad;
};

struct OverlayTable {
    struct OverlayTableHeader m_header;
    struct OverlayInfo m_info[1];

    void func_0206d940(u32 nIndex);
    void func_0206d8c4(u32 nIndex);
};

struct SavedIntState {
    u32 irqState;
    u32 fiqState;
    u32 mpuRegion7;

    void func_0206d890();
    void func_0206d868() const;
};

extern struct OverlayTable *data_020a9ec0[2];
extern const char data_020868fc[0x15c]; /* the assert strings, starting "isdoverlay.c" */
extern const char data_0208690c;
extern const char data_0208692c;
extern const char data_0208696c;
extern const char data_0208698c;
extern const char data_020869bc[32];
extern const char data_020869dc[44];
extern const char data_02086a08[40];
extern const char data_02086a30[40];

extern int func_0206da18(void); /* IRQ::SetIRQState(false) entry */
extern int func_0206d9cc(void); /* IRQ::SetFIQState(false) entry */
extern u32 func_0206dab4(u32 value, void *lock);

/* Open a gap at nIndex: move entries nIndex.. up one and count one more. */
void OverlayTable::func_0206d940(u32 nIndex) {
    unsigned int n;
    int i;
    if (nIndex > this->m_header.m_nInfoCount) {
        cstd::__assert(data_020868fc, 66, data_02086a30, 1);
    }
    n = this->m_header.m_nInfoCount;
    if (n - nIndex != 0) {
        for (i = (int)n - 1; i >= (int)nIndex; i--)
            CopyInfo(&this->m_info[i + 1], &this->m_info[i]);
    }
    this->m_header.m_nInfoCount++;
}

/* Delete entry nIndex: move the entries above it down one. */
void OverlayTable::func_0206d8c4(u32 nIndex) {
    unsigned int n;
    if (nIndex >= this->m_header.m_nInfoCount) {
        cstd::__assert(data_020868fc, 85, data_02086a08, 1);
    }
    this->m_header.m_nInfoCount--;
    for (n = this->m_header.m_nInfoCount; nIndex < n; nIndex++)
        CopyInfo(&this->m_info[nIndex], &this->m_info[nIndex + 1]);
}

/* Disable IRQ and FIQ, and open MPU data region 7 (0x02600029) for the
 * edit. Saves all three previous states for func_0206d868. */
void SavedIntState::func_0206d890() {
    this->irqState = func_0206da18();
    this->fiqState = func_0206d9cc();
    this->mpuRegion7 = CP15::MPUGetDataRegion7();
    CP15::MPUDataRegion7(0x02600029);
}

/* Put back what func_0206d890 saved. */
void SavedIntState::func_0206d868() const {
    CP15::MPUDataRegion7(this->mpuRegion7);
    /* The saved word is 0 or the previous return, not a normalised bool. */
    ((void (*)(int))IRQ::SetFIQState)(this->fiqState);
    ((void (*)(int))IRQ::SetIRQState)(this->irqState);
}

/* Record [nVMA, nVMA + size) at ROM offset lma in table type, in address
 * order. Entries it covers are deleted or trimmed, an entry it starts
 * inside is split, and an entry with the same start takes the new ROM
 * offset and size. The game's FS_LoadOverlayImage calls it for each
 * overlay it loads. Returns 0 for a bad type.
 *
 * The asserts index the entries after i as m_info[i + j]. Here j is the
 * absolute index i + 1. */
int _ISDbgLib_RegistOverlayInfo(OVERLAYPROC type, u32 nVMA, u32 lma, u32 size) {
    unsigned long long end;
    unsigned long long addr64;
    int found;
    unsigned long long vma64;
    u32 i;
    u32 k;
    u32 j;
    SavedIntState state;
    struct OverlayTable *pInfo;

    pInfo = ((unsigned)type >= 2) ? 0 : data_020a9ec0[type];
    if (!pInfo)
        return 0;
    if (size == 0)
        return 1;

    (&state)->func_0206d890();
    while (func_0206dab4(0x80, &pInfo->m_header.lock) != 0) {
    }

    pInfo->m_header.flags |= 2;
    addr64 = nVMA;
    if (addr64 + size > 0x100000000ULL) {
        size = (u32)(0x100000000ULL - addr64);
    }
    end = addr64 + size;

    found = 0;
    i = 0;
    vma64 = nVMA;
    for (; i < pInfo->m_header.m_nInfoCount && !found; i++) {
        u32 ea = pInfo->m_info[i].m_VMA;
        if (ea > nVMA) {
            found = 1;
            pInfo->func_0206d940(i);
            pInfo->m_info[i].m_VMA = nVMA;
            pInfo->m_info[i].romOffset = lma;
            pInfo->m_info[i].m_SIZE = size;
            pInfo->m_info[i].unused = 0;
            j = i + 1;
            while (i + 1 < pInfo->m_header.m_nInfoCount) {
                if ((unsigned long long)pInfo->m_info[j].m_VMA + pInfo->m_info[j].m_SIZE <= end) {
                    pInfo->func_0206d8c4(i + 1);
                    continue;
                }
                {
                    long long nWrapSize = (long long)end - (long long)pInfo->m_info[j].m_VMA;
                    if (nWrapSize <= 0)
                        break;
                    if (!(pInfo->m_info[j].m_SIZE > (u32)nWrapSize)) {
                        cstd::__assert(data_020868fc, 289, &data_0208698c, 1);
                    }
                    EB(pInfo, j)->m_info[0].m_VMA += (u32)nWrapSize;
                    EB(pInfo, j)->m_info[0].romOffset += (u32)nWrapSize;
                    EB(pInfo, j)->m_info[0].m_SIZE -= (u32)nWrapSize;
                    if (!(pInfo->m_info[j].m_SIZE != 0)) {
                        cstd::__assert(data_020868fc, 295, data_020869bc, 1);
                    }
                    if (!(pInfo->m_info[j].m_SIZE < 0xf0000000)) {
                        cstd::__assert(data_020868fc, 296, data_020869dc, 1);
                    }
                    break;
                }
            }
        } else if (ea <= nVMA) {
            if (vma64 < (unsigned long long)(u32)ea + pInfo->m_info[i].m_SIZE) {
                if (!(ea <= nVMA)) {
                    cstd::__assert(data_020868fc, 302, &data_0208690c, 1);
                }
                if (!((unsigned long long)(u32)pInfo->m_info[i].m_VMA + pInfo->m_info[i].m_SIZE >
                      vma64)) {
                    cstd::__assert(data_020868fc, 303, &data_0208692c, 1);
                }
                if (nVMA != pInfo->m_info[i].m_VMA) {
                    u32 ni;
                    struct OverlayTable *dstb;
                    struct OverlayTable *srcb;
                    pInfo->func_0206d940(i);
                    ni = i + 1;
                    dstb = EB(pInfo, i);
                    srcb = EB(pInfo, ni);
                    i = ni;
                    CopyInfo(&dstb->m_info[0], &srcb->m_info[0]);
                    dstb->m_info[0].m_SIZE = nVMA - dstb->m_info[0].m_VMA;
                    srcb->m_info[0].m_VMA += dstb->m_info[0].m_SIZE;
                    srcb->m_info[0].romOffset += dstb->m_info[0].m_SIZE;
                    srcb->m_info[0].m_SIZE -= dstb->m_info[0].m_SIZE;
                }
                if (!(nVMA == pInfo->m_info[i].m_VMA)) {
                    cstd::__assert(data_020868fc, 316, &data_0208696c, 1);
                }
                if (pInfo->m_info[i].m_SIZE <= size) {
                    found = 1;
                    pInfo->m_info[i].romOffset = lma;
                    pInfo->m_info[i].m_SIZE = size;
                    k = i + 1;
                    while (i + 1 < pInfo->m_header.m_nInfoCount) {
                        u32 wc = pInfo->m_info[k].m_SIZE;
                        u32 wa = pInfo->m_info[k].m_VMA;
                        if ((unsigned long long)wa + wc <= end) {
                            pInfo->func_0206d8c4(i + 1);
                            continue;
                        }
                        {
                            long long nWrapSize = (long long)end - (long long)wa;
                            if (nWrapSize <= 0)
                                break;
                            if (!(wc > (u32)nWrapSize)) {
                                cstd::__assert(data_020868fc, 337, &data_0208698c, 1);
                            }
                            EB(pInfo, k)->m_info[0].m_VMA += (u32)nWrapSize;
                            EB(pInfo, k)->m_info[0].romOffset += (u32)nWrapSize;
                            EB(pInfo, k)->m_info[0].m_SIZE -= (u32)nWrapSize;
                        }
                    }
                } else {
                    found = 1;
                    EB(pInfo, i)->m_info[0].m_VMA += size;
                    EB(pInfo, i)->m_info[0].romOffset += size;
                    EB(pInfo, i)->m_info[0].m_SIZE -= size;
                    pInfo->func_0206d940(i);
                    pInfo->m_info[i].m_VMA = nVMA;
                    pInfo->m_info[i].romOffset = lma;
                    pInfo->m_info[i].m_SIZE = size;
                    pInfo->m_info[i].unused = 0;
                }
            }
        }
    }

    if (!found) {
        pInfo->func_0206d940(i);
        pInfo->m_info[i].m_VMA = nVMA;
        pInfo->m_info[i].romOffset = lma;
        pInfo->m_info[i].m_SIZE = size;
        pInfo->m_info[i].unused = 0;
    }

    pInfo->m_header.flags &= ~2;
    pInfo->m_header.lock = 0;
    (&state)->func_0206d868();
    return 1;
}

/* Remove [nVMA, nVMA + size) from table type (0 or 1; FS_EndOverlay passes
 * its overlay's target processor). An entry inside the range is deleted,
 * and an entry crossing either end is split or trimmed. Interrupts are off
 * and the table's lock word is held for the edit. Returns 0 for a bad
 * type. */
int _ISDbgLib_UnregistOverlayInfo(OVERLAYPROC type, u32 nVMA, u32 size) {
    unsigned long long end;
    unsigned long long addr64;
    int found;
    u32 i;
    SavedIntState state;
    struct OverlayTable *pInfo;

    pInfo = ((unsigned)type >= 2) ? 0 : data_020a9ec0[type];
    if (!pInfo)
        return 0;
    if (size == 0)
        return 1;

    (&state)->func_0206d890();
    while (func_0206dab4(0x80, &pInfo->m_header.lock) != 0) {
    }

    pInfo->m_header.flags |= 2;
    addr64 = nVMA;
    if (addr64 + size > 0x100000000ULL) {
        size = (u32)(0x100000000ULL - addr64);
    }
    end = addr64 + size;

    found = 0;
    for (i = 0; i < pInfo->m_header.m_nInfoCount && !found; i++) {
        u32 ea = pInfo->m_info[i].m_VMA;
        if (ea > nVMA) {
            if ((unsigned long long)(u32)ea + pInfo->m_info[i].m_SIZE <= end) {
                size -= ea - nVMA;
                nVMA = ea;
                found = 1;
            }
        }
        if (ea <= nVMA) {
            if (nVMA < (unsigned long long)(u32)ea + pInfo->m_info[i].m_SIZE) {
                found = 1;
            }
        }
        if (!found)
            continue;

        if (!(ea <= nVMA)) {
            cstd::__assert(data_020868fc, 425, &data_0208690c, 1);
        }
        if (!((unsigned long long)(u32)pInfo->m_info[i].m_VMA + pInfo->m_info[i].m_SIZE > nVMA)) {
            cstd::__assert(data_020868fc, 426, &data_0208692c, 1);
        }

        if (nVMA != pInfo->m_info[i].m_VMA) {
            u32 ni;
            struct OverlayTable *dstb;
            struct OverlayTable *srcb;
            pInfo->func_0206d940(i);
            ni = i + 1;
            dstb = EB(pInfo, i);
            srcb = EB(pInfo, ni);
            i = ni;
            CopyInfo(&dstb->m_info[0], &srcb->m_info[0]);
            dstb->m_info[0].m_SIZE = nVMA - dstb->m_info[0].m_VMA;
            srcb->m_info[0].m_VMA += dstb->m_info[0].m_SIZE;
            srcb->m_info[0].romOffset += dstb->m_info[0].m_SIZE;
            srcb->m_info[0].m_SIZE -= dstb->m_info[0].m_SIZE;
        }

        if (!(nVMA == pInfo->m_info[i].m_VMA)) {
            cstd::__assert(data_020868fc, 439, &data_0208696c, 1);
        }

        if (pInfo->m_info[i].m_SIZE <= size) {
            pInfo->func_0206d8c4(i);
            while (i < pInfo->m_header.m_nInfoCount) {
                u32 wc = pInfo->m_info[i].m_SIZE;
                u32 wa = pInfo->m_info[i].m_VMA;
                if ((unsigned long long)(u32)wa + wc <= end) {
                    pInfo->func_0206d8c4(i);
                    continue;
                }
                {
                    long long nWrapSize = (long long)end - wa;
                    if (nWrapSize <= 0)
                        break;
                    if (!(wc > (u32)nWrapSize)) {
                        cstd::__assert(data_020868fc, 458, &data_0208698c, 1);
                    }
                    EB(pInfo, i)->m_info[0].m_VMA += (u32)nWrapSize;
                    EB(pInfo, i)->m_info[0].romOffset += (u32)nWrapSize;
                    EB(pInfo, i)->m_info[0].m_SIZE -= (u32)nWrapSize;
                }
            }
        } else {
            struct OverlayTable *eb = EB(pInfo, i);
            eb->m_info[0].m_VMA += size;
            eb->m_info[0].romOffset += size;
            eb->m_info[0].m_SIZE -= size;
        }
    }

    pInfo->m_header.flags &= ~2;
    pInfo->m_header.lock = 0;
    (&state)->func_0206d868();
    return 1;
}
}

/* The isdoverlay.c assertion strings: the file name, one message per
   sanity check, and the compiler's padding between them. The last NUL is
   the initializer's implicit terminator. */
extern const char data_020868fc[0x15c] =
    "isdoverlay.c\0\0\0\0pInfo->m_info[i].m_VMA <= nVMA\0"
    "\0(u64)pInfo->m_info[i].m_VMA + pInfo->m_info[i].m_SIZE > nVMA\0"
    "\0\0\0pInfo->m_info[i].m_VMA == nVMA\0\0"
    "pInfo->m_info[i + j].m_SIZE > (u32)nWrapSize\0"
    "\0\0\0pInfo->m_info[i + j].m_SIZE > 0\0pInfo->m_info[i + j].m_SIZE < 0xf0000000\0"
    "\0\0\0nIndex < pInfo->m_header.m_nInfoCount\0"
    "\0\0nIndex <= pInfo->m_header.m_nInfoCount\0";
