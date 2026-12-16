/*
 * C
 *
 * Copyright 2026 MicroEJ Corp. All rights reserved.
 * MicroEJ Corp. PROPRIETARY/CONFIDENTIAL. Use is subject to license terms.
 *
 * Build: 7E4D1F7C
 */

/**
 * @file
 * @brief Log macros of the MicroVG Abstraction Layer.
 * @author MicroEJ Developer Team
 * @version 8.1.0
 */

#ifndef VG_LOG_H
#define VG_LOG_H

#include "vg_configuration.h"
#include "ui_log.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifdef VG_LOG_INFO_ENABLED
#error \
	"VG_LOG_INFO_ENABLED is removed: set VG_LOG_LEVEL to 3 (VEEPORT_LOGGER_LEVEL_INF) to compile the informative logs of MicroVG, and VG_VGLITE_LOG_LEVEL, VG_NEMA_LOG_LEVEL, VG_FREETYPE_LOG_LEVEL and VG_HARFBUZZ_LOG_LEVEL to 3 for the logs of each other component"
#endif

/**
 * @brief Name of the MicroVG log module: a C identifier, not a string.
 */
#ifndef VG_LOG_MODULE_NAME
#define VG_LOG_MODULE_NAME microvg
#endif

/**
 * @brief Defines the log module, once in the Abstraction Layer, in its main source file.
 */
#define VG_LOG_DEFINE_MODULE() UI_LOG_DEFINE(VG_LOG_MODULE_NAME, VG_LOG_LEVEL)

/**
 * @brief Declares the log module, once at the top of each other source file that logs.
 */
#define VG_LOG_DECLARE_MODULE() UI_LOG_DECLARE(VG_LOG_MODULE_NAME, VG_LOG_LEVEL)

/**
 * @brief Logs an error. The format has no trailing newline.
 */
#if VG_LOG_LEVEL >= 1U
#define VG_LOG_ERROR(...) UI_LOG_ERROR_PRINT(VG_LOG_MODULE_NAME, __VA_ARGS__)
#else
#define VG_LOG_ERROR(...)
#endif

/**
 * @brief Logs a warning. The format has no trailing newline.
 */
#if VG_LOG_LEVEL >= 2U
#define VG_LOG_WARNING(...) UI_LOG_WARNING_PRINT(VG_LOG_MODULE_NAME, __VA_ARGS__)
#else
#define VG_LOG_WARNING(...)
#endif

/**
 * @brief Logs an informative message. The format has no trailing newline.
 */
#if VG_LOG_LEVEL >= 3U
#define VG_LOG_INFO(...) UI_LOG_INFO_PRINT(VG_LOG_MODULE_NAME, __VA_ARGS__)
#else
#define VG_LOG_INFO(...)
#endif

/**
 * @brief Logs a debug message. The format has no trailing newline.
 */
#if VG_LOG_LEVEL >= 4U
#define VG_LOG_DEBUG(...) UI_LOG_DEBUG_PRINT(VG_LOG_MODULE_NAME, __VA_ARGS__)
#else
#define VG_LOG_DEBUG(...)
#endif

#ifdef __cplusplus
}
#endif

#endif // VG_LOG_H
