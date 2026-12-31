#pragma once
#include <atomic>
#include <string>
#include <vector>
#include <memory>
#include <cstring>
#include "Pcsx2Types.h"
#include "Utilities/Dependencies.h"
#include "Utilities/General.h"
#include "Utilities/Path.h"
#include <wx/string.h>
#include <wx/filename.h>

#ifndef PCSX2_IOS_FIXED100_DEFINED
#define PCSX2_IOS_FIXED100_DEFINED
struct Fixed100 {
s32 Raw;
Fixed100(s32 raw = 0) : Raw(raw) {}
double ToDouble() const { return Raw / 100.0; }
float ToFloat() const { return Raw / 100.0f; }
s32 GetRaw() const { return Raw; }
bool operator==(const Fixed100& o) const { return Raw == o.Raw; }
bool operator!=(const Fixed100& o) const { return Raw != o.Raw; }
};
#endif

#ifndef PCSX2_IOS_WXDIRNAME_DEFINED
#define PCSX2_IOS_WXDIRNAME_DEFINED
class wxDirName {
public:
wxString m_path;
wxDirName() {}
wxDirName(const wxString& path) : m_path(path) {}
wxDirName(const char* path) : m_path(path) {}
wxString ToString() const { return m_path; }
wxFileName Combine(const wxFileName& right) const { return right; }
wxDirName Combine(const wxDirName& right) const { return right; }
bool Exists() const { return true; }
bool Mkdir() const { return true; }
bool operator==(const wxDirName& o) const { return m_path == o.m_path; }
bool operator!=(const wxDirName& o) const { return m_path != o.m_path; }
};
#endif
