/* The mounted-archive index and the thirteen 4-byte tags.
 * data_0208eb54 is -1 for none. mwccarm's .data size sort places that
 * byte first and then vs2, ar0, c2d, cef, cee, ces, vs1, en1, vs3, ar1,
 * cei, vs4, ceg; the definitions are the permutation that produces it.
 * The three zero bytes after the index are alignment padding. */
#include "types.h"
#include "private/arm9_archive_table.h"

char data_0208eb84[4] = "vs4";
char data_0208eb80[4] = "cei";
char data_0208eb7c[4] = "ar1";
char data_0208eb78[4] = "vs3";
char data_0208eb74[4] = "en1";
signed char data_0208eb54 = -1;
char data_0208eb5c[4] = "ar0";
char data_0208eb68[4] = "cee";
char data_0208eb64[4] = "cef";
char data_0208eb60[4] = "c2d";
char data_0208eb6c[4] = "ces";
char data_0208eb58[4] = "vs2";
char data_0208eb70[4] = "vs1";
char data_0208eb88[4] = "ceg";
