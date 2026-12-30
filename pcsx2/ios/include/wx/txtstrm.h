#pragma once
#include <wx/string.h>
#include <wx/stream.h>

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
    void Write32(wxUint32) {}
};
