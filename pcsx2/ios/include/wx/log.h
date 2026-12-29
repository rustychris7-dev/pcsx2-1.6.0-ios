/*  PCSX2 iOS headless shim: wx/log.h
 *  Logs go to stderr via fprintf; no wxWidgets logging subsystem.
 */

#pragma once

#include <wx/string.h>
#include <cstdio>

class wxLog
{
    static inline bool s_enabled = true;

public:
    static bool IsEnabled() { return s_enabled; }
    static bool EnableLogging(bool enable = true)
    {
        bool prev = s_enabled;
        s_enabled = enable;
        return prev;
    }
    static void LogMessage(const wxChar* fmt, ...)
    {
        if (!s_enabled || !fmt)
            return;
        va_list args;
        va_start(args, fmt);
        std::vfwprintf(stderr, fmt, args);
        std::fputc('\n', stderr);
        va_end(args);
    }
};

class wxLogNull
{
    bool m_prev;

public:
    wxLogNull() : m_prev(wxLog::EnableLogging(false)) {}
    ~wxLogNull() { wxLog::EnableLogging(m_prev); }
};

#define wxLogMessage(...) wxLog::LogMessage(__VA_ARGS__)
#define wxLogError(...)   wxLog::LogMessage(__VA_ARGS__)
#define wxLogWarning(...) wxLog::LogMessage(__VA_ARGS__)
#define wxLogDebug(...)   wxLog::LogMessage(__VA_ARGS__)
#define wxLogVerbose(...) wxLog::LogMessage(__VA_ARGS__)
#define wxLogTrace(...)   wxLog::LogMessage(__VA_ARGS__)
#define wxLogFatalError(...) wxLog::LogMessage(__VA_ARGS__)
