//cpp
// Clears count eight-byte OAM entries, both words of each
// (func_ov007_020b7594 clears the display's two 128-entry OAM buffers).
extern "C" void OamBuffer_Clear(int (*words)[2], unsigned count) {
    for (unsigned i = 0; i < count; i++) {
        words[i][1] = 0;
        words[i][0] = words[i][1];
    }
}
