/*  PCSX2 iOS headless shim: wx/wfstream.h */
#pragma once
#include <wx/stream.h>
#include <wx/file.h>
#include <wx/string.h>

class wxFileOutputStream : public wxOutputStream {
public:
    wxFileOutputStream(const wxString& = wxString()) {}
};
class wxFileInputStream : public wxInputStream {
public:
    wxFileInputStream(const wxString& = wxString()) {}
};
class wxFFileOutputStream : public wxOutputStream {
public:
    wxFFileOutputStream(const wxString& = wxString()) {}
};
class wxFFileInputStream : public wxInputStream {
public:
    wxFFileInputStream(const wxString& = wxString()) {}
};
