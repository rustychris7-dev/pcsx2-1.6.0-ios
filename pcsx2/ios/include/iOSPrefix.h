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
#include "Utilities/FixedPointTypes.h"
#include <wx/string.h>
#include <wx/filename.h>

#include <fcntl.h>
#include <unistd.h>

#ifndef memzero
#define memzero(dest, size) std::memset(&(dest), 0, (size))
#endif

#ifndef memzero_ptr
#define memzero_ptr(dest, size) std::memset((dest), 0, (size))
#endif

#ifndef wxOpen
#define wxOpen(path, flags, mode) open((path), (flags), (mode))
#endif
