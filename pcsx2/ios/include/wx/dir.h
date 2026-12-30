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
    static bool Make(const wxString& path, int perm = 0777, int = 0) { if(Exists(path)) return true; return wxMkdir(path, perm); }
    bool GetFirst(wxString*, const wxString& = wxString(), int = 0) const { return false; }
    wxString GetName() const { return wxString(); }
    bool GetNext(wxString*) const { return false; }
    bool HasFiles(const wxString& = wxString()) const { return false; }
    bool HasSubDirs(const wxString& = wxString()) const { return false; }
};

#ifndef wxDIR_FILES
#define wxDIR_FILES 0x0001
#endif
#ifndef wxDIR_DIRS
#define wxDIR_DIRS  0x0002
#endif
#ifndef wxDIR_HIDDEN
#define wxDIR_HIDDEN 0x0004
#endif
#ifndef wxDIR_DEFAULT
#define wxDIR_DEFAULT (wxDIR_FILES|wxDIR_DIRS|wxDIR_HIDDEN)
#endif
