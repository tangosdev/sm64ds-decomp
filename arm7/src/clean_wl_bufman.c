/* ARM7 wireless driver heap buffers (wl_heap_buf). */


#include "src/clean_wl_internal.h"

/* Cross-TU SDK destinations are still enrolled under their storage names in
 * this tree.  Keep the SDK spelling in the code and the storage symbol in the
 * generated object until those modules are renamed. */
#define OS_AllocFromHeap fn_02381C7C
#define OS_FreeToHeap fn_02381C08
#define OS_DisableIrqMask fn_02380884
#define OS_EnableIrqMask fn_023808C0

extern void *OS_AllocFromHeap(u32 arena, u32 heap, u32 size);
extern void OS_FreeToHeap(u32 arena, u32 heap, void *ptr);
extern u32 OS_DisableIrqMask(u32 mask);
extern void OS_EnableIrqMask(u32 mask);

void *AllocateHeapBuf(WlHeapBufMan *man, u32 size);
int ReleaseHeapBuf(WlHeapBufMan *man, WlHeapBuf *buf);
int MoveHeapBuf(WlHeapBufMan *from, WlHeapBufMan *to, WlHeapBuf *buf);
int NewHeapBuf(WlHeapBufMan *man, WlHeapBuf *buf);
int AddHeapBuf(WlHeapBufMan *man, WlHeapBuf *buf);
int DeleteHeapBuf(WlHeapBufMan *man, WlHeapBuf *buf);
WlHeapBuf *GetHeapBufNextAdrs(WlHeapBuf *buf);
void InitHeapBufMan(WlHeapBufMan *man, u16 id);
void InitializeHeapBuf(WlHeapParam *param);
void ReleaseAllWlHeapBuf(void);
void ReleaseAllHeapBuf(WlHeapBufMan *man);

void *AllocateHeapBuf(WlHeapBufMan *man, u32 size) {
    WlHeap *heap = &wlWorkPlain->heap;
    WlHeapBuf *buf;
    u32 length;

    if (!size)
        return 0;

    length = size + sizeof(WlHeapBuf);
    switch (heap->param.mode) {
    case 0:
        buf = OS_AllocFromHeap(heap->param.source.arena, heap->param.sink.heap, length);
        break;
    case 1:
        buf = (WlHeapBuf *)heap->param.source.alloc(length);
        break;
    }

    if (!buf)
        return 0;

    buf->magic = WL_HEAP_BUF_MAGIC;
    buf->owner = 0;
    AddHeapBuf(man, buf);
    return buf;
}

int ReleaseHeapBuf(WlHeapBufMan *man, WlHeapBuf *buf) {
    WlHeap *heap = &wlWorkPlain->heap;
    int status;

    if (buf->magic != WL_HEAP_BUF_MAGIC)
        return 1;

    status = DeleteHeapBuf(man, buf);
    if (status == 0) {
        switch (heap->param.mode) {
        case 0:
            OS_FreeToHeap(heap->param.source.arena, heap->param.sink.heap, buf);
            break;
        case 1:
            heap->param.sink.free(buf);
            break;
        }
    }

    return status;
}

int MoveHeapBuf(WlHeapBufMan *from, WlHeapBufMan *to, WlHeapBuf *buf) {
    u32 status;
    u32 irq;

    if (buf->magic != WL_HEAP_BUF_MAGIC)
        return 1;

    irq = OS_DisableIrqMask(0x1000000);
    status = DeleteHeapBuf(from, buf);
    if (status == 0)
        status = AddHeapBuf(to, buf);
    OS_EnableIrqMask(irq);
    return status;
}

int NewHeapBuf(WlHeapBufMan *man, WlHeapBuf *buf) {
    WlHeapBuf *tail;
    u32 irq;

    irq = OS_DisableIrqMask(0x1000000);

    if (man->count == 0) {
        buf->prev = WL_HEAP_BUF_NONE;
        man->first = buf;
    } else {
        tail = man->last;
        buf->prev = tail;
        tail->next = buf;
    }

    buf->next = WL_HEAP_BUF_NONE;
    buf->owner = man->id;
    buf->magic = WL_HEAP_BUF_MAGIC;
    man->last = buf;
    man->count++;

    OS_EnableIrqMask(irq);
    return 0;
}

int AddHeapBuf(WlHeapBufMan *man, WlHeapBuf *buf) {
    WlHeapBuf *tail;
    u32 irq;

    if (buf->magic != WL_HEAP_BUF_MAGIC)
        return 1;
    if (buf->owner != 0)
        return 2;

    irq = OS_DisableIrqMask(0x1000000);

    if (man->count == 0) {
        buf->prev = WL_HEAP_BUF_NONE;
        man->first = buf;
    } else {
        tail = man->last;
        buf->prev = tail;
        tail->next = buf;
    }

    buf->next = WL_HEAP_BUF_NONE;
    buf->owner = man->id;
    man->last = buf;
    man->count++;

    OS_EnableIrqMask(irq);
    return 0;
}

int DeleteHeapBuf(WlHeapBufMan *man, WlHeapBuf *buf) {
    u32 irq;

    if (buf->magic != WL_HEAP_BUF_MAGIC)
        return 1;
    if (buf->owner != man->id)
        return 2;

    irq = OS_DisableIrqMask(0x1000000);
    man->count--;

    if (man->count == 0) {
        man->first = WL_HEAP_BUF_NONE;
        man->last = WL_HEAP_BUF_NONE;
    } else if (buf == man->first) {
        man->first = buf->next;
        man->first->prev = WL_HEAP_BUF_NONE;
    } else if (buf == man->last) {
        man->last = buf->prev;
        man->last->next = WL_HEAP_BUF_NONE;
    } else {
        buf->next->prev = buf->prev;
        buf->prev->next = buf->next;
    }

    buf->owner = 0;
    OS_EnableIrqMask(irq);
    return 0;
}

WlHeapBuf *GetHeapBufNextAdrs(WlHeapBuf *buf) {
    return buf->next;
}

void InitHeapBufMan(WlHeapBufMan *man, u16 id) {
    man->first = WL_HEAP_BUF_NONE;
    man->last = WL_HEAP_BUF_NONE;
    man->count = 0;
    man->id = id;
}

void InitializeHeapBuf(WlHeapParam *param) {
    WlHeap *heap = &wlWorkPlain->heap;
    void *gameInfo;

    heap->param.mode = param->mode;
    heap->param.source = param->source;
    heap->param.sink = param->sink;

    switch (heap->param.mode) {
    case 0:
        gameInfo = OS_AllocFromHeap(heap->param.source.arena, heap->param.sink.heap, 0x81);
        wlWork->bss.gameInfo = gameInfo;
        break;
    case 1:
        gameInfo = heap->param.source.alloc(0x81);
        wlWork->bss.gameInfo = gameInfo;
        break;
    }

    wlWork->bss.gameInfoLength = 0;
    wlWork->bss.gameInfoUpdated = 0;

    InitHeapBufMan(&heap->bufMan[0], 2);
    InitHeapBufMan(&heap->bufMan[1], 3);
    InitHeapBufMan(&heap->bufMan[2], 4);
    InitHeapBufMan(&heap->bufMan[3], 5);
    InitHeapBufMan(&heap->bufMan[4], 6);
    InitHeapBufMan(&heap->bufMan[5], 7);
    InitHeapBufMan(&heap->bufMan[6], 8);
    InitHeapBufMan(&heap->bufMan[7], 9);
    InitHeapBufMan(&heap->bufMan[8], 10);
    InitHeapBufMan(&heap->bufMan[9], 11);
    InitHeapBufMan(&heap->bufMan[10], 12);
}

void ReleaseAllWlHeapBuf(void) {
    WlHeap *heap = &wlWorkPlain->heap;

    ReleaseAllHeapBuf(&heap->bufMan[1]);
    ReleaseAllHeapBuf(&heap->bufMan[2]);
    ReleaseAllHeapBuf(&heap->bufMan[3]);
    ReleaseAllHeapBuf(&heap->bufMan[4]);
    ReleaseAllHeapBuf(&heap->bufMan[5]);
    ReleaseAllHeapBuf(&heap->bufMan[6]);
    ReleaseAllHeapBuf(&heap->bufMan[7]);
    ReleaseAllHeapBuf(&heap->bufMan[8]);
}

void ReleaseAllHeapBuf(WlHeapBufMan *man) {
    u32 *buf = (u32 *)man->first;
    u32 *next;

    if (man->count) {
        while (buf != (u32 *)-1) {
            next = (u32 *)GetHeapBufNextAdrs((WlHeapBuf *)buf);
            ReleaseHeapBuf(man, (WlHeapBuf *)buf);
            buf = next;
        }
    }
}
