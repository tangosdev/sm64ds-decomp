/* Thread scheduler state through the idle stack, plus OS_InitLock's
 * flag at 0x020a6124 (it is the first of the four equal words). Definition
 * order is the size-sort permutation. data_020a613c and data_020a6148 are
 * fields of OSi_ThreadInfo. */
#include "types.h"
#include "nitro/hw/mmap_tcm.h"
#include "nitro/os/thread.h"

#define OSi_IDLE_CHECKNUM_SIZE (sizeof(u32) * 2 + HW_SVC_STACK_SIZE)
#define OSi_IDLE_SVC_SIZE (sizeof(u32) * 32)
#define OSi_IDLE_THREAD_STACK_SIZE (OSi_IDLE_CHECKNUM_SIZE + OSi_IDLE_SVC_SIZE)

u32 data_020a6124;
OSThread **OSi_CurrentThreadPtr;
OSSwitchThreadCallback OSi_SystemCallbackInSwitchThread;
int OSi_IsThreadInitialized;
OSThreadInfo OSi_ThreadInfo;
OSThread OSi_IdleThread;
u32 OSi_IdleThreadStack[OSi_IDLE_THREAD_STACK_SIZE / sizeof(u32)];
OSThread OSi_LauncherThread;

typedef char thread_info_extent[sizeof OSi_ThreadInfo == 0x54 ? 1 : -1];
typedef char thread_extent[sizeof(OSThread) == 0x94 ? 1 : -1];
typedef char idle_stack_extent[sizeof OSi_IdleThreadStack == 200 ? 1 : -1];
