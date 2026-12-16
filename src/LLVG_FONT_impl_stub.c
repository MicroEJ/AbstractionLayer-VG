/*
 * C
 *
 * Copyright 2020-2026 MicroEJ Corp. All rights reserved.
 * MicroEJ Corp. PROPRIETARY/CONFIDENTIAL. Use is subject to license terms.
 *
 * Build: 7E4D1F7C
 */

/**
 * @file
 * @brief MicroEJ MicroVG library low level API: stub implementation of LLVG_FONT_IMPL_xxx().
 * @author MicroEJ Developer Team
 * @version 8.1.0
 */

// MISRA C:2012 rule 8.6 false positive: each LLVG_FONT_impl_*.c file implements the same functions under exclusive
// conditions on VG_FEATURE_FONT, so a build compiles only one of them.
// cppcheck-suppress-file [misra-c2012-8.6] exclusive implementations

#include "vg_configuration.h"

#if defined VG_FEATURE_FONT && defined VG_FEATURE_FONT_NONE && (VG_FEATURE_FONT == VG_FEATURE_FONT_NONE)

// -----------------------------------------------------------------------------
// Includes
// -----------------------------------------------------------------------------

#include <LLVG_FONT_impl.h>
#include <LLVG_PAINTER_impl.h>

// -----------------------------------------------------------------------------
// LLVG_FONT_impl.h functions
// -----------------------------------------------------------------------------

// See the header file for the function documentation
jint LLVG_FONT_IMPL_load_font(jchar *font_name, jboolean complex_layout) {
	(void)font_name;
	(void)complex_layout;
	return 0;
}

// See the header file for the function documentation
jfloat LLVG_FONT_IMPL_string_width(jchar *text, jint offset, jint length, jint faceHandle, jfloat size,
                                   jfloat letterSpacing) {
	(void)text;
	(void)offset;
	(void)length;
	(void)faceHandle;
	(void)size;
	(void)letterSpacing;
	return 0;
}

// See the header file for the function documentation
jfloat LLVG_FONT_IMPL_string_height(jchar *text, jint offset, jint length, jint faceHandle, jfloat size) {
	(void)text;
	(void)offset;
	(void)length;
	(void)faceHandle;
	(void)size;
	return 0;
}

// See the header file for the function documentation
jfloat LLVG_FONT_IMPL_get_baseline_position(jint faceHandle, jfloat size) {
	(void)faceHandle;
	(void)size;
	return 0;
}

// See the header file for the function documentation
jfloat LLVG_FONT_IMPL_get_height(jint faceHandle, jfloat size) {
	(void)faceHandle;
	(void)size;
	return 0;
}

// See the header file for the function documentation
void LLVG_FONT_IMPL_dispose(jint faceHandle) {
	(void)faceHandle;
}

// See the header file for the function documentation
bool LLVG_FONT_IMPL_has_complex_layouter(void) {
	return false;
}

// -----------------------------------------------------------------------------
// EOF
// -----------------------------------------------------------------------------

#endif // VG_FEATURE_FONT
