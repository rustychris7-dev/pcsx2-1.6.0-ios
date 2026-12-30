/*  PCSX2 iOS headless shim: wx/fileconf.h */
#pragma once
#include <wx/config.h>

#ifndef wxFileConfig
using wxFileConfig = wxConfigBase;
#endif