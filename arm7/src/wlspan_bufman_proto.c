#pragma scheduling off



void *fn_02394E7C(void *list, void *node) {
    extern char *unk_380FFF4;
    extern void *fn_02381C7C(int a, int b, void *payload);
    extern int fn_02394C70(void *list, void *node);
    int *cb;
    void *payload;
    void *got;
    cb = (int *)(unk_380FFF4 + 0x140);
    if (node == 0)
        return 0;
    payload = (char *)node + 12;
    switch (cb[0]) {
    case 0:
        got = fn_02381C7C(cb[1], cb[2], payload);
        break;
    case 1:
        got = ((void *(*)(void *))cb[1])(payload);
        break;
    default:
        break;
    }
    if (got == 0)
        return 0;
    ((unsigned short *)got)[5] = 0xBF1D;
    ((unsigned short *)got)[4] = 0;
    fn_02394C70(list, got);
    return got;
}




int fn_02394DF8(void *list, unsigned short *node) {
    extern char *unk_380FFF4;
    extern int fn_02394B88(void *list, unsigned short *node);
    extern void fn_02381C08(int a, int b, unsigned short *node);
    int *cb;
    int rc;
    cb = (int *)(unk_380FFF4 + 0x140);
    if (node[5] != 0xBF1D)
        return 1;
    rc = fn_02394B88(list, node);
    if (rc == 0) {
        switch (cb[0]) {
        case 0:
            fn_02381C08(cb[1], cb[2], node);
            break;
        case 1:
            ((void (*)(unsigned short *))cb[2])(node);
            break;
        default:
            break;
        }
    }
    return rc;
}





int fn_02394D84(void *a1, void *a2, unsigned short *node) {
    extern int fn_02380884(int key);
    extern void fn_023808C0(int token);
    extern int fn_02394B88(void *list, unsigned short *node);
    extern int fn_02394C70(void *list, unsigned short *node);
    int rc;
    int token;
    if (node[5] != 0xBF1D)
        return 1;
    token = fn_02380884(0x1000000);
    rc = fn_02394B88(a1, node);
    if (rc == 0)
        rc = fn_02394C70(a2, node);
    fn_023808C0(token);
    return rc;
}



int fn_02394D08(unsigned short *list, unsigned short *node) {
    extern int fn_02380884(int key);
    extern void fn_023808C0(int token);
    int token;
    int prev;
    token = fn_02380884(0x1000000);
    if (list[4] == 0) {
        *(int *)node = -1;
        *(unsigned short **)list = node;
    } else {
        prev = *(int *)((char *)list + 4);
        *(int *)node = prev;
        *(unsigned short **)(prev + 4) = node;
    }
    *(int *)((char *)node + 4) = -1;
    node[4] = list[5];
    node[5] = 0xBF1D;
    *(unsigned short **)((char *)list + 4) = node;
    {
        unsigned short *count = list + 4;
        *count = (unsigned short)(*count + 1);
    }
    fn_023808C0(token);
    return 0;
}



int fn_02394C70(unsigned short *list, unsigned short *node) {
    extern int fn_02380884(int key);
    extern void fn_023808C0(int token);
    int token;
    int prev;
    if (node[5] != 0xBF1D)
        return 1;
    if (node[4] != 0)
        return 2;
    token = fn_02380884(0x1000000);
    if (list[4] == 0) {
        *(int *)node = -1;
        *(unsigned short **)list = node;
    } else {
        prev = *(int *)((char *)list + 4);
        *(int *)node = prev;
        *(unsigned short **)(prev + 4) = node;
    }
    *(int *)((char *)node + 4) = -1;
    node[4] = list[5];
    *(unsigned short **)((char *)list + 4) = node;
    {
        unsigned short *count = list + 4;
        *count = (unsigned short)(*count + 1);
    }
    fn_023808C0(token);
    return 0;
}

struct Head {
    int first;
    int last;
    unsigned short count;
    unsigned short id;
};
struct Link {
    int prev;
    int next;
    unsigned short key;
    unsigned short tag;
};


int fn_02394B88(struct Head *a1, struct Link *a2) {
    extern int fn_02380884(int a1);
    extern void fn_023808C0(int a1);
    unsigned short *p;
    int tok;
    if (a2->tag != 0xBF1D)
        return 1;
    if (a2->key != a1->id)
        return 2;
    tok = fn_02380884(0x1000000);
    p = &a1->count;
    *p = (unsigned short)(*p - 1);
    if (a1->count == 0) {
        a1->first = -1;
        a1->last = -1;
    } else if (a2 == (struct Link *)a1->first) {
        a1->first = a2->next;
        *(int *)a1->first = -1;
    } else if (a2 == (struct Link *)a1->last) {
        a1->last = a2->prev;
        *(int *)(a1->last + 4) = -1;
    } else {
        *(int *)a2->next = a2->prev;
        *(int *)(a2->prev + 4) = a2->next;
    }
    a2->key = 0;
    fn_023808C0(tok);
    return 0;
}

int fn_02394B80(int a1) {
    return *(int *)(a1 + 4);
}

int fn_02394B64(int result, int a2) {
    *(int *)result = -1;
    *(int *)(result + 4) = -1;
    *(unsigned short *)(result + 8) = 0;
    *(unsigned short *)(result + 10) = a2;
    return result;
}

#pragma scheduling off



void fn_02394A38(int *a1) {
    extern int dword_380FFF4;
    extern int fn_02381C7C(int a1, int a2, int a3);
    extern int fn_02394B64(int a1, int a2);
    int *glob;
    int *slot;
    int kind;
    int arg;
    int (*fp)(int);
    int result;
    unsigned short *p;
    glob = (int *)dword_380FFF4;
    slot = (int *)((char *)glob + 0x140);
    slot[0] = a1[0];
    slot[1] = a1[1];
    slot[2] = a1[2];
    kind = slot[0];
    switch (kind) {
    case 0:
        result = fn_02381C7C(slot[1], slot[2], 0x81);
        *(int *)((char *)dword_380FFF4 + 0x398) = result;
        break;
    case 1:
        arg = 0x81;
        fp = (int (*)(int))slot[1];
        result = fp(arg);
        *(int *)((char *)dword_380FFF4 + 0x398) = result;
        break;
    default:
        break;
    }
    p = (unsigned short *)((char *)dword_380FFF4 + 0x39C);
    *p = 0;
    p = (unsigned short *)((char *)dword_380FFF4 + 0x3A0);
    *p = 0;
    fn_02394B64((int)((char *)slot + 0x0C), 2);
    fn_02394B64((int)((char *)slot + 0x18), 3);
    fn_02394B64((int)((char *)slot + 0x24), 4);
    fn_02394B64((int)((char *)slot + 0x30), 5);
    fn_02394B64((int)((char *)slot + 0x3C), 6);
    fn_02394B64((int)((char *)slot + 0x48), 7);
    fn_02394B64((int)((char *)slot + 0x54), 8);
    fn_02394B64((int)((char *)slot + 0x60), 9);
    fn_02394B64((int)((char *)slot + 0x6C), 10);
    fn_02394B64((int)((char *)slot + 0x78), 11);
    fn_02394B64((int)((char *)slot + 0x84), 12);
}



void fn_023949DC(void) {
    extern int dword_380FFF4[];
    extern void fn_02394988(int);    int *v0 = (int *)((char *)*(int **)dword_380FFF4 + 320);
    fn_02394988((int)(v0 + 6));
    fn_02394988((int)(v0 + 9));
    fn_02394988((int)(v0 + 12));
    fn_02394988((int)(v0 + 15));
    fn_02394988((int)(v0 + 18));
    fn_02394988((int)(v0 + 21));
    fn_02394988((int)(v0 + 24));
    fn_02394988((int)(v0 + 27));
}



void fn_02394988(int *a1) {
    extern int fn_02394B80(int);
    extern int fn_02394DF8(int, int);
    int v = *a1;
    unsigned h = *(unsigned short *)((char *)a1 + 8);
    if (h == 0)
        return;
    while (v != -1) {
        int t = fn_02394B80(v);
        fn_02394DF8((int)a1, v);
        v = t;
    }
}
