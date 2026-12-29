/*  PCSX2 iOS headless shim: wx/datetime.h */
#pragma once
#include <wx/string.h>
#include <ctime>
#include <cstdint>

class wxDateTime
{
    std::time_t m_t = 0;
public:
    wxDateTime() = default;
    static wxDateTime Now() { wxDateTime d; d.m_t = std::time(nullptr); return d; }
    static wxDateTime UNow() { return Now(); }
    static wxDateTime Today() { return Now(); }
    bool IsValid() const { return m_t != 0; }
    wxString Format(const wxString& = wxString()) const { return wxString(); }
    wxString FormatISODate() const { return wxString(); }
    wxString FormatISOTime() const { return wxString(); }
    std::time_t GetTicks() const { return m_t; }
};

class wxDateSpan { public: wxDateSpan(int=0,int=0,int=0,int=0){} };
class wxTimeSpan {
    long long m_ms = 0;
public:
    wxTimeSpan() = default;
    static wxTimeSpan Milliseconds(long long ms) { wxTimeSpan t; t.m_ms = ms; return t; }
    static wxTimeSpan Seconds(long long s) { return Milliseconds(s*1000); }
    long long GetMilliseconds() const { return m_ms; }
};
