/*  PCSX2 iOS headless shim definitions
 *  Provides the small set of globals declared by the wx/x86 replacement headers.
 */

#include "wx/gdicmn.h"
#include "x86emitter/tools.h"

// wxDefaultRect is defined by common/src/Utilities/IniInterface.cpp.
const wxPoint wxDefaultPosition(wxDefaultCoord, wxDefaultCoord);
const wxSize wxDefaultSize(wxDefaultCoord, wxDefaultCoord);

__aligned16 x86capabilities x86caps;
SSE_MXCSR MXCSR_Mask;

const wxChar* pxExpandMsg(const wxChar* englishContent) { return englishContent; }
const wxChar* pxGetTranslation(const wxChar* message) { return message; }
bool pxIsEnglish(int) { return true; }

wxString fromUTF8(const char* src) { return wxString(src); }
wxString fromAscii(const char* src) { return wxString(src); }

const wxChar* EnumToString(SSE_RoundMode id)
{
    switch (id) {
        case SSEround_Nearest: return L"Nearest";
        case SSEround_NegInf:  return L"Negative Infinity";
        case SSEround_PosInf:  return L"Positive Infinity";
        case SSEround_Chop:    return L"Chop";
        default:               return L"Unknown";
    }
}
