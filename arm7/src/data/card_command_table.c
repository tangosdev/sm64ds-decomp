/* storage 0x0238DB98 (runtime 0x03805A30): CARD command-handler vector,
 * dispatched as table[p->command](p) in CARD_thread.c / card_driver.c.
 * RELOCATION-BEARING: entries are genuine function references. */
typedef unsigned char u8;
typedef void (*CARDiCommandFunc)(void *);

extern void fn_0238811C(void);
extern void fn_02388118(void);
extern void fn_02388104(void);
extern void fn_023880E8(void);
extern void fn_023880C8(void);
extern void fn_02388120(void);
extern void fn_023880AC(void);
extern void fn_02388074(void);
extern void fn_02388090(void);
extern void fn_02388058(void);
extern void fn_02388044(void);

static void *const cardi_command_table[13] = {
    (void *)fn_0238811C,
    (void *)fn_02388118,
    (void *)fn_02388104,
    (void *)fn_023880E8,
    (void *)fn_023880C8,
    (void *)fn_02388120,
    (void *)fn_023880AC,
    (void *)fn_02388074,
    (void *)fn_02388090,
    (void *)fn_02388058,
    (void *)fn_02388120,
    (void *)fn_02388044,
    (void *)fn_02388120
};
