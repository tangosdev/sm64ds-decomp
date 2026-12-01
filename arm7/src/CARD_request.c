/* Table-driven CARD request handlers (ARM7). */

extern int CARDi_EraseBackupSectorCore(int);
extern int CARDi_VerifyBackupCore(int, int, int);
extern int CARDi_WriteBackupCore(int, int, int);
extern int CARDi_ProgramBackupCore(int, int, int);
extern int CARDi_ReadBackupCore(int, int, int);
extern int CARDi_ReadRom(int, int, int, int);
extern int CARDi_ReadRomIDCore(int **);
extern int CARDi_IdentifyBackupCore(int);

void fn_02388120(int **a1) {
    **a1 = 3;
}

void fn_0238811C(void) {
}

void fn_02388118(void) {
}

int fn_02388104(int **a1) {
    return CARDi_IdentifyBackupCore((*a1)[1]);
}

int fn_023880E8(int **a1) {
    int r = CARDi_ReadRomIDCore(a1);
    (*a1)[2] = r;
    return r;
}

int fn_023880C8(int *p) {
    int *cmd = *(int **)p;
    return CARDi_ReadRom(4, cmd[3], cmd[4], cmd[5]);
}

int fn_023880AC(int *p) {
    int *cmd = *(int **)p;
    return CARDi_ReadBackupCore(cmd[3], cmd[4], cmd[5]);
}

int fn_02388090(int *p) {
    int *cmd = *(int **)p;
    return CARDi_ProgramBackupCore(cmd[4], cmd[3], cmd[5]);
}

int fn_02388074(int *p) {
    int *cmd = *(int **)p;
    return CARDi_WriteBackupCore(cmd[4], cmd[3], cmd[5]);
}

int fn_02388058(int *p) {
    int *cmd = *(int **)p;
    return CARDi_VerifyBackupCore(cmd[4], cmd[3], cmd[5]);
}

int fn_02388044(int *p) {
    int *cmd = *(int **)p;
    return CARDi_EraseBackupSectorCore(cmd[4]);
}
