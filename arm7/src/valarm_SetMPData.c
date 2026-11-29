/* valarm_SetMPData.c candidate: recovered names, retail link symbols preserved by macros. */

#define WMSP_GetWork fn_0238E688
#define WMSP_AddRssiToList fn_0238E158
#define WMSP_GetAverageLinkLevel fn_0238E0E4
#define OS_DisableInterrupts fn_02382AC4
#define OS_RestoreInterrupts fn_02382AD8
#define WMSP_SendMaMP fn_02393A90
#define WMSP_SendMaKeyData fn_02393C18
#define WMSP_VAlarmSetMPData fn_02392CF0
#define WMSP_KickNextMP_Parent fn_02392CB4
#define WMSP_KickNextMP_Child fn_02392C80

extern int *fn_0238E688(void);
extern void fn_0238E158(int);
extern int fn_0238E0E4(void);
extern int fn_02382AC4(void);
extern void fn_02382AD8(int);
extern void fn_02393A90(int);
extern void fn_02393C18(void);

void WMSP_VAlarmSetMPData(void) {
    int *base;
    unsigned short *obj;
    int flag;
    int token;
    base = WMSP_GetWork();
    obj = *(unsigned short **)base[1412];
    obj[68] = 1;
    {
        unsigned short *countdown;
        countdown = obj + 94;
        *countdown = (unsigned short)(*countdown - 1);
        if (obj[94] == 0) {
        if (obj[93] != 0xFFFF) {
            WMSP_AddRssiToList(obj[93] & 0xFF);
            obj[92] = (unsigned short)WMSP_GetAverageLinkLevel();
            obj[93] = 0xFFFF;
        }
            obj[94] = 4;
        }
    }
    if (obj[0] == 9) {
        unsigned short *sum;
        token = OS_DisableInterrupts();
        flag = obj[31] == 0;
        sum = obj + 31;
        *sum = (unsigned short)(*sum + obj[30]);
        if (obj[31] > 0x100)
            obj[31] = 0x100;
        if (flag != 0 && obj[31] != 0)
            flag = 1;
        else
            flag = 0;
        OS_RestoreInterrupts(token);
        if (flag != 0)
            WMSP_SendMaMP(0xFFFF);
        if (obj[73] == 1) {
            unsigned short *timer;
            timer = obj + 78;
            *timer = (unsigned short)(*timer - 1);
            if (obj[78] == 0) {
                obj[77] = 1;
                obj[78] = 0x3C;
            }
        }
    } else if (obj[0] == 10) {
        flag = 0;
        token = OS_DisableInterrupts();
        if (obj[29] == 1 && *(int *)((char *)obj + 0x92C) != 1) {
            flag = 1;
            obj[29] = 0;
        }
        OS_RestoreInterrupts(token);
        if (flag == 1)
            WMSP_SendMaKeyData();
    }
}



void WMSP_KickNextMP_Parent(int *arg) {
    int *base;
    unsigned short *obj;
    unsigned short mode;
    unsigned int value;
    base = WMSP_GetWork();
    obj = *(unsigned short **)base[1412];
    mode = *obj;
    if (mode == 9) {
        value = (unsigned int)(arg[1] << 16);
        value >>= 16;
        WMSP_SendMaMP((int)value);
    }
}



void WMSP_KickNextMP_Child(void) {
    int *base;
    unsigned short *obj;
    unsigned short mode;
    base = WMSP_GetWork();
    obj = *(unsigned short **)base[1412];
    mode = *obj;
    if (mode == 10)
        WMSP_SendMaKeyData();
}
