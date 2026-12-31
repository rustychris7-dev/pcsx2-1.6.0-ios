#pragma once
#include <atomic>
#include <string>
#include <vector>
#include <memory>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>
#include "Pcsx2Types.h"
#include "Utilities/Dependencies.h"
#include "Utilities/General.h"
#include "Utilities/Path.h"
#include "Utilities/FixedPointTypes.h"
#include "Utilities/MemcpyFast.h"
#include <wx/string.h>
#include <wx/filename.h>

inline int wxOpen(const char* path, int flags, int mode = 0666) { return open(path, flags, mode); }
inline int wxOpen(const wxString& path, int flags, int mode = 0666) { return open(path.c_str(), flags, mode); }
