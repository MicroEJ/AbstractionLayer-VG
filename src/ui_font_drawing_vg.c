/*
 * C
 *
 * Copyright 2024-2026 MicroEJ Corp. All rights reserved.
 * MicroEJ Corp. PROPRIETARY/CONFIDENTIAL. Use is subject to license terms.
 *
 * Build: 7E4D1F7C
 */

/*
 * @file
 * @brief Implements the functions of ui_font_drawing.h and ui_font.h for the MicroVG font
 * format, and the native of LLVG_FONT_impl.h that initializes the context of a MicroUI RenderableString from its
 * recorded image. This file is required (must be compiled in the C project) but should not be modified (except
 * when the VEE port uses more than 3 destination formats, see below).
 *
 * This file follows strictly the same concept as ui_drawing.c but for MicroVG
 * library.
 *
 * @author MicroEJ Developer Team
 * @version 8.1.0
 * @see ui_drawing.c
 */

// MISRA C:2012 rule 8.6 deviation: this file overrides weak default implementations of another Abstraction Layer
// with strong definitions. The linker keeps the strong definition, and it refuses two strong definitions.
// cppcheck-suppress-file [misra-c2012-8.6] strong override of a weak default implementation

// --------------------------------------------------------------------------------
// Includes
// --------------------------------------------------------------------------------

#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <string.h>

#include <LLUI_DISPLAY.h>
#include <LLVG_BVI_impl.h>
#include <LLVG_FONT_impl.h>
#include <LLVG_MATRIX_impl.h>

#include "ui_font.h"
#include "ui_font_drawing.h"
#include "vg_drawing.h"
#include "vg_freetype.h"

// --------------------------------------------------------------------------------
// Defines
// --------------------------------------------------------------------------------

/*
 * @brief Redirects all ui_font_drawing.h functions to this file
 */
#define UI_FONT_DRAWING_VG_FUNCTIONS_SUFFIX GET_CUSTOM_FONT_FUNCTIONS_SUFFIX(UI_FONT_FORMAT_VG)
#define UI_FONT_DRAWING_VG_drawString CONCAT(UI_FONT_DRAWING_drawString_custom, UI_FONT_DRAWING_VG_FUNCTIONS_SUFFIX)
#define UI_FONT_DRAWING_VG_drawScaledStringBilinear CONCAT(UI_FONT_DRAWING_drawScaledStringBilinear_custom, \
														   UI_FONT_DRAWING_VG_FUNCTIONS_SUFFIX)
#define UI_FONT_DRAWING_VG_drawCharWithRotationBilinear CONCAT(UI_FONT_DRAWING_drawCharWithRotationBilinear_custom, \
															   UI_FONT_DRAWING_VG_FUNCTIONS_SUFFIX)
#define UI_FONT_DRAWING_VG_drawCharWithRotationNearestNeighbor CONCAT( \
			UI_FONT_DRAWING_drawCharWithRotationNearestNeighbor_custom, UI_FONT_DRAWING_VG_FUNCTIONS_SUFFIX)
#define UI_FONT_DRAWING_VG_drawRenderableString CONCAT(UI_FONT_DRAWING_drawRenderableString_custom, \
													   UI_FONT_DRAWING_VG_FUNCTIONS_SUFFIX)
#define UI_FONT_DRAWING_VG_drawScaledRenderableStringBilinear CONCAT( \
			UI_FONT_DRAWING_drawScaledRenderableStringBilinear_custom, UI_FONT_DRAWING_VG_FUNCTIONS_SUFFIX)
#define UI_FONT_VG_has_character CONCAT(UI_FONT_has_character_custom, UI_FONT_DRAWING_VG_FUNCTIONS_SUFFIX)
#define UI_FONT_VG_string_width CONCAT(UI_FONT_string_width_custom, UI_FONT_DRAWING_VG_FUNCTIONS_SUFFIX)

/*
 * @brief Size of the SNI context of a MicroUI RenderableString of a vector font, in bytes: the size of
 * VG_RenderableString on the 32-bit targets. VectorFont.RENDERABLE_STRING_CONTEXT_SIZE of the MicroVG implementation
 * library, which allocates the context, gives the same size: the two sizes must stay equal.
 */
#define VG_RENDERABLE_STRING_CONTEXT_SIZE 28U
#define VG_RENDERABLE_STRING_SIZE_IS_EXPECTED (VG_RENDERABLE_STRING_CONTEXT_SIZE == sizeof(VG_RenderableString))

/*
 * @brief Mask of the red, green and blue components of a MicroUI color.
 */
#define VG_RENDERABLE_STRING_RGB_MASK 0xffffffU

/*
 * @brief Mask and shifts of one 8-bit color component of a MicroUI color.
 */
#define VG_RENDERABLE_STRING_COMPONENT_MASK 0xffU
#define VG_RENDERABLE_STRING_RED_SHIFT 16U
#define VG_RENDERABLE_STRING_GREEN_SHIFT 8U

/*
 * @brief Layout of the color matrix of VG_DRAWING_drawImage(), named as in VectorGraphicsPainter of the VG Pack.
 */
#define VG_RENDERABLE_STRING_COLOR_MATRIX_SIZE 20
#define VG_RENDERABLE_STRING_COLOR_MATRIX_RED_CONSTANT 4
#define VG_RENDERABLE_STRING_COLOR_MATRIX_GREEN_CONSTANT 9
#define VG_RENDERABLE_STRING_COLOR_MATRIX_BLUE_CONSTANT 14
#define VG_RENDERABLE_STRING_COLOR_MATRIX_ALPHA_MULTIPLIER 18

// --------------------------------------------------------------------------------
// Typedefs
// --------------------------------------------------------------------------------

/**
 * @brief Represents a MicroUI Font extended by MicroVG
 *
 * @see getFont(int size) in VectorFont.java
 */
typedef struct {
	/**
	 * @brief The MicroUI Font header
	 */
	MICROUI_Font ui_font;

	/**
	 * @brief The identifier of the MicroVG Font.
	 */
	jint vg_font_handle;

	/**
	 * @brief The size to apply on the MicroVG Font.
	 */
	jint vg_font_size;
} MICROUI_FontVG;

/**
 * @brief Represents the SNI context of a MicroUI RenderableString of a vector font.
 *
 * @see allocateRenderableStringSNIContext() of VectorFont.java
 */
typedef struct {
	/**
	 * @brief A copy of the MicroVG buffered vector image that holds the recorded string. Its data is
	 * NULL when the string has not been recorded.
	 */
	MICROVG_Image image;

	/**
	 * @brief The margin of the recorded image above the line, in pixels.
	 */
	int32_t margin;
} VG_RenderableString;

/*
 * @brief Fails the build when the size of VG_RenderableString is not VG_RENDERABLE_STRING_CONTEXT_SIZE, so when this
 * Abstraction Layer and VectorFont.RENDERABLE_STRING_CONTEXT_SIZE of the VG Pack disagree on the size of the context.
 */
// cppcheck-suppress [misra-c2012-2.3] the type only checks a size at compile time
typedef uint8_t VG_RenderableStringSizeCheck[VG_RENDERABLE_STRING_SIZE_IS_EXPECTED ? 1 : -1];

// --------------------------------------------------------------------------------
// Function declarations
// --------------------------------------------------------------------------------

/*
 * @brief Declares the custom font functions of ui_font.c and ui_font_drawing.c that this file implements. No header
 * declares them.
 */
bool UI_FONT_VG_has_character(uint32_t code_point, MICROUI_Font *font);
jint UI_FONT_VG_string_width(jchar *chars, jint length, MICROUI_Font *font);
DRAWING_Status UI_FONT_DRAWING_VG_drawString(MICROUI_GraphicsContext *gc, jchar *chars, jint length,
                                             MICROUI_Font *font, jint x, jint y);
DRAWING_Status UI_FONT_DRAWING_VG_drawRenderableString(MICROUI_GraphicsContext *gc, jchar *chars, jint length,
                                                       MICROUI_Font *font, jint width,
                                                       MICROUI_RenderableString *renderableString, jint x, jint y);
DRAWING_Status UI_FONT_DRAWING_VG_drawScaledStringBilinear(MICROUI_GraphicsContext *gc, jchar *chars,
                                                           jint length, MICROUI_Font *font, jint x, jint y,
                                                           jfloat xRatio, jfloat yRatio);
DRAWING_Status UI_FONT_DRAWING_VG_drawScaledRenderableStringBilinear(MICROUI_GraphicsContext *gc, jchar *chars,
                                                                     jint length, MICROUI_Font *font, jint width,
                                                                     MICROUI_RenderableString *renderableString,
                                                                     jint x, jint y, jfloat xRatio, jfloat yRatio);
DRAWING_Status UI_FONT_DRAWING_VG_drawCharWithRotationBilinear(MICROUI_GraphicsContext *gc, jchar c,
                                                               MICROUI_Font *font, jint x, jint y,
                                                               jint xRotation, jint yRotation, jfloat angle,
                                                               jint alpha);
DRAWING_Status UI_FONT_DRAWING_VG_drawCharWithRotationNearestNeighbor(MICROUI_GraphicsContext *gc, jchar c,
                                                                      MICROUI_Font *font, jint x, jint y,
                                                                      jint xRotation, jint yRotation,
                                                                      jfloat angle, jint alpha);

// --------------------------------------------------------------------------------
// Private functions
// --------------------------------------------------------------------------------

/*
 * @brief Gets the MicroVG font that extends a MicroUI font.
 */
static inline MICROUI_FontVG * _get_vg_font(MICROUI_Font *font) {
	// cppcheck-suppress [misra-c2012-11.3] a MicroVG font starts with its MicroUI font
	return (MICROUI_FontVG *)font;
}

/*
 * @brief Copies the SNI context of a MicroUI RenderableString of a vector font, and tells whether the string has been
 * recorded.
 *
 * memcpy() needs no alignment of the byte array that holds the context.
 *
 * @return true when the string has been recorded, false when it is drawn as drawString draws it.
 */
static inline bool _read_recorded_string(VG_RenderableString *destination, const MICROUI_RenderableString *source) {
	(void)memcpy(destination, source, sizeof(VG_RenderableString));
	return NULL != destination->image.data;
}

/*
 * @brief Fills a color matrix that replaces the color of a string recorded in opaque black by a color, and keeps
 * its alpha.
 *
 * @param[out] color_matrix the color matrix of VG_RENDERABLE_STRING_COLOR_MATRIX_SIZE elements.
 * @param[in] color the MicroUI color, 0xRRGGBB.
 */
static void _set_color_matrix(float color_matrix[], jint color) {
	for (int32_t i = 0; i < VG_RENDERABLE_STRING_COLOR_MATRIX_SIZE; i++) {
		color_matrix[i] = 0.f;
	}

	uint32_t rgb = (uint32_t)color;
	uint32_t red = (rgb >> VG_RENDERABLE_STRING_RED_SHIFT) & VG_RENDERABLE_STRING_COMPONENT_MASK;
	uint32_t green = (rgb >> VG_RENDERABLE_STRING_GREEN_SHIFT) & VG_RENDERABLE_STRING_COMPONENT_MASK;
	uint32_t blue = rgb & VG_RENDERABLE_STRING_COMPONENT_MASK;
	color_matrix[VG_RENDERABLE_STRING_COLOR_MATRIX_RED_CONSTANT] = (float)red;
	color_matrix[VG_RENDERABLE_STRING_COLOR_MATRIX_GREEN_CONSTANT] = (float)green;
	color_matrix[VG_RENDERABLE_STRING_COLOR_MATRIX_BLUE_CONSTANT] = (float)blue;
	color_matrix[VG_RENDERABLE_STRING_COLOR_MATRIX_ALPHA_MULTIPLIER] = 1.f;
}

/*
 * @brief Draws the recorded image of a MicroUI RenderableString of a vector font in the color of the graphics context.
 *
 * @param[in] gc the graphics context to draw on.
 * @param[in] renderable_string the context of the renderable string, whose image data is not NULL.
 * @param[in] matrix the transformation matrix of the recorded image.
 *
 * @return the drawing status.
 */
static DRAWING_Status _draw_recorded_string(MICROUI_GraphicsContext *gc, VG_RenderableString *renderable_string,
                                            jfloat *matrix) {
	float color_matrix[VG_RENDERABLE_STRING_COLOR_MATRIX_SIZE];
	const float *applied_color_matrix = NULL;
	jint error = LLVG_SUCCESS;

	if (0U != ((uint32_t)gc->foreground_color & VG_RENDERABLE_STRING_RGB_MASK)) {
		// The string is recorded in opaque black: any other color takes a color matrix.
		_set_color_matrix(color_matrix, gc->foreground_color);
		applied_color_matrix = color_matrix;
	}

	DRAWING_Status status = VG_DRAWING_drawImage(gc, &renderable_string->image, matrix, 0xff /* fully opaque */,
	                                             (jlong)0, applied_color_matrix, &error);

	// The drawing log flags already report LLVG_OUT_OF_MEMORY.
	if ((LLVG_SUCCESS != error) && (LLVG_OUT_OF_MEMORY != error)) {
		LLUI_DISPLAY_reportError(gc, DRAWING_LOG_LIBRARY_INCIDENT);
	}
	return status;
}

// --------------------------------------------------------------------------------
// ui_font_drawing.h functions
// --------------------------------------------------------------------------------

// See the header file for the function documentation
// cppcheck-suppress [unknownMacro] the CI analysis has no MicroUI header, so it cannot expand CONCAT
DRAWING_Status UI_FONT_DRAWING_VG_drawString(MICROUI_GraphicsContext *gc, jchar *chars, jint length, MICROUI_Font *font,
                                             jint x, jint y) {
	const MICROUI_FontVG *vg_font = _get_vg_font(font);
	jfloat translated_matrix[LLVG_MATRIX_SIZE];
	LLVG_MATRIX_IMPL_setTranslate(translated_matrix, x, y);
	return VG_DRAWING_drawString(gc, chars, length, vg_font->vg_font_handle, vg_font->vg_font_size, translated_matrix,
	                             0xff /* fully opaque */, LLVG_BLEND_SRC_OVER, LLVG_FONT_DEFAULT_LETTER_SPACING);
}

// See the header file for the function documentation
// cppcheck-suppress-begin [constParameterPointer] the signature is the one that ui_font_drawing.c of MicroUI declares
DRAWING_Status UI_FONT_DRAWING_VG_drawRenderableString(MICROUI_GraphicsContext *gc, jchar *chars, jint length,
                                                       MICROUI_Font *font, jint width,
                                                       MICROUI_RenderableString *renderableString, jint x, jint y) {
	// cppcheck-suppress-end [constParameterPointer]
	(void)width;
	DRAWING_Status status;
	VG_RenderableString recorded;

	if (_read_recorded_string(&recorded, renderableString)) {
		jint top = y - recorded.margin;
		jfloat matrix[LLVG_MATRIX_SIZE];
		LLVG_MATRIX_IMPL_setTranslate(matrix, (jfloat)x, (jfloat)top);
		status = _draw_recorded_string(gc, &recorded, matrix);
	} else {
		status = UI_FONT_DRAWING_VG_drawString(gc, chars, length, font, x, y);
	}
	return status;
}

// See the header file for the function documentation
DRAWING_Status UI_FONT_DRAWING_VG_drawScaledStringBilinear(MICROUI_GraphicsContext *gc, jchar *chars, jint length,
                                                           MICROUI_Font *font, jint x, jint y, jfloat xRatio,
                                                           jfloat yRatio) {
	const MICROUI_FontVG *vg_font = _get_vg_font(font);
	jfloat translated_matrix[LLVG_MATRIX_SIZE];
	LLVG_MATRIX_IMPL_setScale(translated_matrix, xRatio, yRatio);
	LLVG_MATRIX_IMPL_postTranslate(translated_matrix, x, y);
	return VG_DRAWING_drawString(gc, chars, length, vg_font->vg_font_handle, vg_font->vg_font_size, translated_matrix,
	                             0xff /* fully opaque */, LLVG_BLEND_SRC_OVER, LLVG_FONT_DEFAULT_LETTER_SPACING);
}

// See the header file for the function documentation
// cppcheck-suppress-begin [constParameterPointer] the signature is the one that ui_font_drawing.c of MicroUI declares
DRAWING_Status UI_FONT_DRAWING_VG_drawScaledRenderableStringBilinear(MICROUI_GraphicsContext *gc, jchar *chars,
                                                                     jint length, MICROUI_Font *font, jint width,
                                                                     MICROUI_RenderableString *renderableString,
                                                                     jint x, jint y, jfloat xRatio, jfloat yRatio) {
	// cppcheck-suppress-end [constParameterPointer]
	(void)width;
	DRAWING_Status status;
	VG_RenderableString recorded;

	if (_read_recorded_string(&recorded, renderableString)) {
		jfloat margin = (jfloat)recorded.margin;
		jfloat matrix[LLVG_MATRIX_SIZE];
		LLVG_MATRIX_IMPL_setTranslate(matrix, 0.f, -margin);
		LLVG_MATRIX_IMPL_postScale(matrix, xRatio, yRatio);
		LLVG_MATRIX_IMPL_postTranslate(matrix, (jfloat)x, (jfloat)y);
		status = _draw_recorded_string(gc, &recorded, matrix);
	} else {
		status = UI_FONT_DRAWING_VG_drawScaledStringBilinear(gc, chars, length, font, x, y, xRatio, yRatio);
	}
	return status;
}

// See the header file for the function documentation
DRAWING_Status UI_FONT_DRAWING_VG_drawCharWithRotationBilinear(MICROUI_GraphicsContext *gc, jchar c, MICROUI_Font *font,
                                                               jint x, jint y, jint xRotation, jint yRotation,
                                                               jfloat angle, jint alpha) {
	const MICROUI_FontVG *vg_font = _get_vg_font(font);
	jfloat translated_matrix[LLVG_MATRIX_SIZE];

	// retrieve the non-translated rotation center
	jint relative_x_rotation = xRotation - x;
	jint relative_y_rotation = yRotation - y;

	// rotate around the rotation center
	LLVG_MATRIX_IMPL_setTranslate(translated_matrix, -relative_x_rotation, -relative_y_rotation);
	LLVG_MATRIX_IMPL_postRotate(translated_matrix, angle);
	LLVG_MATRIX_IMPL_postTranslate(translated_matrix, relative_x_rotation, relative_y_rotation);

	// translate to the destination point
	LLVG_MATRIX_IMPL_postTranslate(translated_matrix, x, y);

	return VG_DRAWING_drawString(gc, &c, 1, vg_font->vg_font_handle, vg_font->vg_font_size, translated_matrix, alpha,
	                             LLVG_BLEND_SRC_OVER, LLVG_FONT_DEFAULT_LETTER_SPACING);
}

// See the header file for the function documentation
DRAWING_Status UI_FONT_DRAWING_VG_drawCharWithRotationNearestNeighbor(MICROUI_GraphicsContext *gc, jchar c,
                                                                      MICROUI_Font *font, jint x, jint y,
                                                                      jint xRotation, jint yRotation, jfloat angle,
                                                                      jint alpha) {
	return UI_FONT_DRAWING_VG_drawCharWithRotationBilinear(gc, c, font, x, y, xRotation, yRotation, angle, alpha);
}

// --------------------------------------------------------------------------------
// ui_font.h functions
// --------------------------------------------------------------------------------

// See the header file ui_font.h of the C Module MicroUI for the function documentation
// cppcheck-suppress [constParameterPointer] the signature is the one that ui_font.c of MicroUI declares
jint UI_FONT_VG_string_width(jchar *chars, jint length, MICROUI_Font *font) {
#if defined VG_FEATURE_FONT &&                                                              \
	(defined VG_FEATURE_FONT_FREETYPE_VECTOR || defined VG_FEATURE_FONT_FREETYPE_BITMAP) && \
	(VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_VECTOR || VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_BITMAP)
	const MICROUI_FontVG *vg_font = _get_vg_font(font);
	return (jint)ceil(VG_FREETYPE_string_width(chars, length, vg_font->vg_font_handle, vg_font->vg_font_size,
	                                           LLVG_FONT_DEFAULT_LETTER_SPACING));
#else
	(void)chars;
	(void)length;
	(void)font;
	return 0;
#endif
}

// See the header file ui_font.h of the C Module MicroUI for the function documentation
bool UI_FONT_VG_has_character(uint32_t code_point, MICROUI_Font *font) {
#if defined VG_FEATURE_FONT &&                                                              \
	(defined VG_FEATURE_FONT_FREETYPE_VECTOR || defined VG_FEATURE_FONT_FREETYPE_BITMAP) && \
	(VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_VECTOR || VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_BITMAP)
	const MICROUI_FontVG *vg_font = _get_vg_font(font);
	return VG_FREETYPE_has_character(code_point, vg_font->vg_font_handle);
#else
	(void)code_point;
	(void)font;
	return false;
#endif
}

// --------------------------------------------------------------------------------
// LLVG_FONT_impl.h functions
// --------------------------------------------------------------------------------

// See the header file for the function documentation
jboolean LLVG_FONT_IMPL_initialize_renderable_string(jbyte *context, MICROUI_Image *image, jint margin,
                                                     jlong *close_on_gc_parameters) {
	jboolean initialized = (jboolean)JFALSE;

#if defined VG_FEATURE_BUFFERED_VECTOR_IMAGE && (VG_FEATURE_BUFFERED_VECTOR_IMAGE == 1)
	// The context size of the MicroVG implementation is the size of VG_RenderableString.
	// cppcheck-suppress [misra-c2012-11.3, misra-c2012-18.4] SNI_getArrayLength() reads the jint before the array
	assert(sizeof(VG_RenderableString) == (size_t)SNI_getArrayLength(context));
	VG_RenderableString renderable_string = { .margin = (int32_t)margin };
	// The buffer of the MicroUI image holds the MicroVG buffered vector image, as for BufferedVectorImage.
	LLVG_BVI_IMPL_map_context(image, &renderable_string.image);
	// memcpy() needs no alignment of the byte array. The source is cast to a const void pointer, as MISRA C:2012
	// rule 21.15 requires.
	(void)memcpy(context, (const void *)&renderable_string, sizeof(VG_RenderableString));
	// The indices of the resource and of its close function in the parameters of NativeResource.closeOnGC().
	// VectorFont of the MicroVG implementation library uses the same indices: the two must stay equal.
	const size_t resource_index = 0U;
	const size_t close_function_index = 1U;
	// NativeResource.closeOnGC() names a registered resource by its resource and its close function: the image, by its
	// address, and the close function of the MicroUI images, with which the Graphics Engine registered it.
	// cppcheck-suppress [misra-c2012-11.4] the resource of a renderable string is the address of its image
	close_on_gc_parameters[resource_index] = (jlong)(uintptr_t)LLUI_DISPLAY_getAddress(image);
	// cppcheck-suppress [misra-c2012-11.6] NativeResource.closeOnGC() takes the address of the close function
	jlong close_function = (jlong)(uintptr_t)LLUI_DISPLAY_getImageCloseFunction();
	close_on_gc_parameters[close_function_index] = close_function;
	initialized = (jboolean)JTRUE;
#else
	(void)context;
	(void)image;
	(void)margin;
	(void)close_on_gc_parameters;
#endif // #if defined VG_FEATURE_BUFFERED_VECTOR_IMAGE && (VG_FEATURE_BUFFERED_VECTOR_IMAGE == 1)
	return initialized;
}

// -----------------------------------------------------------------------------
// EOF
// -----------------------------------------------------------------------------
