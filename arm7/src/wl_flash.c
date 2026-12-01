/* Wireless flash-image helpers (wl_flash). */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef volatile unsigned int vu32;
typedef volatile unsigned short vu16;
typedef struct WlHeapBuf WlHeapBuf;

typedef struct WlHeapBufMan {
    WlHeapBuf *first;
    WlHeapBuf *last;
    vu16 count;
    u16 id;
} WlHeapBufMan;

typedef struct WlHeapParam {
    u32 mode;
    union {
        u32 arena;
        void *(*alloc)(u32 size);
    } source;
    union {
        u32 heap;
        void (*free)(void *ptr);
    } sink;
} WlHeapParam;

typedef struct WlHeap {
    WlHeapParam param;
    WlHeapBufMan bufMan[11];
} WlHeap;

typedef struct WlApEntry {
    u16 rssi;
    u16 channel;
    u16 capaInfo;
    u16 bssid[3];
    u16 ssidLength;
    u8 ssid[32];
    u16 beaconPeriod;
    u16 lifeTime;
} WlApEntry;

typedef struct WlWork {
    u8 unk_000[0x140];
    WlHeap heap;
    u8 unk_1d0[0x30];
    WlApEntry apList[4];
    void *indicateQueue;
    void *requestQueue;
    u32 dmaNo;
    u32 unk_310;
    u32 lockId;
    void *flashImage;
} WlWork;

#define wlWorkPlain (*(WlWork **)0x0380FFF4)

extern void SPI_Lock(u32 id);                         /* SPI_Lock */
extern void SPI_Unlock(u32 id);                         /* SPI_Unlock */
extern void NVRAM_ReadDataBytes(u32 address, u32 length, void *out); /* NVRAM_ReadDataBytes */
extern void NVRAM_ReadStatusRegister(u8 *out);                        /* NVRAM_ReadStatusRegister */
extern void *fn_02384E7C(WlHeapBufMan *man, u32 size);   /* AllocateHeapBuf */
extern void fn_02395354(void *dest, u32 value);          /* WL_WriteByte */
extern u8 fn_02395334(const void *src);                  /* WL_ReadByte */
extern u16 fn_02395238(int data, int crc);               /* calc_NextCRC */

/* 0x023A43D8: FLASH_VerifyCheckSum */
u32 fn_023A43D8(u32 *out) {
    u8 *image = wlWorkPlain->flashImage;
    u32 crc;
    u8 *cursor;
    u32 count = ((u16 *)image)[1];

    if (count < 0xA4 || count > 0x1D6)
        return 2;

    cursor = image + 2;
    crc = 0;
    while (count) {
        u8 byte = fn_02395334(cursor);
        cursor++;
        crc = fn_02395238(byte & 0xFF, (u16)crc);
        count--;
    }

    image = wlWorkPlain->flashImage;
    {
        u32 saved = ((u16 *)image)[0];
        if (out)
            *out = saved | (crc << 16);
        return crc != saved;
    }
}

/* 0x023A43A0: FLASH_Wait */
void fn_023A43A0(void) {
    vu32 status = 2;
    while (status & 2)
        NVRAM_ReadStatusRegister((u8 *)&status);
}

/* 0x023A4340: FLASH_Read */
void fn_023A4340(u32 offset, u32 size, void *destination) {
    u8 *image = wlWorkPlain->flashImage;
    u8 *out = destination;
    const u8 *source;

    if (image) {
        source = image + offset - 0x2A;
        while (size) {
            fn_02395354(out++, fn_02395334(source++));
            size--;
        }
    }
}

/* 0x023A424C: FLASH_MakeImage */
int fn_023A424C(void) {
    u32 size;

    SPI_Lock(wlWorkPlain->lockId);
    fn_023A43A0();
    size = 0;
    NVRAM_ReadDataBytes(0x2C, 2, &size);
    SPI_Unlock(wlWorkPlain->lockId);
    if (size < 0xA4 || size > 0x1D6)
        return 0;

    size += 2;
    wlWorkPlain->flashImage = fn_02384E7C(&wlWorkPlain->heap.bufMan[0], size);
    if (!wlWorkPlain->flashImage)
        return 0;

    wlWorkPlain->flashImage = (u8 *)wlWorkPlain->flashImage + 0xC;
    SPI_Lock(wlWorkPlain->lockId);
    fn_023A43A0();
    NVRAM_ReadDataBytes(0x2A, size, wlWorkPlain->flashImage);
    SPI_Unlock(wlWorkPlain->lockId);
    return 1;
}
