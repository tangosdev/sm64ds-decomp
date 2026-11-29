/* SND alarms (ARM7). mwccarm emits the functions in reverse source order. */

extern int fn_02383024(int, int, int);
extern unsigned char unk_3808544[];
extern unsigned char byte_3808544[];
extern void fn_0238219C(void *);
extern void fn_0238244C(void *);
extern void fn_023822A8(void *, int, int, void *, int);
extern long long fn_02381EB0(void);
extern void fn_0238222C(void *, long long, long long, void *, int);

struct SNDAlarmRow { unsigned char a; unsigned char b; char pad[0x3E]; };
struct SNDAlarmWork { char pad1[0xF80]; struct SNDAlarmRow rows[8]; };
extern struct SNDAlarmWork SNDi_Work;

static int fn_02386834(int a1);

void fn_023869CC(void) {
    int i;
    i = 0;
    do {
        SNDi_Work.rows[i].a = 0;
        SNDi_Work.rows[i].b = 0;
        i++;
    } while (i < 8);
}

#pragma opt_propagation off
int fn_02386970(int a1, int a2, int a3, int a4, int a5, int a6) {
    int s5 = a5;
    unsigned char *row = byte_3808544 + (a1 << 6);
    if (byte_3808544[a1 << 6] != 0) {
        fn_0238219C(row + 0x14);
        *row = 0;
    }
    *(int *)(row + 4) = a2;
    *(int *)(row + 8) = a3;
    *(int *)(row + 12) = a4;
    *(int *)(row + 16) = s5;
    row[1] = (unsigned char)a6;
    return a6;
}

#pragma opt_propagation off
int fn_023868A8(int a1) {
    long long v56;
    long long field;
    unsigned char *e;
    long long now;
    int id;
    e = &unk_3808544[a1 << 6];
    if (unk_3808544[a1 << 6] != 0) {
        fn_0238219C(e + 0x14);
        e[0] = 0;
    }
    v56 = *(long long *)(e + 4);
    field = *(long long *)(e + 0xC);
    id = a1 | (e[1] << 8);
    fn_0238244C(e + 0x14);
    if (field == 0)
        fn_023822A8(e + 0x14, (int)v56, (int)(v56 >> 32), fn_02386834, id);
    else {
        now = fn_02381EB0();
        fn_0238222C(e + 0x14, v56 + now, field, fn_02386834, id);
    }
    e[0] = 1;
    return 1;
}

int fn_02386864(int a1) {
    unsigned char *entry = unk_3808544 + (a1 << 6);
    int result = *entry;
    if (result != 0) {
        fn_0238219C(entry + 20);
        entry[1] += 1;
        *entry = 0;
        return 0;
    }
    return result;
}

static int fn_02386834(int a1) {
    int result;
    int channel = 7;
    int zero = 0;
    do {
        result = fn_02383024(channel, a1, zero);
    } while (result < 0);
    return result;
}
