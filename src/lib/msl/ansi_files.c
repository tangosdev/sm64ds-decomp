/* MSL ansi_files.c: the three console FILEs. __flush_all walks them by
 * index. The buffers are the BSS blocks at data_020aa2d4, data_020aa1d4
 * and data_020aa0d4; the procs are the semihosted console IO. */
#include "file_struc.h"

extern unsigned char data_020aa0d4[];
extern unsigned char data_020aa1d4[];
extern unsigned char data_020aa2d4[];

extern int __read_console(__file_handle file, unsigned char *buff, size_t *count,
                          __idle_proc idle_proc);
extern int __write_console(__file_handle file, unsigned char *buff, size_t *count,
                           __idle_proc idle_proc);
extern int __close_console(__file_handle file);

/* open_mode 0, buffer_mode 1 is line-buffered, 0 is unbuffered.
 * file_kind __console_file. stdin reads; stdout and stderr write. */
FILE __files[3] = {
    {
        0,
        {0, __read, 1, __console_file, 0, 0},
        {0, 0, 0, 0},
        0,
        0,
        0,
        {0, 0},
        0,
        data_020aa2d4,
        0x100,
        data_020aa2d4,
        0,
        0,
        0,
        0,
        0,
        __read_console,
        __write_console,
        __close_console,
        0,
    },
    {
        1,
        {0, __write, 1, __console_file, 0, 0},
        {0, 0, 0, 0},
        0,
        0,
        0,
        {0, 0},
        0,
        data_020aa1d4,
        0x100,
        data_020aa1d4,
        0,
        0,
        0,
        0,
        0,
        __read_console,
        __write_console,
        __close_console,
        0,
    },
    {
        2,
        {0, __write, 0, __console_file, 0, 0},
        {0, 0, 0, 0},
        0,
        0,
        0,
        {0, 0},
        0,
        data_020aa0d4,
        0x100,
        data_020aa0d4,
        0,
        0,
        0,
        0,
        0,
        __read_console,
        __write_console,
        __close_console,
        0,
    },
};
