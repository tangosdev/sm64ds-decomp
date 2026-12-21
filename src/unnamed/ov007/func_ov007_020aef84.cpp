//cpp

extern "C" void InputLock_Set(int i);
extern "C" void RequestScreenFade(int kind, int flags, void (*onEnd)(void));
extern "C" void func_ov007_020b0520(void);

void func_ov007_020aef84(void) {
    InputLock_Set(0);
    RequestScreenFade(2, 1, func_ov007_020b0520);
}
