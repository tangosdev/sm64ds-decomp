/* storage 0x023803C8 runtime 0x037F8260 size 0xA0 wram ARM.
 * No pool, ten BL calls (OS_Terminate is AM9's). */

extern int OS_GetArenaHi(int a1);
extern int OS_GetArenaLo(int a1);
extern int OS_InitAlloc(int a1, int a2, int a3, int a4);
extern int fn_02382D2C(int a1, int a2, int a3);
extern int OS_SetArenaLo(int a1, int a2);
extern int OS_CreateHeap(int a1, int a2, int a3);
extern int OS_SetCurrentHeap(int a1, int a2);
extern void OS_Terminate(void);

int fn_023803C8(void) {
    int v0 = OS_GetArenaHi(8);
    int v2 = OS_InitAlloc(8, OS_GetArenaLo(8), v0, 1);
    int v3 = OS_GetArenaHi(8);
    fn_02382D2C(v2, 0, v3 - v2);
    OS_SetArenaLo(8, v2);
    v0 = OS_GetArenaHi(8);
    v3 = OS_CreateHeap(8, OS_GetArenaLo(8), v0);
    if (v3 < 0)
        OS_Terminate();
    OS_SetCurrentHeap(8, v3);
    return v3;
}
