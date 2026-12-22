#ifndef ASYNC_JOB_H
#define ASYNC_JOB_H

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*AsyncJobCallback)(int argument);

/* Runs immediately when the worker is already occupied. Returns 1 when the
 * callback completed synchronously, or 0 when a worker was started.
 * stackBase is the stack's base address; zero requests an allocated stack. */
int StartAsyncJob(AsyncJobCallback callback, int argument, int priority, void *stackBase,
                  int stackSize);

/* These jobs ignore the worker argument. */
void LoadBootResources(int unused);
void LoadMultiBootResources(int unused);

#ifdef __cplusplus
}
#endif
#endif
