/* Table-driven CARD request handlers (ARM7). */

extern int fn_0238750C(int);
extern int fn_0238755C(int, int, int);
extern int fn_023875FC(int, int, int);
extern int fn_023876D0(int, int, int);
extern int fn_023877A4(int, int, int);
extern int fn_02387D38(int, int, int, int);
extern int fn_02387DB0(int **);
extern int fn_0238780C(int);

void fn_02388120(int **a1) {
    **a1 = 3;
}

void fn_0238811C(void) {
}

void fn_02388118(void) {
}

int fn_02388104(int **a1) {
    return fn_0238780C((*a1)[1]);
}

int fn_023880E8(int **a1) {
    int r = fn_02387DB0(a1);
    (*a1)[2] = r;
    return r;
}

int fn_023880C8(int *p) {
    int *cmd = *(int **)p;
    return fn_02387D38(4, cmd[3], cmd[4], cmd[5]);
}

int fn_023880AC(int *p) {
    int *cmd = *(int **)p;
    return fn_023877A4(cmd[3], cmd[4], cmd[5]);
}

int fn_02388090(int *p) {
    int *cmd = *(int **)p;
    return fn_023876D0(cmd[4], cmd[3], cmd[5]);
}

int fn_02388074(int *p) {
    int *cmd = *(int **)p;
    return fn_023875FC(cmd[4], cmd[3], cmd[5]);
}

int fn_02388058(int *p) {
    int *cmd = *(int **)p;
    return fn_0238755C(cmd[4], cmd[3], cmd[5]);
}

int fn_02388044(int *p) {
    int *cmd = *(int **)p;
    return fn_0238750C(cmd[4]);
}
