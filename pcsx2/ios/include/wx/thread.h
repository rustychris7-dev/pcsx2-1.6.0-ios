/*  PCSX2 iOS headless shim: wx/thread.h */

#pragma once

#include <pthread.h>
#include <unistd.h>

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
};

class wxTimeSpan
{
    long long m_microseconds = 0;

public:
    wxTimeSpan() = default;
    explicit wxTimeSpan(long long microseconds) : m_microseconds(microseconds) {}
    static wxTimeSpan Milliseconds(long long ms) { return wxTimeSpan(ms * 1000); }
    static wxTimeSpan Seconds(long long sec) { return wxTimeSpan(sec * 1000000); }
    long long GetMilliseconds() const { return m_microseconds / 1000; }
    long long GetMicroseconds() const { return m_microseconds; }
};
