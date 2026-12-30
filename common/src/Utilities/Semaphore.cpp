#include "PrecompiledHeader.h"
#include "Threading.h"
#include "wxBaseTools.h"
#include "wxGuiTools.h"
#include "ThreadingInternal.h"

#ifdef __APPLE__
#include <mach/mach.h>
#include <mach/semaphore.h>
#include <mach/task.h>

Threading::Semaphore::Semaphore() {
semaphore_create(mach_task_self(), &m_sema, SYNC_POLICY_FIFO, 0);
}
Threading::Semaphore::~Semaphore() {
semaphore_destroy(mach_task_self(), m_sema);
}
void Threading::Semaphore::Reset() {
semaphore_destroy(mach_task_self(), m_sema);
semaphore_create(mach_task_self(), &m_sema, SYNC_POLICY_FIFO, 0);
}
void Threading::Semaphore::Post() {
semaphore_signal(m_sema);
}
void Threading::Semaphore::Post(int multiple) {
while (multiple > 0) {
multiple--;
semaphore_signal(m_sema);
}
}
void Threading::Semaphore::WaitWithoutYield() {
pxAssertMsg(!wxThread::IsMain(), "Unyielding semaphore wait issued from the main/gui thread. Please use Wait() instead.");
semaphore_wait(m_sema);
}
bool Threading::Semaphore::WaitWithoutYield(const wxTimeSpan& timeout) {
wxLongLong ms = timeout.GetMilliseconds();
mach_timespec_t ts;
ts.tv_sec = (unsigned int)(ms.GetValue() / 1000);
ts.tv_nsec = (int)((ms.GetValue() % 1000) * 1000000);
return semaphore_timedwait(m_sema, ts) == KERN_SUCCESS;
}
void Threading::Semaphore::Wait() {
WaitWithoutYield();
}
bool Threading::Semaphore::Wait(const wxTimeSpan& timeout) {
return WaitWithoutYield(timeout);
}
int Threading::Semaphore::Count() {
return 0;
}
#endif