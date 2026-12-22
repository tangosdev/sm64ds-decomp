/* The game's checked wrappers around the NitroSDK FS calls. Each forwards its
 * arguments to the SDK function and, on failure, hands its own name string to
 * HaltOnFileError and crashes. The names come from those strings:
 *   0x0208eb8c "myFS_OpenFile"          0x0208ec74 "myFS_OpenFileFast"
 *   0x0208eb9c "myFS_ReadFile"          0x0208ecc4 "myFS_OpenFileDirect"
 *   0x0208ecd8 "myFS_ConvertPathToFileID"
 * HaltOnFileError records the string in data_0209d3c0 and sleeps the thread
 * when CheckFileResult(0) is nonzero. myFS_ReadFile treats a short read as a
 * failure. */
#include "types.h"
#include "nitro/fs/file.h"
#include "nitro/os/thread.h"
#include "nitro/os/system.h"

extern int CheckFileResult(int);
extern void *data_0209d3c0;
char data_0208ecc4[20] = "myFS_OpenFileDirect";
char data_0208ecd8[28] = "myFS_ConvertPathToFileID";
extern char data_0208ec74;
extern int data_0208eb8c[];
extern char data_0208eb9c;

void HaltOnFileError(void *c) {
    if (CheckFileResult(0) == 0)
        return;
    data_0209d3c0 = c;
    OS_SleepThread(0);
}

/* recovered: the ROM reaches FS_ConvertPathToFileID with r0 and r1 still holding this
 * function's own two arguments (push {r4, lr} / bl FS_ConvertPathToFileID / movs r4, r0),
 * so both parameters are real and are forwarded. Every caller in the image
 * already passes two: LoadFileByPath, ReadFileByPath, GetFileIDByPath. */
int myFS_ConvertPathToFileID(FSFileID *p_file_id, const char *path) {
    int r = FS_ConvertPathToFileID(p_file_id, path);
    if (!r) {
        HaltOnFileError(data_0208ecd8);
        OS_Terminate();
    }
    return r;
}

int myFS_OpenFileDirect(FSFile *p_file, FSArchive *p_arc, u32 image_top, u32 image_bottom,
                        u32 file_index) {
    int r = FS_OpenFileDirect(p_file, p_arc, image_top, image_bottom, file_index);
    if (r == 0) {
        HaltOnFileError(&data_0208ecc4);
        OS_Terminate();
    }
    return r;
}

int myFS_OpenFileFast(FSFile *p_file, FSFileID id) {
    int r = FS_OpenFileFast(p_file, id);
    if (r == 0) {
        HaltOnFileError(&data_0208ec74);
        OS_Terminate();
    }
    return r;
}

/* recovered: both arguments ride through. The body is push {r4, lr} / bl
 * FS_OpenFile / movs r4, r0, so r0 (the FSFile) and r1 (the path) reach the
 * callee untouched. LoadAndMountArchive already calls this with two. */
int myFS_OpenFile(FSFile *p_file, const char *path) {
    int r = FS_OpenFile(p_file, path);
    if (!r) {
        HaltOnFileError(data_0208eb8c);
        OS_Terminate();
    }
    return r;
}

int myFS_ReadFile(FSFile *p_file, void *dst, int len) {
    char buf[256];
    int r = FS_ReadFile(p_file, dst, len);
    if (r != len) {
        HaltOnFileError(&data_0208eb9c);
        FS_GetPathName(p_file, buf, 256);
        OS_Terminate();
    }
    return r;
}
