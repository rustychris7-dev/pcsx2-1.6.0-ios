/*  PCSX2 iOS headless shim: wx/utils.h
 *  Headless no-op / POSIX-backed utility helpers.
 */

#pragma once

#include <wx/string.h>

#include <climits>
#include <cstdlib>
#include <unistd.h>

inline bool wxLaunchDefaultBrowser(const wxString&, int = 0)
{
    // No browser / UI services in the headless iOS core.
    return false;
}

inline wxString wxGetCwd()
{
    char buf[PATH_MAX];
    return ::getcwd(buf, sizeof(buf)) ? wxString(buf) : wxString();
}

inline bool wxSetWorkingDirectory(const wxString& dir)
{
    return ::chdir(dir.c_str()) == 0;
}

inline wxString wxGetHomeDir()
{
    const char* home = std::getenv("HOME");
    return home ? wxString(home) : wxString();
}

inline bool wxGetEnv(const wxString& name, wxString* value)
{
    const char* v = std::getenv(name.c_str());
    if (!v)
        return false;
    if (value)
        *value = wxString(v);
    return true;
}

inline bool wxSetEnv(const wxString& name, const wxString& value)
{
    return ::setenv(name.c_str(), value.c_str(), 1) == 0;
}

inline bool wxUnsetEnv(const wxString& name)
{
    return ::unsetenv(name.c_str()) == 0;
}

inline void wxBell() {}

inline int wxMessageBox(const wxString&, const wxString& = wxEmptyString, int = 0, void* = nullptr)
{
    return 0;
}

