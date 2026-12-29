/*  PCSX2 iOS headless shim: wx/crt.h */

#pragma once

#include <wx/string.h>
#include <wx/wxcrt.h>

#ifndef wxT
#define wxT(x) L##x
#endif
#ifndef _T
#define _T(x) L##x
#endif
#ifndef wxS
#define wxS(x) L##x
#endif
#ifndef wxSSLIC
#define wxSSLIC(x) wxT(x)
#endif

#define wxTRANSLATE(str) str
#define wxTRANSLATE_IN_CONTEXT(ctx, str) str
