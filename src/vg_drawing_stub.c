/*
 * C
 *
 * Copyright 2023-2026 MicroEJ Corp. All rights reserved.
 * MicroEJ Corp. PROPRIETARY/CONFIDENTIAL. Use is subject to license terms.
 *
 * Build: 7E4D1F7C
 */

// cppcheck-suppress-file [constParameterPointer] vg_drawing.h fixes the signature of each function of this file

/*
 * @file
 * @brief
 * @brief Implementation of all drawing functions of vg_drawing_stub.h.
 * @author MicroEJ Developer Team
 * @version 8.1.0
 * @see vg_drawing_stub.h
 */

// --------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------

#include "vg_drawing_stub.h"

// --------------------------------------------------------------------------------
// Private functions
// --------------------------------------------------------------------------------

static inline DRAWING_Status vg_drawing_stub_not_implemented(MICROUI_GraphicsContext *gc) {
	LLUI_DISPLAY_reportError(gc, DRAWING_LOG_NOT_IMPLEMENTED);
	return DRAWING_DONE;
}

// --------------------------------------------------------------------------------
// vg_drawing_stub.h functions
// --------------------------------------------------------------------------------

// See the header file for the function documentation
DRAWING_Status VG_DRAWING_STUB_drawPath(MICROUI_GraphicsContext *gc, jbyte *path, jfloat *matrix, jint fillRule,
                                        jint blend, jint color) {
	(void)gc;
	(void)path;
	(void)matrix;
	(void)fillRule;
	(void)blend;
	(void)color;
	return vg_drawing_stub_not_implemented(gc);
}

DRAWING_Status VG_DRAWING_STUB_drawGradient(MICROUI_GraphicsContext *gc, jbyte *path, jfloat *matrix, jint fillRule,
                                            jint alpha, jint blend, jint *gradient, jfloat *gradientMatrix) {
	(void)gc;
	(void)path;
	(void)matrix;
	(void)fillRule;
	(void)alpha;
	(void)blend;
	(void)gradient;
	(void)gradientMatrix;
	return vg_drawing_stub_not_implemented(gc);
}

DRAWING_Status VG_DRAWING_STUB_drawString(MICROUI_GraphicsContext *gc, jchar *text, jint length, jint faceHandle,
                                          jfloat size, jfloat *matrix, jint alpha, jint blend, jfloat letterSpacing) {
	(void)gc;
	(void)text;
	(void)length;
	(void)faceHandle;
	(void)size;
	(void)matrix;
	(void)alpha;
	(void)blend;
	(void)letterSpacing;
	return vg_drawing_stub_not_implemented(gc);
}

DRAWING_Status VG_DRAWING_STUB_drawStringGradient(MICROUI_GraphicsContext *gc, jchar *text, jint length,
                                                  jint faceHandle, jfloat size, jfloat *matrix, jint alpha, jint blend,
                                                  jfloat letterSpacing, jint *gradientData, jfloat *gradientMatrix) {
	(void)gc;
	(void)text;
	(void)length;
	(void)faceHandle;
	(void)size;
	(void)matrix;
	(void)alpha;
	(void)blend;
	(void)letterSpacing;
	(void)*gradientData;
	(void)*gradientMatrix;
	return vg_drawing_stub_not_implemented(gc);
}

DRAWING_Status VG_DRAWING_STUB_drawStringOnCircle(MICROUI_GraphicsContext *gc, jchar *text, jint length,
                                                  jint faceHandle, jfloat size, jfloat *matrix, jint alpha, jint blend,
                                                  jfloat letterSpacing, jfloat radius, jint direction) {
	(void)gc;
	(void)text;
	(void)length;
	(void)faceHandle;
	(void)size;
	(void)matrix;
	(void)alpha;
	(void)blend;
	(void)letterSpacing;
	(void)radius;
	(void)direction;
	return vg_drawing_stub_not_implemented(gc);
}

DRAWING_Status VG_DRAWING_STUB_drawStringOnCircleGradient(MICROUI_GraphicsContext *gc, jchar *text, jint length,
                                                          jint faceHandle, jfloat size, float *matrix, jint alpha,
                                                          jint blend, jfloat letterSpacing, jfloat radius,
                                                          jint direction, jint *gradientData, jfloat *gradientMatrix) {
	(void)gc;
	(void)text;
	(void)length;
	(void)faceHandle;
	(void)size;
	(void)matrix;
	(void)alpha;
	(void)blend;
	(void)letterSpacing;
	(void)radius;
	(void)direction;
	(void)*gradientData;
	(void)*gradientMatrix;
	return vg_drawing_stub_not_implemented(gc);
}

DRAWING_Status VG_DRAWING_STUB_drawImage(MICROUI_GraphicsContext *gc, void *image, jfloat *matrix, jint alpha,
                                         jlong elapsed, const float color_matrix[], jint *errno) {
	(void)gc;
	(void)image;
	(void)*matrix;
	(void)alpha;
	(void)elapsed;
	(void)color_matrix;
	(void)errno;
	return vg_drawing_stub_not_implemented(gc);
}

// --------------------------------------------------------------------------------
// EOF
// --------------------------------------------------------------------------------
