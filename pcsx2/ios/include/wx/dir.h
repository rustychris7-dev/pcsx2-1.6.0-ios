/*  PCSX2 iOS headless shim: wx/dir.h */
#pragma once
#include <wx/string.h>
#include <wx/filename.h>
#include <dirent.h>
#include <sys/stat.h>

class wxDir {
public:
    wxDir() = default;
    explicit wxDir(const wxString&) {}
    bool Open(const wxString&) { return false; }
    bool IsOpened() const { return false; }
    static bool Exists(const wxString& path) { return wxDirExists(path); }
    static bool Make(const wxString& path, int perm = 0777, int = 0) { return wxMkdir(path, perm); }
    bool GetFirst(wxString*, const wxString& = wxString(), int = 0) const { return false; }
    bool GetNext(wxString*) const { return false; }
};
