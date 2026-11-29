/* ARM7 CARD driver translation unit: task thread, PXI command dispatch,
 * SPI backup cores and ROM read path. mwccarm emits the functions in
 * reverse source order, so the file is laid out back to front.
 *
 * Data objects this TU uses (cardi_common at 0x038087A0, the SPI transfer
 * block at 0x03808D84, the backup device spec table at 0x03805990, the
 * command dispatch table at 0x03805A30, ...) are not enrolled rows yet;
 * they are referenced through their retail addresses. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;

typedef int OSIntrMode;
typedef u16 OSThreadQueue;

typedef struct OSThread {
    u8 opaque[0x78];
} OSThread;

/* Backup command parameters filled in by the ARM9, one per request. */
typedef struct CardCommandArg {
    u32 result; /* +0x00 */
    u32 type;   /* +0x04 backup device key, matched against the spec table */
    u32 id;     /* +0x08 */
    u32 src;    /* +0x0c */
    u32 dest;   /* +0x10 */
    u32 len;    /* +0x14 */
} CardCommandArg;

struct CardCommon;
typedef void (*CardTaskFunc)(struct CardCommon *);
typedef void (*CardCommandFunc)(struct CardCommon *);

/* ARM7 layout of the card driver common block at 0x038087A0. */
typedef struct CardCommon {
    CardCommandArg *cmd;      /* +0x00 */
    u32 command;              /* +0x04 */
    u32 recv_count;           /* +0x08 */
    volatile s32 lock_owner;  /* +0x0c */
    s32 lock_ref;             /* +0x10 */
    OSThreadQueue lock_queue; /* +0x14 */
    u16 padding16;            /* +0x16 */
    u32 lock_target;          /* +0x18 */
    u32 src;                  /* +0x1c */
    u32 dst;                  /* +0x20 */
    u32 len;                  /* +0x24 */
    u32 dma;                  /* +0x28 */
    u32 req_type;             /* +0x2c */
    s32 req_retry;            /* +0x30 */
    CardTaskFunc task_func;   /* +0x34 */
    volatile u32 flag;        /* +0x38 */
    u32 priority;             /* +0x3c */
    OSThread thread;          /* +0x40..0xb7 */
    OSThread *cur_th;         /* +0xb8 */
    OSThreadQueue busy_q;     /* +0xbc */
    u16 paddingbe;            /* +0xbe */
} CardCommon;

/* SPI transfer state at 0x03808D84, shared by the backup cores. */
typedef struct CardSpiParam {
    u32 addr_width; /* +0x00 published by the identify core from the spec */
    u32 count;      /* +0x04 bytes left in the whole transfer */
    const u8 *src;  /* +0x08 */
    u8 *dst;        /* +0x0c */
    u32 verified;   /* +0x10 */
} CardSpiParam;

/* Static backup device description, one 0x28-byte entry per supported chip.
 * The table at 0x03805990 carries three parts and a zero terminator. */
typedef struct CardDeviceSpec {
    u32 key;          /* +0x00 matched against the command's device type */
    u32 total_size;   /* +0x04 */
    u32 sector_size;  /* +0x08 */
    u16 page_size;    /* +0x0c program page, also the write chunk */
    u16 addr_width;   /* +0x0e SPI address byte count, 1..3 */
    u32 program_page; /* +0x10 scanlines, program-page end timing */
    u32 write_page;   /* +0x14 scanlines, write end timing */
    u32 write_total;  /* +0x18 scanlines, write end timeout */
    u32 timing1c;     /* +0x1c */
    u32 erase_sector; /* +0x20 scanlines, sector-erase end timing */
    u32 timing24;     /* +0x24 */
} CardDeviceSpec;

/* ROM read state at 0x03808DA0. */
typedef struct CardRomStat {
    void (*read_func)(struct CardRomStat *); /* +0x00 */
    u32 ctrl;                                /* +0x04 */
    u32 cache_page;                          /* +0x08 flash page held in cache_buf */
    u32 dummy[5];                            /* +0x0c..0x1f */
    u8 cache_buf[512];                       /* +0x20 */
} CardRomStat;

/* Scanline countdown used to time backup operations; VCOUNT wraps at 0x107. */
typedef struct CardTimer {
    u16 vcount; /* +0x00 */
    u16 padding;
    s32 remain; /* +0x04 */
} CardTimer;

extern CardCommon dword_38087A0;
extern CardDeviceSpec *dword_3808D80;
extern CardSpiParam dword_3808D84;
extern CardRomStat dat_03808DA0;
extern const CardDeviceSpec dat_03805990[];
extern u8 dat_0380598C[];
extern int dat_03806E60[];

/* The write-enable command byte is static const data at 0x03805988 in the
 * retail image, four bytes ahead of dat_0380598C (the read-status byte). */
#define CARD_WREN_CMD ((const u8 *)0x03805988)

extern OSIntrMode fn_02382AC4(void);
extern int fn_02382AD8(OSIntrMode);
extern int fn_02381050(OSThreadQueue *);
extern int fn_02380FE0(OSThreadQueue *);
extern int fn_02380FAC(OSThread *);
extern int fn_02380E10(OSThread *, int);
extern int fn_02381110(OSThread *, void (*)(void *), int, void *, int, int);
extern int fn_02383024(int, u32, int);
extern int fn_023830C8(int, void *);
extern void fn_02382B28(int);
extern void fn_02382C08(unsigned int);
extern void fn_02382DC0(void *, void *, unsigned int);

#define CARD_STAT_BUSY 0x04
#define CARD_STAT_TASK 0x08
#define CARD_STAT_RECV 0x10

#define CARD_RESULT_SUCCESS 0
#define CARD_RESULT_FAILURE 1
#define CARD_RESULT_UNSUPPORTED 3
#define CARD_RESULT_TIMEOUT 4

#define PXI_FIFO_TAG_FS 11
#define CARD_PXI_COMMAND_TERMINATE 1

#define REG_VCOUNT (*(volatile u16 *)0x04000006)
#define REG_CARD_SPI_CNT (*(volatile u16 *)0x040001A0)
#define REG_CARD_SPI_DATA (*(volatile u16 *)0x040001A2)

int fn_0238721C(int priority);
void fn_02387264(void);
void fn_023872F0(void *argument);
int fn_02387410(int tag, int data, int err);
int fn_0238750C(int address);
int fn_0238755C(int address, const void *src, unsigned int size);
int fn_023875FC(int address, const void *src, unsigned int size);
int fn_023876D0(int address, const void *src, unsigned int size);
int fn_023877A4(int address, int dst, int size);
int fn_0238780C(int key);
int fn_02387840(unsigned int address, int command);
void fn_023878E8(void);
void fn_0238792C(CardSpiParam *param);
void fn_02387998(CardSpiParam *param);
void fn_023879E8(CardSpiParam *param);
void fn_02387A30(const void *src, void *dst, int count, void (*core)(CardSpiParam *));
void fn_02387ACC(void);
void fn_02387AE4(int initial, int limit);
int fn_02387BC4(int count);
int fn_02387BD4(void);
int fn_02387C40(CardTimer *timer);
CardDeviceSpec *fn_02387C98(int key);
void fn_02387CC8(void);
int fn_02387D38(unsigned int dma, int src, int dst, int len);
int fn_02387DB0(void);
int fn_02387E08(CardRomStat *stat);
void fn_02387F00(unsigned int first, unsigned int second);
int fn_02387FA0(CardRomStat *stat);

/* 0x02387FA0: copy out the part of the read that landed in the cache page;
 * nonzero while there is still data left to read. */
int fn_02387FA0(CardRomStat *stat) {
    CardCommon *p = &dword_38087A0;
    unsigned int page = p->src & ~0x1FF;
    if (page == stat->cache_page) {
        unsigned int offset = p->src - page;
        unsigned int chunk = 0x200 - offset;
        if (chunk > p->len)
            chunk = p->len;
        fn_02382DC0(stat->cache_buf + offset, (void *)p->dst, chunk);
        p->src += chunk;
        p->dst += chunk;
        p->len -= chunk;
    }
    return p->len != 0;
}

/* 0x02387F00: CARDi_SetRomOp */
void fn_02387F00(unsigned int first, unsigned int second) {
    while (*(volatile int *)0x40001A4 & 0x80000000)
        ;
    *(volatile u8 *)0x40001A1 = 0xC0;
    *(volatile u8 *)0x40001A8 = (u8)(first >> 24);
    *(volatile u8 *)0x40001A9 = (u8)(first >> 16);
    *(volatile u8 *)0x40001AA = (u8)(first >> 8);
    *(volatile u8 *)0x40001AB = (u8)first;
    *(volatile u8 *)0x40001AC = (u8)(second >> 24);
    *(volatile u8 *)0x40001AD = (u8)(second >> 16);
    *(volatile u8 *)0x40001AE = (u8)(second >> 8);
    *(volatile u8 *)0x40001AF = (u8)second;
}

/* 0x02387E08: CARDi_ReadCard */
int fn_02387E08(CardRomStat *stat) {
    CardCommon *p = &dword_38087A0;
    int v8;
    u32 *out = (u32 *)(stat + 1);
    volatile int *data = (volatile int *)0x4100010;
    volatile int *cnt = (volatile int *)0x40001A4;
    unsigned int mask = ~0x1FF;
    unsigned int v9;
    int v10;
    unsigned int v6;
    unsigned int v7;
    do {
        while (1) {
            int result;
            v6 = p->src;
            v7 = v6 & mask;
            if (v7 != v6 || ((v8 = (int)p->dst) & 3) != 0 || p->len < 0x200) {
                v8 = (int)out;
                stat->cache_page = v7;
            }
            fn_02387F00((v7 >> 8) | 0xB7000000, v7 << 24);
            v9 = 0;
            *cnt = stat->ctrl;
            do {
                v10 = *cnt;
                if ((v10 & 0x800000) != 0) {
                    int t = *data;
                    if (v9 < 0x200)
                        *(int *)(v8 + 4 * v9++) = t;
                }
            } while ((v10 & 0x80000000) != 0);
            if (v8 != (int)p->dst)
                break;
            p->src += 512;
            p->dst += 512;
            result = p->len - 512;
            p->len = result;
            if (result == 0)
                return result;
        }
        v8 = fn_02387FA0(stat);
    } while (v8 != 0);
    return v8;
}

/* 0x02387DB0: CARDi_ReadRomIDCore */
int fn_02387DB0(void) {
    volatile int *v0;
    fn_02387F00(0xB8000000, 0);
    *(volatile int *)0x40001A4 = (*(int *)0x27FFE60 & ~0x07000000) | 0xA7000000;
    v0 = (volatile int *)0x40001A4;
    while ((*v0 & 0x800000) == 0)
        ;
    return *(int *)0x4100010;
}

/* 0x02387D38: rom-read request, run as the command handler on the task thread. */
int fn_02387D38(unsigned int dma, int src, int dst, int len) {
    CardRomStat *stat = &dat_03808DA0;
    CardCommon *p = &dword_38087A0;
    p->dma = dma;
    p->src = src;
    p->dst = dst;
    p->len = len;
    p->req_type = 0;
    p->req_retry = 0;
    if (dma <= 3)
        fn_02382C08(dma);
    stat->ctrl = (*(int *)0x27FFE60 & ~0x07000000) | 0xA1000000;
    p->cur_th = (OSThread *)dat_03806E60[2];
    return fn_02387E08(stat);
}

/* 0x02387CC8: CARD_Init */
void fn_02387CC8(void) {
    CardCommon *p = &dword_38087A0;
    if (p->flag == 0) {
        p->flag = 1;
        p->len = 0;
        p->dst = p->len;
        p->src = p->dst;
        p->dma = (u32)-1;
        p->req_type = 0;
        p->req_retry = 0;
        fn_02387264();
        dat_03808DA0.read_func = (void (*)(CardRomStat *))fn_02387E08;
    }
}

/* 0x02387C98: walk the static backup device table for the entry matching key */
CardDeviceSpec *fn_02387C98(int key) {
    const CardDeviceSpec *spec;
    for (spec = dat_03805990; ; spec++) {
        if (spec->key == key)
            return (CardDeviceSpec *)spec;
        if (spec->key == 0)
            return 0;
    }
}

/* 0x02387C40: scanline countdown step; nonzero while the timer is still running */
int fn_02387C40(CardTimer *timer) {
    u16 now = REG_VCOUNT;
    u16 then = timer->vcount;
    int diff = now - then;
    if (diff != 0) {
        timer->vcount = now;
        timer->remain -= diff;
        if (diff < 0)
            timer->remain -= 0x107;
    }
    return timer->remain > 0;
}

/* 0x02387BD4: poll the backup busy bit; nonzero once the write is done */
int fn_02387BD4(void) {
    u8 status[4];
    fn_02387BC4(2);
    fn_02387A30(dat_0380598C, 0, 1, fn_02387998);
    fn_02387A30(0, status, 1, fn_023879E8);
    fn_02387AE4(0, 0);
    return (status[0] & 1) == 0;
}

/* 0x02387BC4: set the total byte count of the next SPI transfer */
int fn_02387BC4(int count) {
    dword_3808D84.count = count;
    return count;
}

/* 0x02387AE4: CARDi_CommandEnd - wait out a backup operation against VCOUNT,
 * polling the busy bit when a limit is given; timeout raises result 4. */
void fn_02387AE4(int initial, int limit) {
    int flag;
    int v1;
    int v2;
    CardTimer s1;
    CardTimer s2;
    int sum;

    flag = 1;
    v1 = initial;
    v2 = limit;
    sum = v1 + v2;
    if (sum == 0)
        goto tail;
    if (v1 != 0) {
        s1.vcount = REG_VCOUNT;
        s1.remain = v1;
        while (fn_02387C40(&s1))
            fn_02382B28(0);
    }
    if (v2 == 0)
        goto els;
    s2.vcount = REG_VCOUNT;
    s2.remain = v2 - v1;
    flag = 0;
    while (flag == 0 && fn_02387C40(&s2)) {
        fn_02382B28(0);
        flag = fn_02387BD4();
    }
    goto tail;
els:
    flag = fn_02387BD4();
tail:
    if (flag == 0)
        dword_38087A0.cmd->result = CARD_RESULT_TIMEOUT;
}

/* 0x02387ACC: CARDi_WaitPrevCommand - wait out any write still in progress */
void fn_02387ACC(void) {
    fn_02387AE4(0, 0x316);
}

/* 0x02387A30: CARDi_CommArray - run count bytes over the card SPI bus,
 * deselecting the chip once the preset total reaches zero. */
void fn_02387A30(const void *src, void *dst, int count, void (*core)(CardSpiParam *)) {
    volatile u16 *mmio = (volatile u16 *)0x040001A0;
    CardSpiParam *param = &dword_3808D84;
    param->src = (const u8 *)src;
    param->dst = (u8 *)dst;
    *mmio = 0xA040;
    while (count != 0) {
        param->count = param->count - 1;
        if (param->count == 0)
            *mmio = 0xA000;
        while (*mmio & 0x80)
            ;
        core(param);
        count--;
    }
    if (param->count == 0)
        *mmio = 0;
}

/* 0x023879E8: CARDi_CommReadCore */
void fn_023879E8(CardSpiParam *param) {
    REG_CARD_SPI_DATA = 0;
    while (REG_CARD_SPI_CNT & 0x80) {
    }
    *param->dst = (u8)REG_CARD_SPI_DATA;
    param->dst++;
}

/* 0x02387998: CARDi_CommWriteCore */
void fn_02387998(CardSpiParam *param) {
    volatile u16 discard;
    REG_CARD_SPI_DATA = *param->src;
    param->src++;
    while (REG_CARD_SPI_CNT & 0x80) {
    }
    discard = REG_CARD_SPI_DATA;
}

/* 0x0238792C: CARDi_CommVerifyCore - mismatch drops verified and truncates
 * the transfer to the current byte */
void fn_0238792C(CardSpiParam *param) {
    REG_CARD_SPI_DATA = 0;
    while (REG_CARD_SPI_CNT & 0x80) {
    }
    if ((u8)REG_CARD_SPI_DATA != *param->src) {
        param->verified = 0;
        if (param->count > 1) {
            param->count = 1;
        }
    }
    param->src++;
}

/* 0x023878E8: CARDi_WriteEnable */
void fn_023878E8(void) {
    fn_02387BC4(1);
    fn_02387A30(CARD_WREN_CMD, 0, 1, fn_02387998);
    fn_02387AE4(0, 0);
}

/* 0x02387840: CARDi_SendSpiAddressingCommand - pack command and address
 * big-endian into one stack word, then clock out width + 1 bytes */
int fn_02387840(unsigned int address, int command) {
    int width = dword_3808D84.addr_width;
    int packed;
    switch (width) {
    case 1:
        packed = command | ((address >> 5) & 8) | ((address & 0xFF) << 8);
        break;
    case 2:
        packed = command | (address & 0xFF00) | ((address & 0xFF) << 16);
        break;
    case 3:
        packed = command | ((address >> 8) & 0xFF00) | ((address & 0xFF00) << 8) | ((address & 0xFF) << 24);
        break;
    default:
        break;
    }
    return fn_02387A30(&packed, 0, width + 1, fn_02387998);
}

/* 0x0238780C: identify core - publish the device spec for the requested type */
int fn_0238780C(int key) {
    CardDeviceSpec *spec = fn_02387C98(key);
    dword_3808D80 = spec;
    dword_3808D84.addr_width = spec->addr_width;
    return (int)&dword_3808D84;
}

/* 0x023877A4: CARDi_ReadBackupCore */
int fn_023877A4(int address, int dst, int size) {
    fn_02387ACC();
    fn_023878E8();
    fn_02387BC4(dword_3808D84.addr_width + 1 + size);
    fn_02387840(address, 3);
    fn_02387A30(0, (void *)dst, size, fn_023879E8);
    return dword_38087A0.cmd->result;
}

/* 0x023876D0: CARDi_ProgramBackupCore - page-program chunks of page_size */
int fn_023876D0(int address, const void *src, unsigned int size) {
    unsigned int page = dword_3808D80->page_size;
    unsigned int chunk;
    int result;
    unsigned int mask = page - 1;
    result = dword_38087A0.cmd->result;
    fn_02387ACC();

    while (size != 0) {
        unsigned int masked = address & mask;
        chunk = page - masked;
        if (chunk > size)
            chunk = size;
        fn_023878E8();
        fn_02387BC4(dword_3808D84.addr_width + 1 + chunk);
        fn_02387840(address, 2);
        fn_02387A30(src, 0, chunk, fn_02387998);
        fn_02387AE4(dword_3808D80->program_page, 0);
        result = dword_38087A0.cmd->result;
        if (result != 0)
            break;
        src = (const u8 *)src + chunk;
        address += chunk;
        size -= chunk;
    }
    return result;
}

/* 0x023875FC: CARDi_WriteBackupCore - write chunks of page_size */
int fn_023875FC(int address, const void *src, unsigned int size) {
    unsigned int page = dword_3808D80->page_size;
    unsigned int chunk;
    int result;
    unsigned int mask = page - 1;
    result = dword_38087A0.cmd->result;
    fn_02387ACC();

    while (size != 0) {
        unsigned int masked = address & mask;
        chunk = page - masked;
        if (chunk > size)
            chunk = size;
        fn_023878E8();
        fn_02387BC4(dword_3808D84.addr_width + 1 + chunk);
        fn_02387840(address, 10);
        fn_02387A30(src, 0, chunk, fn_02387998);
        fn_02387AE4(dword_3808D80->write_page, dword_3808D80->write_total);
        result = dword_38087A0.cmd->result;
        if (result != 0)
            break;
        src = (const u8 *)src + chunk;
        address += chunk;
        size -= chunk;
    }
    return result;
}

/* 0x0238755C: CARDi_VerifyBackupCore */
int fn_0238755C(int address, const void *src, unsigned int size) {
    fn_02387ACC();
    dword_3808D84.verified = 1;
    fn_023878E8();
    fn_02387BC4(dword_3808D84.addr_width + 1 + size);
    fn_02387840(address, 3);
    fn_02387A30((void *)src, 0, size, fn_0238792C);
    fn_02387AE4(0, 0);
    {
        CardCommandArg *cmd = dword_38087A0.cmd;
        int result = cmd->result;
        if (result == 0) {
            result = dword_3808D84.verified;
            if (result == 0) {
                cmd->result = CARD_RESULT_FAILURE;
                return CARD_RESULT_FAILURE;
            }
        }
        return result;
    }
}

/* 0x0238750C: CARDi_EraseBackupSectorCore - single sector per request */
int fn_0238750C(int address) {
    fn_02387ACC();
    fn_023878E8();
    fn_02387BC4(dword_3808D84.addr_width + 1);
    fn_02387840(address, 0xD8);
    fn_02387AE4(dword_3808D80->erase_sector, 0);
    return dword_38087A0.cmd->result;
}

/* 0x02387410: CARDi_OnFifoRecv */
int fn_02387410(int result, int a2, int a3) {
    if (result == PXI_FIFO_TAG_FS && a3 != 0) {
        CardCommon *p = &dword_38087A0;
        if (p->recv_count == 0)
            p->command = a2;
        switch (p->command) {
        case 0:
            if (p->recv_count != 0 && p->recv_count == 1) {
                p->cmd = (CardCommandArg *)a2;
                p->flag |= CARD_STAT_RECV;
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            p->flag |= CARD_STAT_RECV;
            break;
        default:
            break;
        }
        if ((p->flag & CARD_STAT_RECV) == 0) {
            int *count = (int *)&p->recv_count;
            result = *count + 1;
            *count = result;
            return result;
        }
        p->recv_count = 0;
        if ((p->flag & CARD_STAT_BUSY) != 0)
            return fn_02380FAC(p->cur_th);
        return fn_02380FAC(&p->thread);
    }
    return result;
}

/* 0x023872F0: CARDi_TaskThread - dispatch remote commands through the table
 * at 0x03805A30, run task_func work otherwise */
void fn_023872F0(void *argument) {
    extern CardCommandFunc dat_03805A30[];
    CardCommon *const p = &dword_38087A0;
    (void)argument;

    for (;;) {
        int remote = 0;
        OSIntrMode irq = fn_02382AC4();

        for (;;) {
            if (!(p->flag & CARD_STAT_BUSY)) {
                if (p->flag & CARD_STAT_RECV) {
                    p->flag |= CARD_STAT_BUSY;
                    p->flag &= ~CARD_STAT_RECV;
                    remote = 1;
                    break;
                }
            } else if (p->flag & CARD_STAT_TASK) {
                break;
            }
            p->cur_th = &p->thread;
            fn_02381050(0);
        }
        fn_02382AD8(irq);

        if (remote) {
            p->cmd->result = CARD_RESULT_SUCCESS;
            dat_03805A30[p->command](p);
            while (fn_02383024(PXI_FIFO_TAG_FS, CARD_PXI_COMMAND_TERMINATE, 1) < 0) {
            }
            irq = fn_02382AC4();
            p->flag &= ~(CARD_STAT_BUSY | CARD_STAT_TASK);
            fn_02380FE0(&p->busy_q);
            if (p->flag & CARD_STAT_RECV) {
                fn_02380FAC(&p->thread);
            }
            fn_02382AD8(irq);
        } else {
            p->task_func(p);
        }
    }
}

/* 0x02387264: CARDi_InitCommon */
void fn_02387264(void) {
    CardCommon *p = &dword_38087A0;
    p->lock_owner = -3;
    p->lock_ref = 0;
    p->lock_target = 0;
    p->cmd = 0;
    p->recv_count = 0;
    p->lock_queue = 0;
    p->busy_q = 0;
    p->priority = 4;
    fn_02381110(&p->thread, (void (*)(void *))fn_023872F0, 0, (void *)0x03808D80, 0x400, p->priority);
    fn_02380FAC(&p->thread);
    fn_023830C8(PXI_FIFO_TAG_FS, (void *)fn_02387410);
}

/* 0x0238721C: CARD_SetThreadPriority */
int fn_0238721C(int priority) {
    CardCommon *p = &dword_38087A0;
    int prev;
    int old;

    prev = fn_02382AC4();
    old = p->priority ^ 0;
    p->priority = priority;
    fn_02380E10(&p->thread, p->priority);
    fn_02382AD8(prev);
    return old;
}
