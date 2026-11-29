typedef struct WmspStatus {
    unsigned short state;
} WmspStatus;
typedef struct WmspArm9Buf {
    WmspStatus *status;
} WmspArm9Buf;
typedef struct WmspWork {
    unsigned char rest[0x610];
    WmspArm9Buf *arm9Buf;
} WmspWork;





void fn_0239222C(void) {
    extern char *fn_0238E688(void);
    extern unsigned short *fn_0238FA8C(unsigned short *buf, unsigned short a1, unsigned short a2, unsigned short a3, unsigned short a4);
    extern int fn_023921F0(int a1, int a2);
    extern unsigned short *fn_0238DE4C(void);
    extern int fn_0238DEF4(unsigned short *msg);
    unsigned short buf[256];
    WmspWork *work = (WmspWork *)(fn_0238E688() + 0x1000);
    WmspArm9Buf *arm9Buf = work->arm9Buf;
    unsigned short *result = fn_0238FA8C(buf, 0, 0, 0x14, 1);
    unsigned short *callback;
    if (result[2] != 0) {
        fn_023921F0(0x309, result[2]);
        return;
    }
    arm9Buf->status->state = 2;
    callback = fn_0238DE4C();
    callback[0] = 0x1B;
    callback[1] = 0;
    fn_0238DEF4(callback);
}



int fn_023921F0(int a1, int a2) {
    extern unsigned short *fn_0238DE4C(void);
    extern int fn_0238DEF4(int a1);
    unsigned short *v;
    v = fn_0238DE4C();
    v[0] = 0x1B;
    v[1] = 1;
    v[2] = (unsigned short)a1;
    v[3] = (unsigned short)a2;
    return fn_0238DEF4((int)v);
}
