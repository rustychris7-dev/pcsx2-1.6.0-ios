#pragma once
#include <wx/string.h>
#include <wx/stream.h>
#include <cstdint>

class wxTextInputStream {
public:
    wxTextInputStream(wxInputStream&) {}
    wxString ReadLine() { return wxString(); }
    wxString ReadWord() { return wxString(); }
    wxString ReadAll() { return wxString(); }
};
class wxTextOutputStream {
public:
    wxTextOutputStream(wxOutputStream&) {}
    void WriteString(const wxString&) {}
    void Write32(uint32_t) {}
};
