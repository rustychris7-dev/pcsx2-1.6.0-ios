/*  PCSX2 iOS headless shim: wx/wxcrt.h
 *  Wide-character (wchar_t) CRT wrappers matching the wx*CRT API used by
 *  PCSX2 1.6.0 core utilities. Implemented with the standard wchar_t/wcwidth
 *  library (vswprintf, towupper, towlower, wcslen, isw*, etc.) so no wxWidgets
 *  or platform CRT dependency is required on arm64 iOS.
 */

#pragma once

#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <cwctype>

#ifndef wxChar
typedef wchar_t wxChar;
#endif

#ifndef wxT
#define wxT(x) L##x
#endif
#ifndef _T
#define _T(x) L##x
#endif
#ifndef wxS
#define wxS(x) L##x
#endif
#ifndef wxSSLIC
#define wxSSLIC(x) wxT(x)
#endif

// -----------------------------------------------------------------------------
// Formatted output (wide)
// -----------------------------------------------------------------------------

inline int wxVsnprintf(wxChar* str, size_t size, const wxChar* fmt, va_list argptr)
{
    if (!str || size == 0)
        return 0;
    return std::vswprintf(str, size, fmt, argptr);
}

inline int wxSnprintf(wxChar* str, size_t size, const wxChar* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int result = wxVsnprintf(str, size, fmt, args);
    va_end(args);
    return result;
}

inline int wxSprintf(wxChar* str, const wxChar* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    // Callers provide a buffer large enough for the formatted result; the
    // bound prevents unbounded writes if a format string is malformed.
    int result = std::vswprintf(str, 4096, fmt, args);
    va_end(args);
    return result;
}

inline int wxVsprintf(wxChar* str, const wxChar* fmt, va_list argptr)
{
    return std::vswprintf(str, 4096, fmt, argptr);
}

inline int wxVprintf(const wxChar* fmt, va_list argptr)
{
    wxChar buf[4096];
    int n = std::vswprintf(buf, sizeof(buf) / sizeof(buf[0]), fmt, argptr);
    if (n >= 0)
        std::fputws(buf, stdout);
    return n;
}

inline int wxPrintf(const wxChar* fmt, ...)
{
    va_list args;
    va_start(args, fmt);
    int n = wxVprintf(fmt, args);
    va_end(args);
    return n;
}

// -----------------------------------------------------------------------------
// Character classification and case conversion (wide)
// -----------------------------------------------------------------------------

inline wint_t wxToupper(wint_t ch) { return std::towupper(ch); }
inline wint_t wxTolower(wint_t ch) { return std::towlower(ch); }
inline wint_t wxTofold(wint_t ch) { return std::towlower(ch); }

inline bool wxIsspace(wint_t ch) { return std::iswspace(ch) != 0; }
inline bool wxIsdigit(wint_t ch) { return std::iswdigit(ch) != 0; }
inline bool wxIsxdigit(wint_t ch) { return std::iswxdigit(ch) != 0; }
inline bool wxIsalpha(wint_t ch) { return std::iswalpha(ch) != 0; }
inline bool wxIsalnum(wint_t ch) { return std::iswalnum(ch) != 0; }
inline bool wxIsupper(wint_t ch) { return std::iswupper(ch) != 0; }
inline bool wxIslower(wint_t ch) { return std::iswlower(ch) != 0; }
inline bool wxIsprint(wint_t ch) { return std::iswprint(ch) != 0; }
inline bool wxIscntrl(wint_t ch) { return std::iswcntrl(ch) != 0; }
inline bool wxIsgraph(wint_t ch) { return std::iswgraph(ch) != 0; }
inline bool wxIspunct(wint_t ch) { return std::iswpunct(ch) != 0; }
inline bool wxIsblank(wint_t ch) { return (ch == L' ' || ch == L'\t'); }

// -----------------------------------------------------------------------------
// Wide string operations
// -----------------------------------------------------------------------------

inline size_t wxStrlen(const wxChar* s) { return s ? std::wcslen(s) : 0; }

inline size_t wxStrnlen(const wxChar* s, size_t maxlen)
{
    size_t n = 0;
    if (!s)
        return 0;
    while (n < maxlen && s[n] != L'\0')
        ++n;
    return n;
}

inline int wxStrcmp(const wxChar* s1, const wxChar* s2)
{
    return std::wcscmp(s1 ? s1 : L"", s2 ? s2 : L"");
}

inline int wxStrncmp(const wxChar* s1, const wxChar* s2, size_t n)
{
    return std::wcsncmp(s1 ? s1 : L"", s2 ? s2 : L"", n);
}

inline int wxStricmp(const wxChar* s1, const wxChar* s2)
{
    const wxChar* a = s1 ? s1 : L"";
    const wxChar* b = s2 ? s2 : L"";
    while (*a != L'\0' && *b != L'\0') {
        wint_t ca = std::towlower(static_cast<wint_t>(*a));
        wint_t cb = std::towlower(static_cast<wint_t>(*b));
        if (ca != cb)
            return static_cast<int>(ca - cb);
        ++a;
        ++b;
    }
    return static_cast<int>(std::towlower(static_cast<wint_t>(*a)) -
                            std::towlower(static_cast<wint_t>(*b)));
}

inline int wxStrnicmp(const wxChar* s1, const wxChar* s2, size_t n)
{
    const wxChar* a = s1 ? s1 : L"";
    const wxChar* b = s2 ? s2 : L"";
    for (size_t i = 0; i < n; ++i) {
        wint_t ca = std::towlower(static_cast<wint_t>(a[i]));
        wint_t cb = std::towlower(static_cast<wint_t>(b[i]));
        if (ca != cb || ca == 0)
            return static_cast<int>(ca - cb);
    }
    return 0;
}

inline wxChar* wxStrcpy(wxChar* dest, const wxChar* src)
{
    return std::wcscpy(dest, src ? src : L"");
}

inline wxChar* wxStrncpy(wxChar* dest, const wxChar* src, size_t n)
{
    return std::wcsncpy(dest, src ? src : L"", n);
}

inline wxChar* wxStrcat(wxChar* dest, const wxChar* src)
{
    return std::wcscat(dest, src ? src : L"");
}

inline wxChar* wxStrncat(wxChar* dest, const wxChar* src, size_t n)
{
    return std::wcsncat(dest, src ? src : L"", n);
}

inline wxChar* wxStrchr(const wxChar* s, wxChar c)
{
    return const_cast<wxChar*>(std::wcschr(s ? s : L"", c));
}

inline wxChar* wxStrrchr(const wxChar* s, wxChar c)
{
    return const_cast<wxChar*>(std::wcsrchr(s ? s : L"", c));
}

inline wxChar* wxStrstr(const wxChar* s, const wxChar* sub)
{
    return const_cast<wxChar*>(std::wcsstr(s ? s : L"", sub ? sub : L""));
}

inline size_t wxStrspn(const wxChar* s, const wxChar* accept)
{
    return std::wcsspn(s ? s : L"", accept ? accept : L"");
}

inline size_t wxStrcspn(const wxChar* s, const wxChar* reject)
{
    return std::wcscspn(s ? s : L"", reject ? reject : L"");
}

inline wxChar* wxStrtok(wxChar* s, const wxChar* delim)
{
    // Portable 2-argument wcstok (ISO C99 uses 3 arguments; Darwin uses 2).
    static thread_local wxChar* saveptr = nullptr;
    const wxChar* sep = delim ? delim : L"";
    wxChar* p = s ? s : saveptr;
    if (!p)
        return nullptr;
    while (*p != L'\0' && wxStrchr(sep, *p) != nullptr)
        ++p;
    if (*p == L'\0') {
        saveptr = nullptr;
        return nullptr;
    }
    wxChar* start = p;
    while (*p != L'\0' && wxStrchr(sep, *p) == nullptr)
        ++p;
    if (*p != L'\0') {
        *p++ = L'\0';
        saveptr = p;
    } else {
        saveptr = nullptr;
    }
    return start;
}

inline int wxStrcoll(const wxChar* s1, const wxChar* s2)
{
    return std::wcscoll(s1 ? s1 : L"", s2 ? s2 : L"");
}

inline size_t wxStrxfrm(wxChar* dest, const wxChar* src, size_t n)
{
    return std::wcsxfrm(dest, src ? src : L"", n);
}

inline wxChar* wxStrdup(const wxChar* s)
{
    const wxChar* src = s ? s : L"";
    size_t len = std::wcslen(src) + 1;
    wxChar* copy = static_cast<wxChar*>(std::malloc(len * sizeof(wxChar)));
    if (copy)
        std::memcpy(copy, src, len * sizeof(wxChar));
    return copy;
}
