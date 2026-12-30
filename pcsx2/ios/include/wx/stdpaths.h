/*  PCSX2 iOS headless shim: wx/stdpaths.h */
#pragma once
#include <wx/string.h>
#include <wx/filename.h>

class wxStandardPaths {
public:
    static wxStandardPaths& Get() { static wxStandardPaths s; return s; }
    wxString GetExecutablePath() const { return wxString(); }
    wxString GetUserConfigDir() const { return wxString("."); }
    wxString GetTempDir() const { return wxString("/tmp"); }
    wxString GetDocumentsDir() const { return wxString("."); }
    wxString GetDataDir() const { return wxString("."); }
};
