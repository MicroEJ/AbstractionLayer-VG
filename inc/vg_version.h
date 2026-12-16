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
 * @brief Version of the MicroVG Abstraction Layer, and versions of the VG Pack and of the UI Pack it
 * requires.
 * @author MicroEJ Developer Team
 * @version 8.1.0
 */

#ifndef VG_VERSION_H
#define VG_VERSION_H

#ifdef __cplusplus
extern "C" {
#endif

// -----------------------------------------------------------------------------
// Constants
// -----------------------------------------------------------------------------

/**
 * @brief Version of this MicroVG Abstraction Layer, as MAJOR * 10000 + MINOR * 100 + PATCH.
 */
#define MICROVG_ABSTRACTION_LAYER_VERSION 80100

/**
 * @brief Version of the VG Pack this MicroVG Abstraction Layer requires, as MAJOR * 10000 + MINOR * 100,
 * with a PATCH of 0.
 *
 * This MicroVG Abstraction Layer accepts every patch of this VG Pack minor version.
 */
#define EXPECTED_VG_PACK_VERSION 10900

/**
 * @brief Minimum version of the UI Pack this MicroVG Abstraction Layer requires, as
 * MAJOR * 10000 + MINOR * 100 + PATCH.
 *
 * This MicroVG Abstraction Layer accepts a UI Pack from this version up to the next major version,
 * excluded.
 */
#define MINIMUM_UI_PACK_VERSION 140600

// -----------------------------------------------------------------------------
// EOF
// -----------------------------------------------------------------------------

#ifdef __cplusplus
}
#endif

#endif // VG_VERSION_H
