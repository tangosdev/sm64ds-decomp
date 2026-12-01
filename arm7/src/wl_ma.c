/* Wireless MA command translation unit (wl_ma.c). */
#include "src/wl_ma_internal.h"


#define WL_WORK_BYTES (*(unsigned char **)0x0380FFF4)

int fn_0239DDBC(WlMaDataReq *req) {
    unsigned char *req_bytes = (unsigned char *)req;
    unsigned short *bss_fields;
    unsigned short *frame;
    int station;
    bss_fields = (unsigned short *)(WL_WORK_BYTES + 776);
    frame = (unsigned short *)(req_bytes + 16);
    if (*(unsigned short *)(req_bytes + 22) > 0x5E4)
        return 5;
    switch (*(unsigned short *)(WL_WORK_BYTES + 754)) {
    case 1:
        frame[2] = *(unsigned int *)(WL_WORK_BYTES + 932);
        station = fn_0239AD50(frame + 12);
        if (station == 255 || *(unsigned short *)(*(unsigned char **)(WL_WORK_BYTES + 736) + 28 * station) != 64)
            return 10;
        frame[1] = (unsigned short)station;
        if ((unsigned short)(frame[7] & 0xFF) == 0) {
            frame[8] = *(unsigned short *)(*(unsigned char **)(WL_WORK_BYTES + 736) + 28 * station + 18);
        } else {
            frame[8] = frame[7];
            frame[7] = 0;
        }
        if (frame[3] == 0) {
            frame[10] = (unsigned short)((bss_fields[63] | 0x40) & ~0x4000);
            frame[9] = 28;
        } else {
            frame[10] = bss_fields[63];
            if (*(unsigned short *)(WL_WORK_BYTES + 760) == 0)
                frame[9] = (unsigned short)(frame[3] + 28);
            else
                frame[9] = (unsigned short)(frame[3] + 36);
        }
        fn_023969D8(frame + 18, frame + 15);
        fn_023969D8(frame + 15, bss_fields + 44);
        if (station == 0) {
            fn_0239ABA0((WlHeapBufMan *)(WL_WORK_BYTES + 452), req_bytes);
            if ((*(unsigned short *)(WL_WORK_BYTES + 1258) & ~*(unsigned short *)(WL_WORK_BYTES + 1262)) == 0)
                fn_023A06F0();
        } else {
            fn_0239AB20(frame);
            fn_02394D84((WlHeapBufMan *)(WL_WORK_BYTES + 452), (WlHeapBufMan *)(WL_WORK_BYTES + 344), req_bytes);
            fn_023A07BC(0);
        }
        break;
    case 2:
    case 3:
        frame[2] = *(unsigned int *)(WL_WORK_BYTES + 932);
        frame[1] = bss_fields[62];
        if ((unsigned short)(frame[7] & 0xFF) != 0)
            frame[8] = frame[7];
        else
            frame[8] = *(unsigned short *)(*(unsigned char **)(WL_WORK_BYTES + 736) + 28 * (unsigned short)bss_fields[62] + 18);
        if (frame[3] == 0) {
            frame[10] = (unsigned short)((bss_fields[63] | 0x40) & ~0x4000);
            frame[9] = 28;
        } else {
            frame[10] = bss_fields[63];
            if (*(unsigned short *)(WL_WORK_BYTES + 760) == 0)
                frame[9] = (unsigned short)(frame[3] + 28);
            else
                frame[9] = (unsigned short)(frame[3] + 36);
        }
        fn_023969D8(frame + 18, frame + 12);
        fn_023969D8(frame + 12, bss_fields + 44);
        fn_0239AB20(frame);
        fn_02394D84((WlHeapBufMan *)(WL_WORK_BYTES + 452), (WlHeapBufMan *)(WL_WORK_BYTES + 344), req_bytes);
        fn_023A07BC(0);
        break;
    }
    return 129;
}

int fn_0239DC24(WlMaKeyDataReq *req, WlCmdCfm *cfm) {
    unsigned char *req_bytes = (unsigned char *)req;
    unsigned short *cfm_words = (unsigned short *)cfm;
    unsigned char *work;
    unsigned char *p308;
    unsigned char *config;
    int pos;
    unsigned int len;
    int desc_offset;
    unsigned char *desc_base;
    unsigned short *frame;
    unsigned int tail_addr;
    unsigned short *tail;
    work = *(unsigned char **)0x0380FFF4;
    p308 = work + 0x308;
    config = work + 0x2E0;
    pos = 1;
    cfm_words[1] = (unsigned short)pos;
    work = *(unsigned char **)0x0380FFF4;
    if (*(unsigned short *)(work + 0x2F2) != 2)
        return 11;
    len = *(unsigned short *)(req_bytes + 0x10);
    if (len > 0x204)
        return 5;
    if (*(unsigned short *)(work + 0x434) == 0)
        pos = 0;
    desc_offset = pos * 20;
    desc_base = work + desc_offset;
    if (*(unsigned short *)(desc_base + 0x434) != 0)
        return 8;
    if (*(unsigned short *)0x04808094 & 0x8000)
        return 8;
    frame = *(unsigned short **)(desc_base + 0x43C);
    frame[0] = 0;
    frame[2] = 0;
    frame[4] = 20;
    frame[5] = (unsigned short)(*(unsigned short *)(req_bytes + 0x10) + 30);
    frame[6] = 0x118;
    fn_02386958(frame + 8, (u16 *)(p308 + 0x58), (u16 *)(config + 8), MPKEY_ADRS);
    frame[18] = *(unsigned short *)(req_bytes + 0x12);
    len = *(unsigned short *)(req_bytes + 0x10);
    if (len != 0)
        fn_02385400((unsigned char *)frame + 0x26, *(void **)(req_bytes + 0x14), len);
    if (*(unsigned short *)(*(unsigned char **)0x0380FFF4 + 0x61C) & 4) {
        len = *(unsigned short *)(req_bytes + 0x10);
        len = len + 2;
        tail_addr = (unsigned int)((unsigned char *)frame + 0x24) + len;
        tail_addr = tail_addr + 3;
        tail = (unsigned short *)(tail_addr & ~3u);
        tail[0] = 0xB6B8;
        tail[1] = 0x1D46;
    }
    *(unsigned short *)(*(unsigned char **)0x0380FFF4 + desc_offset + 0x434) = 1;
    {
        unsigned short *ctr;
        ctr = (unsigned short *)(*(unsigned char **)0x0380FFF4 + desc_offset + 0x436);
        *ctr = (unsigned short)(*ctr + 1);
    }
    *(unsigned short *)0x04808094 = (unsigned short)((((unsigned int)frame & 0x3FFF) >> 1) | 0x8000);
    return 0;
}

int fn_0239D720(WlMaMpReq *req, WlCmdCfm *cfm) {
    unsigned char *req_bytes = (unsigned char *)req;
    int cfm_bytes = (int)cfm;
    unsigned char *work;
    unsigned int frame_addr;
    unsigned char *txctrl_bytes;
    int send_data;
    int tx_command_flags;
    int station_bit;
    int poll_count;
    unsigned int interval_slots;
    int mp_state_addr;
    unsigned short *tail;
    unsigned short *entry;
    int aid;
    int scan_bit;
    unsigned short empty_entry_len;
    int time_delta;
    int v22;
    int v23;
    int v24;
    int v25;
    unsigned int period;
    unsigned int mp_payload_bytes;
    unsigned int entry_size;

    work = *(unsigned char **)0x0380FFF4;
    txctrl_bytes = work + 0x3E4;
    send_data = 1;
    *(unsigned short *)(cfm_bytes + 2) = 1;
    work = *(unsigned char **)0x0380FFF4;
    if (*(unsigned short *)(work + 0x2F2) != 1)
        return 11;
    if (*(unsigned short *)(txctrl_bytes + 60) != 0)
        return 8;
    frame_addr = *(unsigned int *)(txctrl_bytes + 68);
    if ((*(unsigned short *)(req_bytes + 16) & 0x8000) != 0) {
        if ((*(unsigned short *)(req_bytes + 16) & 2) == 0)
            *(unsigned short *)(req_bytes + 20) = *(unsigned short *)(txctrl_bytes + 148);
        if ((*(unsigned short *)(req_bytes + 16) & 4) == 0)
            *(unsigned short *)(req_bytes + 22) = *(unsigned short *)(txctrl_bytes + 160);
        if ((*(unsigned short *)(req_bytes + 16) & 8) == 0)
            *(unsigned short *)(req_bytes + 24) = *(unsigned short *)(txctrl_bytes + 150);
        if ((*(unsigned short *)(req_bytes + 16) & 0x10) == 0) {
            *(unsigned short *)(req_bytes + 28) = *(unsigned short *)(txctrl_bytes + 156);
            send_data = 0;
        }
    }
    if (*(unsigned short *)(req_bytes + 28) > 0x204)
        return 5;
    station_bit = 2;
    poll_count = 0;
    while (station_bit != 0) {
        if ((*(unsigned short *)(req_bytes + 22) & station_bit) != 0)
            ++poll_count;
        station_bit = (unsigned short)(2 * station_bit);
    }
    *(unsigned short *)(txctrl_bytes + 148) = *(unsigned short *)(req_bytes + 20);
    interval_slots = *(unsigned short *)(req_bytes + 20);
    if ((interval_slots & 0x8000) != 0) {
        *(unsigned short *)(req_bytes + 20) &= 0x7FFF;
        interval_slots = (unsigned)(*(unsigned short *)(req_bytes + 20) - 208) >> 2;
        *(unsigned short *)(frame_addr + 14) = 234;
        if (interval_slots > 0x10000)
            return 5;
    } else if ((*(unsigned short *)(*(unsigned char **)0x0380FFF4 + 1564) & 2) != 0) {
        if (++interval_slots > 0x207)
            return 5;
        *(unsigned short *)(req_bytes + 20) = 4 * interval_slots + 210;
        *(unsigned short *)(frame_addr + 14) = 240;
    } else {
        if (interval_slots > 0x206)
            return 5;
        *(unsigned short *)(req_bytes + 20) = 4 * interval_slots + 208;
        *(unsigned short *)(frame_addr + 14) = 234;
    }
    entry_size = (interval_slots + 9) & 0xFFFFFFFE;
    mp_payload_bytes = entry_size * poll_count;
    mp_state_addr = (int)fn_02394E7C((WlHeapBufMan *)(*(char **)0x0380FFF4 + 332), mp_payload_bytes + 26);
    *(int *)(txctrl_bytes + 144) = mp_state_addr;
    if (*(int *)(txctrl_bytes + 144) == 0)
        return 8;
    *(unsigned short *)(txctrl_bytes + 60) = 1;
    ++*(unsigned short *)(txctrl_bytes + 62);
    *(unsigned short *)(txctrl_bytes + 150) = *(unsigned short *)(req_bytes + 24);
    *(unsigned short *)(txctrl_bytes + 152) = *(unsigned short *)(req_bytes + 22);
    *(unsigned short *)(txctrl_bytes + 154) = 0;
    *(unsigned short *)(txctrl_bytes + 156) = *(unsigned short *)(req_bytes + 28);
    *(unsigned short *)(txctrl_bytes + 158) = *(unsigned short *)(req_bytes + 18);
    *(unsigned short *)frame_addr = 0;
    *(unsigned short *)(frame_addr + 2) = *(unsigned short *)(req_bytes + 22);
    *(unsigned short *)(frame_addr + 4) = 0;
    *(unsigned short *)(frame_addr + 8) = 20;
    *(unsigned short *)(frame_addr + 10) = *(unsigned short *)(req_bytes + 28) + 34;
    *(unsigned short *)(frame_addr + 12) = 552;
    *(unsigned short *)(frame_addr + 14) += (*(unsigned short *)(req_bytes + 20) + 10) * poll_count;
    fn_02386958((void *)(frame_addr + 16), (void *)0x027D650C, (void *)(*(unsigned char **)0x0380FFF4 + 864), (void *)(*(unsigned char **)0x0380FFF4 + 744));
    if (((*(unsigned short *)(req_bytes + 16)) & 0x8000) != 0 && *(unsigned short *)(frame_addr + 34) != 0xFFFF)
        tx_command_flags = 0x4000;
    else {
        tx_command_flags = 0;
        *(unsigned short *)(frame_addr + 34) = 0xFFFF;
    }
    *(unsigned short *)(frame_addr + 36) = *(unsigned short *)(req_bytes + 20);
    *(unsigned short *)(frame_addr + 38) = *(unsigned short *)(req_bytes + 22);
    *(unsigned short *)(frame_addr + 40) = *(unsigned short *)(req_bytes + 30);
    if (send_data != 0 && *(unsigned short *)(req_bytes + 28) != 0)
        fn_02385400((void *)(frame_addr + 42), *(void **)(req_bytes + 32), *(unsigned short *)(req_bytes + 28));
    if ((*(unsigned short *)(*(unsigned char **)0x0380FFF4 + 1564) & 4) != 0) {
        tail = (unsigned short *)((frame_addr + 40) + (*(unsigned short *)(req_bytes + 28) + 2));
        tail = (unsigned short *)(((int)tail + 3) & 0xFFFFFFFC);
        *tail = 0xB6B8;
        tail[1] = 0x1D46;
    }
    *(unsigned short *)(*(int *)(txctrl_bytes + 144) + 12) = 388;
    *(unsigned short *)(*(int *)(txctrl_bytes + 144) + 14) = (mp_payload_bytes + 11) >> 1;
    *(unsigned short *)(*(int *)(txctrl_bytes + 144) + 16) = *(unsigned short *)(req_bytes + 22);
    *(unsigned short *)(*(int *)(txctrl_bytes + 144) + 20) = poll_count;
    *(unsigned short *)(*(int *)(txctrl_bytes + 144) + 22) = entry_size;
    *(unsigned short *)(*(int *)(txctrl_bytes + 144) + 24) = 0;
    entry = (unsigned short *)(*(int *)(txctrl_bytes + 144) + 26);
    aid = 1;
    scan_bit = 2;
    empty_entry_len = 0xFFFF;
    while (scan_bit != 0) {
        if ((*(unsigned short *)(req_bytes + 22) & scan_bit) != 0) {
            *entry = empty_entry_len;
            entry[1] = 0;
            entry[3] = 0;
            entry[2] = aid;
            entry = (unsigned short *)((char *)entry + entry_size);
        }
        scan_bit = (unsigned short)(2 * scan_bit);
        ++aid;
    }
    *(unsigned short *)0x048080C4 = *(unsigned short *)(req_bytes + 20);
    *(unsigned short *)0x048080C0 = *(unsigned short *)(frame_addr + 14);
    time_delta = 0x10000 - *(unsigned short *)(req_bytes + 26);
    if (*(unsigned short *)(req_bytes + 24) == 0) {
        v22 = ((*(unsigned short *)(req_bytes + 28) + 34) * 4) + 96;
        v25 = *(unsigned short *)(req_bytes + 20) * poll_count + 904;
        v25 = v22 + v25 + 50;
        v22 = fn_0238D7A0(v25, 10);
        v23 = OS_DisableInterrupts();
        *(unsigned short *)0x04808118 = v22;
        *(unsigned short *)0x04808090 = ((frame_addr & 0x3FFF) >> 1) | 0x8000 | tx_command_flags;
        OS_RestoreInterrupts(v23);
    } else {
        v24 = OS_DisableInterrupts();
        v25 = fn_0238D7A0((time_delta + *(unsigned short *)0x048080F8) & 0xFFFF, 10);
        period = *(unsigned short *)(req_bytes + 24);
        if (v25 + 3 < period) {
            *(unsigned short *)0x04808118 = period - v25 - 1;
            *(unsigned short *)0x04808090 = ((frame_addr & 0x3FFF) >> 1) | 0x8000 | tx_command_flags;
            OS_RestoreInterrupts(v24);
        } else {
            OS_RestoreInterrupts(v24);
            fn_02394DF8((WlHeapBufMan *)(*(int *)0x0380FFF4 + 332), (void *)*(int *)(txctrl_bytes + 144));
            *(unsigned short *)(txctrl_bytes + 60) = 0;
            --*(unsigned short *)(txctrl_bytes + 62);
            return 5;
        }
    }
    return 0;
}

/* Queue a test data frame without a command completion transaction. */
int fn_0239D6BC(WlMaDataReq *req, WlCmdCfm *cfm) {
    cfm->length = 1;
    req->header.command = 0xFFFF;
    WlTxHeapFrame *frame = &req->frame;
    frame->station = 0;
    frame->frame.length = frame->bodyLength;
    CAM_IncFrameCount(frame);
    MoveHeapBuf(&wlWorkPlain->heap.requestCmd, wlWorkPlain->heap.txPri, req);
    TxqPri0(0);
    return 0;
}

/* Clear the TX paths selected by the request flags. */
int fn_0239D670(WlParamReq *req, WlCmdCfm *cfm) {
    cfm->length = 1;
    if (req->param[0] & 1)
        ClearTxKeyData();
    if (req->param[0] & 2)
        ClearTxMp();
    if (req->param[0] & 4)
        ClearTxData();
    return 0;
}

/* Finishes a data-request buffer after TX: move the confirm header back over
 * the request command, report the hardware TX status, and hand the buffer to
 * the WMSP indication queue. */
int fn_0239D638(WlHeapBufMan *man, WlMaDataReq *req) {
    WlMaDataConfirm *cfm = (WlMaDataConfirm *)((u16 *)req + req->header.length + 8);

    req->header.command = cfm->cfm.command;
    cfm->cfm.length = 2;
    cfm->cfm.result = 0;
    cfm->status = req->frame.frame.status;
    return SendMessageToWmDirect(man, req);
}
