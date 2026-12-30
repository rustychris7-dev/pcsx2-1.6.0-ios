/*  PCSX2 iOS headless shim: wx/datetime.h */
#pragma once
#include <wx/string.h>
#include <ctime>
#include <cstdint>

class wxTimeSpan {
    long long m_ms = 0;
public:
    wxTimeSpan() = default;
    explicit wxTimeSpan(long hours, long minutes, long seconds=0, long msec=0)
        : m_ms((((hours * 60LL) + minutes) * 60LL + seconds) * 1000LL + msec) {}
    explicit wxTimeSpan(long long microseconds) : m_ms(microseconds / 1000) {}

    static wxTimeSpan Milliseconds(long long ms) { wxTimeSpan t; t.m_ms = ms; return t; }
    static wxTimeSpan Seconds(long long s) { return Milliseconds(s * 1000); }
    static wxTimeSpan Minutes(long long m) { return Seconds(m * 60); }
    static wxTimeSpan Hours(long long h) { return Minutes(h * 60); }

    long long GetMilliseconds() const { return m_ms; }
    long long GetMillisecond() const { return m_ms % 1000; }
    long long GetSeconds() const { return m_ms / 1000; }
    long long GetValue() const { return m_ms; }
    long long GetMicroseconds() const { return m_ms * 1000; }

    wxTimeSpan Subtract(const wxTimeSpan& other) const { wxTimeSpan t; t.m_ms = m_ms - other.m_ms; return t; }
    wxTimeSpan operator-(const wxTimeSpan& o) const { return Subtract(o); }
    wxTimeSpan operator+(const wxTimeSpan& o) const { wxTimeSpan t; t.m_ms = m_ms + o.m_ms; return t; }
    wxTimeSpan& operator+=(const wxTimeSpan& o) { m_ms += o.m_ms; return *this; }
    wxTimeSpan& operator-=(const wxTimeSpan& o) { m_ms -= o.m_ms; return *this; }
    bool operator<(const wxTimeSpan& o) const { return m_ms < o.m_ms; }
    bool operator>(const wxTimeSpan& o) const { return m_ms > o.m_ms; }
    bool operator<=(const wxTimeSpan& o) const { return m_ms <= o.m_ms; }
    bool operator>=(const wxTimeSpan& o) const { return m_ms >= o.m_ms; }
    bool operator==(const wxTimeSpan& o) const { return m_ms == o.m_ms; }
    bool operator!=(const wxTimeSpan& o) const { return m_ms != o.m_ms; }
};

class wxDateTime
{
    std::time_t m_t = 0;
    long m_ms = 0;
public:
    wxDateTime() = default;
    static wxDateTime Now() { wxDateTime d; d.m_t = std::time(nullptr); return d; }
    static wxDateTime UNow() { return Now(); }
    static wxDateTime Today() { return Now(); }
    static wxDateTime GetTimeNow() { return Now(); }
    static const int GMT0_ = 0; static const int GMT9 = 9; static const int UTC_ = 0;
    wxDateTime& SetToGMT(bool = false) { return *this; }
    int GetYear(int = 0) const { return 0; }
    unsigned short GetMonth(int = 0) const { return 0; }
    unsigned short GetDay(int = 0) const { return 0; }
    unsigned short GetHour(int = 0) const { return 0; }
    unsigned short GetMinute(int = 0) const { return 0; }
    unsigned short GetSecond(int = 0) const { return 0; }
    static wxDateTime UNow() { return Now(); }
    wxDateTime ToGMT(bool = false) const { return *this; }
    static void SetTimeZone(int){}
    bool IsValid() const { return m_t != 0; }
    wxString Format(const wxString& = wxString()) const { return wxString(); }
    wxString FormatISODate() const { return wxString(); }
    wxString FormatISOTime() const { return wxString(); }
    std::time_t GetTicks() const { return m_t; }
    long GetMillisecond() const { return m_ms; }

    wxTimeSpan Subtract(const wxDateTime& other) const {
        return wxTimeSpan::Milliseconds((long long)(m_t - other.m_t) * 1000 + (m_ms - other.m_ms));
    }
    wxDateTime operator+(const wxTimeSpan& span) const {
        wxDateTime d = *this;
        long long ms = (long long)m_t * 1000 + m_ms + span.GetMilliseconds();
        d.m_t = (std::time_t)(ms / 1000);
        d.m_ms = (long)(ms % 1000);
        return d;
    }
    wxDateTime operator-(const wxTimeSpan& span) const { return (*this) + wxTimeSpan::Milliseconds(-span.GetMilliseconds()); }
    wxTimeSpan operator-(const wxDateTime& other) const { return Subtract(other); }
    bool operator<(const wxDateTime& o) const { return m_t < o.m_t || (m_t == o.m_t && m_ms < o.m_ms); }
    bool operator>(const wxDateTime& o) const { return o < *this; }
    bool operator<=(const wxDateTime& o) const { return !(*this > o); }
    bool operator>=(const wxDateTime& o) const { return !(*this < o); }
    bool operator==(const wxDateTime& o) const { return m_t == o.m_t && m_ms == o.m_ms; }
    bool operator!=(const wxDateTime& o) const { return !(*this == o); }
};

enum wxDateTime_tz { Local=0, GMT0=0, GMT9=9, UTC=0 };
class wxDateSpan { public: wxDateSpan(int=0,int=0,int=0,int=0){} };
