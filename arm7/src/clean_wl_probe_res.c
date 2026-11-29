/* wl_probe_res candidate (probe-response construction).
 * Prototype production candidate: genuine C consolidated from the matched singleton rows.
 */

/* Cross-TU wireless-driver references.  The pointer-valued spellings are the
 * semantic ones (HG wl_internal.h / Marionea); the enrolled fn_ names are
 * retained because this prototype still links by storage symbol. */
extern unsigned int fn_02395334();                /* WL_ReadByte: const void *src */
extern void fn_02395354(unsigned int addr, unsigned int val); /* WL_WriteByte: void *dest, u32 value passed as the legacy u32 cursor */
extern int fn_02385334(unsigned char *p);                 /* WL_ReadByte (WRAM veneer user) */
extern void fn_02385354();                             /* WL_WriteByte: void *dest, u32 value */
extern char *fn_02394E7C(char *list, unsigned int size);  /* AllocateHeapBuf */
extern void fn_02394FC4(unsigned int code);               /* SetFatalErr */
extern int fn_02394B80(int *node);                        /* GetHeapBufNextAdrs */
extern void fn_02394D84(char *tmp, char *txq, char *buf); /* MoveHeapBuf */
extern char *fn_02383C7C(char *list, int size);
extern void fn_02383DC4(int code);
extern void fn_023833C8(char *dst, char *src, int len);
extern void fn_02382CC8(char *src, char *dst, unsigned int count);
extern short *fn_023857A4(short *a1, char *a2, char *a3);
extern void fn_023857D8(char *a1, short *a2);
extern unsigned short fn_023963F0(void);                  /* WCalcManRate */
extern void fn_02396958(char *dst, char *src, char *a, char *b); /* WSetMacAdrs3 */
extern void fn_023969D8(char *dst, unsigned short *src);  /* WSetMacAdrs1 */
extern int fn_02399630(int a1);
extern unsigned int fn_0239AD50(unsigned short *arg);     /* CAM_Search */
extern void fn_0239AB20(unsigned short *arg);             /* CAM_IncFrameCount */
extern void fn_023A07BC(unsigned int arg);                /* TxqPri */

int fn_0239E5F8(int a1);
int fn_0239E73C(int a1);
int fn_0239E784(int a1);
int fn_0239E83C(int a1);
short *fn_0239E8C8(short a1);
unsigned short *fn_0239E91C(short *a1, short a2);
unsigned short *fn_0239E9C0(short *a1, int a2);
unsigned short *fn_0239EA94(short *a1);
unsigned short *fn_0239EB98(short *a1);
int fn_0239EC48(int a1, int a2, char *a3);
int fn_0239EDE0(int a1, int a2, char *a3);
unsigned short *fn_0239EF88(unsigned short *arg);
unsigned short *fn_0239F064(unsigned short *arg, unsigned short value);
void fn_0239F108(void);
void fn_0239F228(void);
void fn_0239F664(void);
void fn_0239F690(void);
void fn_0239F6D8(void);
void fn_0239F778(unsigned short *arg);


/* ---- member 0x0239EA94 ---- */

unsigned short *fn_0239EA94(short *a1) {
    char *base;
    char *mem;
    unsigned short *v4;
    int v6;
    int v7;
    int v8;

    base = *(char **)0x0380FFF4;
    mem = fn_02383C7C(base + 0x14C, *(unsigned short *)(base + 0x300 + 0x9C) + 120);
    if (mem == 0) {
        fn_02383DC4(2);
        return (unsigned short *)mem;
    }
    *(unsigned short *)(mem + 12) = 0xFFFF;
    v4 = (unsigned short *)(mem + 16);
    fn_023833C8(*(char **)0x0380FFF4 + 0x64C, (char *)v4, 44);
    v4[26] = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x6A);
    v4[27] = *(unsigned short *)(*(char **)0x0380FFF4 + 0x300 + 0x78);
    v6 = fn_0239E83C((int)(v4 + 28));
    v7 = v6 + fn_0239E784((int)((char *)(v4 + 28) + v6));
    v8 = v7 + fn_0239E73C((int)((char *)(v4 + 28) + v7));
    v4[3] = (unsigned short)(v8 + fn_0239D3F8((char *)(v4 + 28) + v8) + 12);
    v4[9] = (unsigned short)(v4[3] + 28);
    v4[10] = 80;
    fn_023857D8((char *)v4 + 24, a1);
    return v4;
}
