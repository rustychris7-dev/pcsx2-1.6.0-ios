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

#ifndef wxOpen
#define wxOpen(path, flags, mode) open((path), (flags), (mode))
#endif
