/*  PCSX2 iOS headless shim: wx/filefn.h */

#pragma once

#include <sys/stat.h>
#include <unistd.h>
#include <cstdio>
#include <wx/defs.h>
#include <wx/string.h>

#define wxOK 0
#define wxFILE_EXISTS_NORMAL 0
#define wxFILE_EXISTS_DIR 1

inline bool wxFileExists(const wxString& path) { return access(path.c_str(), F_OK) == 0; }
inline bool wxDirExists(const wxString& path)
{
    struct stat st;
    return stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}
inline bool wxMkdir(const wxString& path, int mode = 0777) { return mkdir(path.c_str(), mode) == 0; }
inline bool wxRmdir(const wxString& path) { return rmdir(path.c_str()) == 0; }
inline bool wxRemoveFile(const wxString& path) { return unlink(path.c_str()) == 0; }

inline FILE* wxFopen(const wxString& filename, const char* mode)
{
    return std::fopen(filename.ToUTF8().data(), mode);
}
inline FILE* wxFopen(const wxString& filename, const wxString& mode)
{
    return std::fopen(filename.ToUTF8().data(), mode.ToUTF8().data());
}
