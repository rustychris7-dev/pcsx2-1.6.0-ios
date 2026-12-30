/*  PCSX2 iOS headless shim: wx/defs.h */

#pragma once

#include <cstdint>
#include <cstdio>
#include <cstddef>

#ifndef wxT
#define wxT(x) L##x
#endif
#ifndef _T
#define _T(x) L##x
#endif
#ifndef wxT_2
#define wxT_2(x) L##x
#endif

#ifndef wxEXPLICIT
#define wxEXPLICIT explicit
#endif

#ifndef wxTRANSLATE
#define wxTRANSLATE(str) str
#endif
#ifndef wxTRANSLATE_IN_CONTEXT
#define wxTRANSLATE_IN_CONTEXT(ctx, str) str
#endif

#ifndef _TFILE_
#define _TFILE_ __FILE__
#endif
#ifndef __TFILE__
#define __TFILE__ __FILE__
#endif

enum { wxDefaultCoord = -1 };

typedef std::int64_t wxFileOffset;
typedef std::int64_t wxLongLong_t;

typedef unsigned long long wxULongLong_t;
class wxULongLong
{
    std::uint64_t m_value;
public:
    wxULongLong() : m_value(0) {}
    wxULongLong(unsigned long long value) : m_value(static_cast<std::uint64_t>(value)) {}
    wxULongLong(long long value) : m_value(static_cast<std::uint64_t>(value)) {}
    wxULongLong(unsigned long value) : m_value(static_cast<std::uint64_t>(value)) {}
    wxULongLong(long value) : m_value(static_cast<std::uint64_t>(static_cast<long long>(value))) {}
    wxULongLong(unsigned int value) : m_value(static_cast<std::uint64_t>(value)) {}
    wxULongLong(int value) : m_value(static_cast<std::uint64_t>(static_cast<long long>(value))) {}
    std::uint64_t GetValue() const { return m_value; }
    unsigned long GetLo() const { return static_cast<unsigned long>(m_value & 0xffffffffu); }
    unsigned long GetHi() const { return static_cast<unsigned long>((m_value >> 32) & 0xffffffffu); }
    operator std::uint64_t() const { return m_value; }
};

typedef unsigned long wxUIntPtr;
typedef long wxIntPtr;

#define wxICON_EXCLAMATION 0x00000100
#define wxICON_QUESTION    0x00000200
#define wxICON_WARNING     wxICON_EXCLAMATION
#define wxICON_ERROR       0x00000400
#define wxICON_INFORMATION 0x00000800
#define wxICON_MASK        (wxICON_EXCLAMATION | wxICON_QUESTION | wxICON_WARNING | wxICON_ERROR | wxICON_INFORMATION)

#define wxYES    0x00000002
#define wxNO     0x00000008
#define wxCANCEL 0x00000010
#define wxOK     0x00000004
#define wxID_ANY (-1)
#define wxID_OK   5100
#define wxID_CANCEL 5101

#define wxYES_NO (wxYES | wxNO)

#define wxNO_BORDER 0

#ifndef wxFromStart
#define wxFromStart 0
#endif
#ifndef wxFromCurrent
#define wxFromCurrent 1
#endif
#ifndef wxFromEnd
#define wxFromEnd 2
#endif
typedef int wxSeekMode;

#ifndef wxFILE_SEP_PATH
#define wxFILE_SEP_PATH '/'
#endif

#define wxPATH_DOS 0x0001
#define wxPATH_UNIX 0x0002
#define wxPATH_NATIVE wxPATH_UNIX

class wxString;
inline FILE* wxFopen(const char* filename, const char* mode)
{
    return std::fopen(filename, mode);
}

#include <wx/gui_stubs.h>
