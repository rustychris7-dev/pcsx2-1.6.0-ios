/*  PCSX2 iOS headless shim: wx/intl.h
 *  Translation is a no-op on headless iOS; pxGetTranslation is defined inline.
 */

#pragma once

#include <wx/string.h>
#include <wx/crt.h>

enum wxLanguage
{
    wxLANGUAGE_DEFAULT = 0,
    wxLANGUAGE_ENGLISH = 1,
    wxLANGUAGE_ENGLISH_US = 2,
    wxLANGUAGE_JAPANESE = 3,
    wxLANGUAGE_FRENCH = 4,
    wxLANGUAGE_GERMAN = 5,
    wxLANGUAGE_SPANISH = 6,
    wxLANGUAGE_ITALIAN = 7,
    wxLANGUAGE_CHINESE_SIMPLIFIED = 8,
    wxLANGUAGE_CHINESE_TRADITIONAL = 9,
    wxLANGUAGE_KOREAN = 10,
    wxLANGUAGE_UNKNOWN = 100
};

inline wxString pxGetTranslation(const wxString& s) { return s; }

#define wxGETTEXT_INTL

inline const wxChar* wxGetTranslation_inline(const wxChar* s){ return s; }
#ifndef wxGetTranslation
#define wxGetTranslation(s) (s)
#endif
#ifndef _
#define _(s) wxGetTranslation(s)
#endif
