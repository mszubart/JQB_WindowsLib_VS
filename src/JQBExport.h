// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 JAQUBA (https://github.com/JAQUBA)
// Part of JQB_WindowsLib — https://github.com/JAQUBA/JQB_WindowsLib

#ifndef __JQB_EXPORT_H__
#define __JQB_EXPORT_H__

#ifdef JQB_WINDOWSLIB_SHARED
    #ifdef JQB_WINDOWSLIB_EXPORTS
        #define JQB_API __declspec(dllexport)
    #else
        #define JQB_API __declspec(dllimport)
    #endif
#else
    #define JQB_API
#endif

#endif // __JQB_EXPORT_H__
