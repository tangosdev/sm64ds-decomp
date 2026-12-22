//cpp
/* Which part of a course a sublevel belongs to. gLevelPartTable is that table.
 * sLevelPartInit exists so this file emits the empty initializer at
 * 0x02074dbc (bx lr, no relocations), between Sound.cpp and
 * SublevelToLevel.cpp. The object is deadstripped: the initializer never
 * references it, and a .bss byte in this gap would shift every later symbol.
 */
extern const signed char gLevelPartTable[52] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 1, 0, 1, 0, 0, 1, 0, 0, 1, 0, 1,
    2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 1, 0, 0,
};

signed char GetLevelPart(int idx) {
    return gLevelPartTable[idx];
}

struct LevelPartInit {
    LevelPartInit() {}
};
static LevelPartInit sLevelPartInit;
