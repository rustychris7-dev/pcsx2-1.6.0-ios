#pragma once
#include <wx/string.h>
#include <cstdio>
#include <cstdarg>

class wxLog {
public:
    static void SetActiveTarget(wxLog*) {}
    static wxLog* SetActiveTarget(wxLog&){ return nullptr; }`n    static bool EnableLogging(bool = true) { return false; }`n    static void SetLogLevel(int) {}
};
class wxLogNull { public: wxLogNull(){} ~wxLogNull(){} };
class wxMessageOutputDebug {
public:
    void Printf(const char* fmt, ...) {
        va_list args; va_start(args, fmt); vfprintf(stderr, fmt, args); va_end(args);
    }
    void Printf(const wchar_t* fmt, ...) {
        // Minimal stub
        (void)fmt;
    }
};
inline void wxLogError(const char*, ...) {}
inline void wxLogWarning(const char*, ...) {}
inline void wxLogMessage(const char*, ...) {}