/*  PCSX2 iOS headless shim: wx/string.h
 *  Minimal std::string-backed replacement for the wxString API used by
 *  PCSX2 1.6.0 core/Utilities headers. No wxWidgets dependency.
 */

#pragma once

#include <algorithm>
#include <cctype>
#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <codecvt>
#include <locale>
#include <type_traits>

#include <wx/defs.h>
#include <wx/wxcrt.h>

#ifndef wxT
#define wxT(x) L##x
#endif
#ifndef _T
#define _T(x) L##x
#endif
#ifndef wxT_2
#define wxT_2(x) L##x
#endif
#ifndef wxS
#define wxS(x) L##x
#endif

#ifndef wxChar
typedef wchar_t wxChar;
#endif
typedef std::string wxStdString;

#define wxEmptyString wxString()
#define wxNOT_FOUND (-1)
#ifndef __WXFUNCTION__
#define __WXFUNCTION__ __func__
#endif

class wxMBConvUTF8 {};
class wxMBConv {};
static const wxMBConvUTF8 wxConvUTF8;

class wxCharBuffer
{
    std::string m_data;

public:
    wxCharBuffer() = default;
    wxCharBuffer(const std::string& s) : m_data(s) {}
    wxCharBuffer(const char* s) : m_data(s ? s : "") {}
    wxCharBuffer(const wxCharBuffer&) = default;
    wxCharBuffer& operator=(const wxCharBuffer&) = default;

    const char* data() const { return m_data.c_str(); }
    size_t length() const { return m_data.size(); }
    operator const char*() const { return m_data.c_str(); }
};

class wxWCharBuffer
{
    std::wstring m_data;

public:
    wxWCharBuffer() = default;
    explicit wxWCharBuffer(const std::wstring& s) : m_data(s) {}

    const wxChar* data() const { return m_data.c_str(); }
    size_t length() const { return m_data.size(); }
    operator const wxChar*() const { return m_data.c_str(); }
};

namespace wx_ios_detail
{
inline std::string wide_to_utf8(const wchar_t* s)
{
    if (!s)
        return std::string();
    static std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
    return conv.to_bytes(s);
}

inline std::wstring utf8_to_wide(const char* s)
{
    if (!s)
        return std::wstring();
    static std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
    return conv.from_bytes(s);
}
} // namespace wx_ios_detail

class wxString
{
    std::string m_utf8;

public:
    static const size_t npos = static_cast<size_t>(-1);

    wxString() = default;
    wxString(const char* s) : m_utf8(s ? s : "") {}
    wxString(const char* s, const wxMBConvUTF8&) : m_utf8(s ? s : "") {}
    wxString(const wchar_t* s) : m_utf8(wx_ios_detail::wide_to_utf8(s)) {}
    wxString(char c) : m_utf8(1, c) {}
    wxString(wchar_t c) : m_utf8(wx_ios_detail::wide_to_utf8(std::wstring(1, c).c_str())) {}
    wxString(const std::string& s) : m_utf8(s) {}
    wxString(const wxCharBuffer& b) : m_utf8(b.data()) {}
    wxString(size_t n, char c) : m_utf8(n, c) {}
    wxString(const wxString&) = default;
    wxString(wxString&&) = default;

    wxString& operator=(const wxString&) = default;
    wxString& operator=(wxString&&) = default;
    wxString& operator=(const char* s) { m_utf8 = s ? s : ""; return *this; }
    wxString& operator=(const wchar_t* s) { m_utf8 = wx_ios_detail::wide_to_utf8(s); return *this; }

    // wxWidgets 3.0 on Unix returns a UTF-8 char* from c_str().
    const char* c_str() const { return m_utf8.c_str(); }
    const char* data() const { return m_utf8.data(); }
    // wxWidgets 3.0 Unix c_str() is UTF-8 char*, but PCSX2 headers also rely
    // on implicit conversion to const wxChar* in a few places (e.g. TraceLog.h).
    operator const wxChar*() const { return wc_str(); }
    const wxChar* wc_str() const
    {
        m_wideCache = wx_ios_detail::utf8_to_wide(m_utf8.c_str());
        return m_wideCache.c_str();
    }
    const wxChar* wx_str() const { return wc_str(); }
    const std::string& ToStdString() const { return m_utf8; }
    const char* To8BitData() const { return m_utf8.c_str(); }
    wxCharBuffer mb_str() const { return ToUTF8(); }
    wxCharBuffer mbc_str() const { return ToUTF8(); }

    wxCharBuffer ToUTF8() const { return wxCharBuffer(m_utf8); }
    wxCharBuffer ToAscii() const { return wxCharBuffer(m_utf8); }
    wxWCharBuffer ToWideBuffer() const { return wxWCharBuffer(wx_ios_detail::utf8_to_wide(m_utf8.c_str())); }
    wxString FromUTF8() const { return *this; }

    size_t Len() const { return m_utf8.size(); }
    size_t Length() const { return m_utf8.size(); }
    size_t size() const { return m_utf8.size(); }
    bool IsEmpty() const { return m_utf8.empty(); }
    bool empty() const { return m_utf8.empty(); }
    void Empty() { m_utf8.clear(); }
    void Clear() { m_utf8.clear(); }
    void clear() { m_utf8.clear(); }
    void reserve(size_t n) { m_utf8.reserve(n); }
    void push_back(char c) { m_utf8.push_back(c); }
    const char* utf8_str() const { return m_utf8.c_str(); }
    wxString AfterFirst(char c) const { auto p=m_utf8.find(c); return p==std::string::npos?wxString():wxString(m_utf8.substr(p+1)); }
    wxString AfterLast(char c) const { auto p=m_utf8.rfind(c); return p==std::string::npos?wxString():wxString(m_utf8.substr(p+1)); }
    wxString BeforeFirst(char c) const { auto p=m_utf8.find(c); return p==std::string::npos?*this:wxString(m_utf8.substr(0,p)); }
    wxString BeforeLast(char c) const { auto p=m_utf8.rfind(c); return p==std::string::npos?*this:wxString(m_utf8.substr(0,p)); }
    bool Matches(const wxString& pattern) const { return m_utf8 == pattern.m_utf8; }`n    bool Matches(const char* pattern) const { return pattern && m_utf8 == pattern; }
    // Some legacy code mistakenly calls wxString like a functor; provide tolerant overloads for syntax-check builds.
    wxString operator()(const wxString& a, const wxString& b = wxString(), const wxString& c = wxString(), const wxString& d = wxString()) const { (void)a;(void)b;(void)c;(void)d; return *this; }

    wxString Last() const { return m_utf8.empty()?wxString():wxString(m_utf8.substr(m_utf8.size()-1)); }
    wxString Left(size_t n) const { return wxString(m_utf8.substr(0, std::min(n, m_utf8.size()))); }
    wxString Mid(size_t pos, size_t count = npos) const { if(pos>=m_utf8.size()) return wxString(); return wxString(m_utf8.substr(pos, count)); }
    wxString After(char sep) const { return AfterFirst(sep); }
    bool Contains(const wxString& s) const { return m_utf8.find(s.m_utf8) != std::string::npos; }
    bool Contains(const char* s) const { return s && m_utf8.find(s) != std::string::npos; }
    bool StartsWith(const wxString& p) const { return m_utf8.rfind(p.m_utf8, 0) == 0; }
    bool StartsWith(const char* p) const { return p && m_utf8.rfind(p, 0) == 0; }
    bool EndsWith(const wxString& sfx) const { if(sfx.m_utf8.size()>m_utf8.size()) return false; return m_utf8.compare(m_utf8.size()-sfx.m_utf8.size(), sfx.m_utf8.size(), sfx.m_utf8) == 0; }
    bool EndsWith(const char* sfx) const { if(!sfx) return false; std::string s(sfx); if(s.size()>m_utf8.size()) return false; return m_utf8.compare(m_utf8.size()-s.size(), s.size(), s) == 0; }
    wxString& Replace(const wxString& from, const wxString& to, bool = true) {
        if(from.m_utf8.empty()) return *this;
        size_t pos=0; while((pos=m_utf8.find(from.m_utf8,pos))!=std::string::npos){ m_utf8.replace(pos,from.m_utf8.size(),to.m_utf8); pos += to.m_utf8.size(); } return *this;
    }
    size_t find(const wxString& s, size_t pos = 0) const { return m_utf8.find(s.m_utf8, pos); }
    size_t find(const char* s, size_t pos = 0) const { return s ? m_utf8.find(s, pos) : std::string::npos; }
    size_t rfind(const wxString& s, size_t pos = std::string::npos) const { return m_utf8.rfind(s.m_utf8, pos); }
    size_t find_first_of(const wxString& s, size_t pos = 0) const { return m_utf8.find_first_of(s.m_utf8, pos); }
    wxString& Append(const wxString& s){ m_utf8 += s.m_utf8; return *this; }
    wxString& Append(const char* s){ if(s) m_utf8 += s; return *this; }
    wxString& Append(char c){ m_utf8 += c; return *this; }
    wxString& operator+=(const wxString& s){ m_utf8 += s.m_utf8; return *this; }
    wxString& operator+=(const char* s){ if(s) m_utf8 += s; return *this; }
    wxString& operator+=(char c){ m_utf8 += c; return *this; }
    wxString& operator+=(wchar_t c){ wchar_t tmp[2]={c,0}; m_utf8 += wx_ios_detail::wide_to_utf8(tmp); return *this; }
    bool IsOk() const { return true; }
    bool IsDir() const { return false; }
    int Cmp(const wxString& o) const { return m_utf8.compare(o.m_utf8); }
    int CmpNoCase(const wxString& o) const { return Lower().Cmp(o.Lower()); }
    int CompareTo(const wxString& o, bool caseSensitive = true) const { return caseSensitive ? Cmp(o) : CmpNoCase(o); }
    bool IsSameAs(const wxString& o, bool caseSensitive = true) const { return CompareTo(o, caseSensitive)==0; }
    bool ToLong(long* v, int base = 10) const { if(!v) return false; char* e=nullptr; errno=0; long r=strtol(m_utf8.c_str(), &e, base); if(e==m_utf8.c_str()||*e) return false; *v=r; return true; }
    bool ToULong(unsigned long* v, int base = 10) const { if(!v) return false; char* e=nullptr; errno=0; unsigned long r=strtoul(m_utf8.c_str(), &e, base); if(e==m_utf8.c_str()||*e) return false; *v=r; return true; }
    bool ToLongLong(long long* v, int base = 10) const { if(!v) return false; char* e=nullptr; errno=0; long long r=strtoll(m_utf8.c_str(), &e, base); if(e==m_utf8.c_str()||*e) return false; *v=r; return true; }
    bool ToULongLong(unsigned long long* v, int base = 10) const { if(!v) return false; char* e=nullptr; errno=0; unsigned long long r=strtoull(m_utf8.c_str(), &e, base); if(e==m_utf8.c_str()||*e) return false; *v=r; return true; }
    bool ToInt(int* v, int base = 10) const { long t; if(!ToLong(&t,base)) return false; if(v) *v=(int)t; return true; }
    long ToLongDef(long def, int base = 10) const { long v; return ToLong(&v,base)?v:def; }
    wxString substr(size_t pos, size_t n = std::string::npos) const { return wxString(m_utf8.substr(pos,n)); }`n    wxString Substr(size_t from, size_t to) const { if(to==std::string::npos||to>m_utf8.size()) to=m_utf8.size(); if(from>to) from=to; return wxString(m_utf8.substr(from,to-from)); }
    size_t length() const { return m_utf8.size(); }
    std::string::const_iterator begin() const { return m_utf8.begin(); }
    std::string::const_iterator end() const { return m_utf8.end(); }
    std::string::iterator begin() { return m_utf8.begin(); }
    std::string::iterator end() { return m_utf8.end(); }

    char GetChar(size_t n) const { return n < m_utf8.size() ? m_utf8[n] : '\0'; }
    char operator[](size_t n) const { return GetChar(n); }

    wxString& MakeUpper()
    {
        std::transform(m_utf8.begin(), m_utf8.end(), m_utf8.begin(),
                       [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
        return *this;
    }
    wxString& MakeLower()
    {
        std::transform(m_utf8.begin(), m_utf8.end(), m_utf8.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return *this;
    }
    wxString UpperCase() const { return wxString(*this).MakeUpper(); }
    wxString LowerCase() const { return wxString(*this).MakeLower(); }
    wxString Upper() const { return UpperCase(); }
    wxString Lower() const { return LowerCase(); }

    wxString& Trim(bool bFromRight = true)
    {
        if (bFromRight) {
            while (!m_utf8.empty() && std::isspace(static_cast<unsigned char>(m_utf8.back())))
                m_utf8.pop_back();
        } else {
            size_t p = 0;
            while (p < m_utf8.size() && std::isspace(static_cast<unsigned char>(m_utf8[p])))
                ++p;
            m_utf8.erase(0, p);
        }
        return *this;
    }
    wxString& TrimLeft() { return Trim(false); }
    wxString& TrimRight() { return Trim(true); }
    wxString& Strip(wxChar ch = ' ') { return Trim().Trim(false); }

    int Find(const wxString& sub, size_t start = 0) const
    {
        size_t p = m_utf8.find(sub.m_utf8, start);
        return p == std::string::npos ? wxNOT_FOUND : static_cast<int>(p);
    }
    int Find(char ch, size_t start = 0) const
    {
        size_t p = m_utf8.find(ch, start);
        return p == std::string::npos ? wxNOT_FOUND : static_cast<int>(p);
    }
    int Find(wchar_t ch, size_t start = 0) const
    {
        return Find(wxString(ch), start);
    }
    size_t find(const wxString& sub, size_t start = 0) const { return m_utf8.find(sub.m_utf8, start); }
    int rfind(const wxString& sub) const
    {
        size_t p = m_utf8.rfind(sub.m_utf8);
        return p == std::string::npos ? wxNOT_FOUND : static_cast<int>(p);
    }
    size_t find_first_of(const wxString& chars, size_t pos = 0) const
    {
        return m_utf8.find_first_of(chars.m_utf8, pos);
    }
    size_t find_last_of(const wxString& chars, size_t pos = std::string::npos) const
    {
        return m_utf8.find_last_of(chars.m_utf8, pos);
    }

    bool StartsWith(const wxString& prefix, wxString* rest = nullptr) const
    {
        if (m_utf8.size() < prefix.m_utf8.size() ||
            m_utf8.compare(0, prefix.m_utf8.size(), prefix.m_utf8) != 0)
            return false;
        if (rest)
            *rest = wxString(m_utf8.substr(prefix.m_utf8.size()));
        return true;
    }
    bool EndsWith(const wxString& suffix, wxString* rest = nullptr) const
    {
        if (m_utf8.size() < suffix.m_utf8.size() ||
            m_utf8.compare(m_utf8.size() - suffix.m_utf8.size(), suffix.m_utf8.size(), suffix.m_utf8) != 0)
            return false;
        if (rest)
            *rest = wxString(m_utf8.substr(0, m_utf8.size() - suffix.m_utf8.size()));
        return true;
    }
    bool Contains(const wxString& sub) const { return Find(sub) != wxNOT_FOUND; }

    wxString Left(size_t n) const { return wxString(m_utf8.substr(0, n)); }
    wxString Right(size_t n) const
    {
        return wxString(n >= m_utf8.size() ? m_utf8 : m_utf8.substr(m_utf8.size() - n));
    }
    wxString Mid(size_t start, size_t count = npos) const
    {
        if (start >= m_utf8.size())
            return wxString();
        return wxString(m_utf8.substr(start, count));
    }
    wxString SubString(size_t from, size_t to) const
    {
        if (from > to || from >= m_utf8.size())
            return wxString();
        return wxString(m_utf8.substr(from, to - from + 1));
    }
    wxString BeforeFirst(char ch) const
    {
        size_t p = m_utf8.find(ch);
        return p == std::string::npos ? *this : Left(p);
    }
    wxString AfterFirst(char ch) const
    {
        size_t p = m_utf8.find(ch);
        return p == std::string::npos ? wxString() : Mid(p + 1);
    }
    wxString BeforeLast(char ch) const
    {
        size_t p = m_utf8.rfind(ch);
        return p == std::string::npos ? *this : Left(p);
    }
    wxString AfterLast(char ch) const
    {
        size_t p = m_utf8.rfind(ch);
        return p == std::string::npos ? *this : Mid(p + 1);
    }

    size_t Replace(const wxString& oldstr, const wxString& newstr, bool bReplaceAll = true)
    {
        if (oldstr.m_utf8.empty())
            return 0;
        size_t count = 0;
        size_t pos = 0;
        while ((pos = m_utf8.find(oldstr.m_utf8, pos)) != std::string::npos) {
            m_utf8.replace(pos, oldstr.m_utf8.size(), newstr.m_utf8);
            pos += newstr.m_utf8.size();
            ++count;
            if (!bReplaceAll)
                break;
        }
        return count;
    }

    bool ToLong(long* val, int base = 10) const
    {
        if (!val || m_utf8.empty())
            return false;
        char* end = nullptr;
        long v = std::strtol(m_utf8.c_str(), &end, base);
        if (!end || *end != '\0')
            return false;
        *val = v;
        return true;
    }
    bool ToCLong(long* val, int base = 10) const { return ToLong(val, base); }
    bool ToULong(unsigned long* val, int base = 10) const
    {
        if (!val || m_utf8.empty())
            return false;
        char* end = nullptr;
        unsigned long v = std::strtoul(m_utf8.c_str(), &end, base);
        if (!end || *end != '\0')
            return false;
        *val = v;
        return true;
    }
    bool ToInt(int* val, int base = 10) const
    {
        long v = 0;
        if (!ToLong(&v, base))
            return false;
        *val = static_cast<int>(v);
        return true;
    }
    bool ToUInt(unsigned int* val, int base = 10) const
    {
        unsigned long v = 0;
        if (!ToULong(&v, base))
            return false;
        *val = static_cast<unsigned int>(v);
        return true;
    }
    bool ToDouble(double* val) const
    {
        if (!val || m_utf8.empty())
            return false;
        char* end = nullptr;
        double v = std::strtod(m_utf8.c_str(), &end);
        if (!end || *end != '\0')
            return false;
        *val = v;
        return true;
    }
    long ToLong(int base = 10) const { long v = 0; ToLong(&v, base); return v; }
    int ToInt(int base = 10) const { return static_cast<int>(ToLong(base)); }
    bool IsNumber() const
    {
        for (unsigned char c : m_utf8)
            if (!std::isdigit(c))
                return false;
        return !m_utf8.empty();
    }

    int CompareTo(const wxString& other, bool bCaseSensitive = true) const
    {
        return bCaseSensitive ? m_utf8.compare(other.m_utf8)
                              : LowerCase().m_utf8.compare(other.LowerCase().m_utf8);
    }
    bool IsSameAs(const wxString& other, bool bCaseSensitive = true) const
    {
        return CompareTo(other, bCaseSensitive) == 0;
    }
    int CmpNoCase(const wxString& other) const { return CompareTo(other, false); }

    static wxString fromUTF8(const char* s) { return wxString(s); }
    static wxString From8BitData(const char* s) { return wxString(s ? s : ""); }
    static wxString FromUTF8(const char* s) { return wxString(s); }
    static wxString FromUTF8(const char* s, size_t len) { return wxString(std::string(s?s:"", s?len:0)); }
    static wxString FromUTF8(const std::string& s) { return wxString(s); }
    static wxString FromAscii(const char* s) { return wxString(s ? s : ""); }

    static wxString Format(const wxChar* fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        wxString result;
        result.FormatV(fmt, args);
        va_end(args);
        return result;
    }
    static wxString Format(const char* fmt, ...) {
        va_list a; va_start(a, fmt);
        char buf[1024]; vsnprintf(buf, sizeof(buf), fmt, a); va_end(a);
        return wxString(buf);
    }
    static wxString FormatV(const wxChar* fmt, va_list args) { wxString r; r.FormatV(fmt,args); return r; }
    int Printf(const wxChar* fmt, ...) { va_list a; va_start(a,fmt); int r=FormatV(fmt,a); va_end(a); return r; }
    int Printf(const char* fmt, ...) { va_list a; va_start(a, fmt); char buf[1024]; vsnprintf(buf,sizeof(buf),fmt,a); va_end(a); m_utf8 = buf; return (int)m_utf8.size(); }
    static wxString Format(const char* fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        char buf[1024];
        int n = std::vsnprintf(buf, sizeof(buf), fmt, args);
        va_end(args);
        if (n >= 0 && static_cast<size_t>(n) < sizeof(buf))
            return wxString(buf);
        if (n > 0) {
            std::string dyn(static_cast<size_t>(n) + 1, '\0');
            va_start(args, fmt);
            std::vsnprintf(&dyn[0], dyn.size(), fmt, args);
            va_end(args);
            dyn.resize(static_cast<size_t>(n));
            return wxString(dyn);
        }
        return wxString();
    }
    bool FormatV(const wxChar* fmt, va_list args)
    {
        if (!fmt)
            return false;
        wxWCharBuffer buf = FormatVWide(fmt, args);
        m_utf8 = wx_ios_detail::wide_to_utf8(buf.data());
        return true;
    }
    bool Printf(const wxChar* fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        bool ok = FormatV(fmt, args);
        va_end(args);
        return ok;
    }

    void Append(const wxString& s) { m_utf8 += s.m_utf8; }
    wxString& operator+=(const wxString& s) { m_utf8 += s.m_utf8; return *this; }
    wxString& operator+=(const char* s) { m_utf8 += (s ? s : ""); return *this; }
    wxString& operator+=(const wchar_t* s) { m_utf8 += wx_ios_detail::wide_to_utf8(s); return *this; }
    wxString& operator+=(char c) { m_utf8 += c; return *this; }

    bool operator==(const wxString& o) const { return m_utf8 == o.m_utf8; }
    bool operator!=(const wxString& o) const { return m_utf8 != o.m_utf8; }
    bool operator<(const wxString& o) const { return m_utf8 < o.m_utf8; }
    bool operator==(const char* o) const { return m_utf8 == (o ? o : ""); }
    bool operator!=(const char* o) const { return m_utf8 != (o ? o : ""); }
    bool operator==(const wchar_t* o) const { return m_utf8 == wx_ios_detail::wide_to_utf8(o); }
    bool operator!=(const wchar_t* o) const { return m_utf8 != wx_ios_detail::wide_to_utf8(o); }

    template <typename T>
    typename std::enable_if<std::is_arithmetic<T>::value, wxString&>::type
    operator<<(T value)
    {
        m_utf8 += std::to_string(value);
        return *this;
    }
    wxString& operator<<(const wxString& s) { return *this += s; }
    wxString& operator<<(const char* s) { return *this += s; }
    wxString& operator<<(const wchar_t* s) { return *this += s; }
    wxString& operator<<(char c) { return *this += c; }

private:
    mutable std::wstring m_wideCache;

    static wxWCharBuffer FormatVWide(const wxChar* fmt, va_list args)
    {
        // vswprintf(nullptr, 0, ...) is not portable on Darwin; grow a real
        // buffer instead while leaving the caller's va_list untouched.
        std::wstring out(4096, L'\0');
        for (;;) {
            va_list copy;
            va_copy(copy, args);
            int n = std::vswprintf(&out[0], out.size(), fmt, copy);
            va_end(copy);
            if (n >= 0 && static_cast<size_t>(n) < out.size()) {
                out.resize(static_cast<size_t>(n));
                break;
            }
            if (out.size() >= 0x80000)
                break;
            out.resize(out.size() * 2);
        }
        return wxWCharBuffer(out);
    }
};

inline bool operator==(const char* a, const wxString& b) { return b == a; }
inline bool operator!=(const char* a, const wxString& b) { return b != a; }
inline bool operator==(const wchar_t* a, const wxString& b) { return b == a; }
inline bool operator!=(const wchar_t* a, const wxString& b) { return b != a; }

inline wxString operator+(const wxString& a, const wxString& b) { return wxString(a) += b; }
inline wxString operator+(const wxString& a, const char* b) { return wxString(a) += b; }
inline wxString operator+(const char* a, const wxString& b) { return wxString(a) += b; }
inline wxString operator+(const wxString& a, const wchar_t* b) { return wxString(a) += b; }
inline wxString operator+(const wchar_t* a, const wxString& b) { return wxString(a) += b; }
inline wxString operator+(const wxString& a, char b) { return wxString(a) += b; }

inline std::ostream& operator<<(std::ostream& os, const wxString& s)
{
    return os << s.ToStdString();
}

class wxArrayString : public std::vector<wxString>
{
public:
    void Add(const wxString& s, size_t copies = 1) { insert(end(), copies, s); }
    size_t GetCount() const { return size(); }
    const wxString& Item(size_t n) const { return at(n); }
    wxString& Item(size_t n) { return at(n); }
    int Index(const wxString& s, bool bCaseSensitive = true, bool bFromEnd = false) const
    {
        if (bFromEnd) {
            for (size_t i = size(); i-- > 0;) {
                if ((*this)[i].IsSameAs(s, bCaseSensitive))
                    return static_cast<int>(i);
            }
        } else {
            for (size_t i = 0; i < size(); ++i) {
                if ((*this)[i].IsSameAs(s, bCaseSensitive))
                    return static_cast<int>(i);
            }
        }
        return wxNOT_FOUND;
    }
    void Sort(bool bCaseSensitive = true)
    {
        std::sort(begin(), end(), [bCaseSensitive](const wxString& a, const wxString& b) {
            return a.CompareTo(b, bCaseSensitive) < 0;
        });
    }
};

inline int wxAtoi(const wxString& s){ return std::atoi(s.c_str()); }
inline long wxAtol(const wxString& s){ return std::atol(s.c_str()); }
inline bool wxIsdigit(int c){ return std::isdigit(c)!=0; }
inline bool wxIsspace(int c){ return std::isspace(c)!=0; }
inline bool wxIsalnum(int c){ return std::isalnum(c)!=0; }
