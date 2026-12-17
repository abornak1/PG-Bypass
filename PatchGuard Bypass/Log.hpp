/*
 * @file Log.hpp
 * @brief Log functions
 */

#pragma once
#include "Include.hpp"

#if 1
 // If you want log spam, turn on this
 // #define VERBOSE_LOGGING

 // If you want pattern scanning detailed logs, turn on this
//#define PATTERN_LOGGING

#define LogDbgViewInfo(Format, ...) DbgPrintEx(0, 0, "[Abornak] INFO: " Format "\n", __VA_ARGS__)
#define LogDbgViewError(Format, ...) DbgPrintEx(0, 0, "[Abornak] ERROR: " Format "\n", __VA_ARGS__)
#define LogDbgViewPattern(Format, ...) DbgPrintEx(0, 0, "[Abornak] PATTERN: " Format "\n", __VA_ARGS__)

#define LogInfo(Format, ...) LogDbgViewInfo(Format, __VA_ARGS__)
#define LogError(Format, ...) LogDbgViewError(Format, __VA_ARGS__)

#ifdef VERBOSE_LOGGING
#define LogVerbose(Format, ...) LogInfo(Format, __VA_ARGS__)
#else
#define LogVerbose(Format, ...)
#endif

#ifdef PATTERN_LOGGING
#define LogPattern(Format, ...) LogDbgViewPattern(Format, __VA_ARGS__)
#else
#define LogPattern(Format, ...)
#endif

#else

#define LogDbgViewInfo(Format, ...)
#define LogDbgViewError(Format, ...)
#define LogDbgViewPattern(Format, ...)

#define LogInfo(Format, ...)
#define LogError(Format, ...)
#define LogVerbose(Format, ...)
#define LogPattern(Format, ...)

#endif