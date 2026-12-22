//cpp

extern "C" void InitialiseVramGlobals(void);
extern "C" int GetVramTex4x4TexelDataStart(void);
extern "C" int GetVramPalStart(void);
extern void Texture_InitRegions(int, int);
extern "C" void PrepareTextureVram(int r0) {
    switch (r0) {
    case 0:
        InitialiseVramGlobals();
        break;
    case 1:
        Texture_InitRegions(GetVramTex4x4TexelDataStart(), GetVramPalStart());
        break;
    }
}
