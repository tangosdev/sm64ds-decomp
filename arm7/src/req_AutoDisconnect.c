/* req_AutoDisconnect.c thin request shim over
 * WMSP_DisconnectCore with the automatic (not user-requested) flag. */

#define WMSP_DisconnectCore fn_02391698

extern int WMSP_DisconnectCore(void *request, int automatic);

int WMSP_AutoDisconnect(void *request) {
    return WMSP_DisconnectCore(request, 1);
}
