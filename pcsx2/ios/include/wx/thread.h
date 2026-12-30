/*  PCSX2 iOS headless shim: wx/thread.h */

#pragma once

#include <pthread.h>
#include <unistd.h>
#include <wx/datetime.h>

class wxThread
{
public:
    static bool IsMain() {
#if defined(__APPLE__)
        return pthread_main_np() == 1;
#else
        // Linux/Ubuntu syntax-check build: no portable main-thread query here.
        return true;
#endif
    }
    static void Sleep(unsigned long ms) { usleep(ms * 1000); }
    static void Yield() {}`n    static bool IsMain() { return true; }
};

class wxMutex {
public:
    enum { wxMUTEX_DEFAULT };
    wxMutex(int = wxMUTEX_DEFAULT) {}
    void Lock() {}
    void Unlock() {}
};
class wxMutexLocker { public: wxMutexLocker(wxMutex&){} };
