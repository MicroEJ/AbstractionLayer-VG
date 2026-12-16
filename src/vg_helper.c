/*
 * C
 *
 * Copyright 2022-2026 MicroEJ Corp. All rights reserved.
 * MicroEJ Corp. PROPRIETARY/CONFIDENTIAL. Use is subject to license terms.
 *
 * Build: 7E4D1F7C
 */

/**
 * @file
 * @brief MicroEJ MicroVG library low level API: helper to implement library natives
 * methods.
 * @author MicroEJ Developer Team
 * @version 8.1.0
 */

// MISRA C:2012 rule 8.6 deviation: each weak function is a default implementation that the BSP can override
// with a strong definition. The linker keeps the strong definition, and it refuses two strong definitions.
// cppcheck-suppress-file [misra-c2012-8.6] weak default implementation

// MISRA C:2012 rules 5.9, 8.9 and 21.6 deviation: the logger of the VEE Port Essentials declares a static log level
// in each file that logs, and prints through VEEPORT_PRINTF, which is printf unless the BSP sets it.
// cppcheck-suppress-file [misra-c2012-5.9] logger of the VEE Port Essentials
// cppcheck-suppress-file [misra-c2012-8.9] logger of the VEE Port Essentials
// cppcheck-suppress-file [misra-c2012-21.6] logger of the VEE Port Essentials

#include "vg_configuration.h"

// -----------------------------------------------------------------------------
// VG Pack Sanity Check
// -----------------------------------------------------------------------------

/*
 * Sanity check between the expected version of the VG Pack used by the VEE Port
 * and the actual version of this file (MicroVG Abstraction Layer's file).
 *
 * If an error is raised here, it means that a new version of the VG Pack has been
 * installed in the VEE Port or the MicroVG Abstraction Layer has been updated without any change
 * in the VEE Port. In both cases, the versions must be coherent (see the Release
 * Notes: https://docs.microej.com/en/latest/VEEPortingGuide/vgReleaseNotes.html).
 */

#include <LLVG_impl.h>
#include <LLUI_DISPLAY_impl.h>
#include "vg_version.h"

/*
 * The comparison is on MAJOR.MINOR only, because this Abstraction Layer is released apart from the
 * VG Pack: a patch of the VG Pack keeps the Abstraction Layers released for its minor version.
 */
#if !defined(LLVG_VERSION) || !defined(EXPECTED_VG_PACK_VERSION) \
	|| ((LLVG_VERSION / 100) != (EXPECTED_VG_PACK_VERSION / 100))
#error \
	"This MicroVG Abstraction Layer requires the VG Pack minor version given by EXPECTED_VG_PACK_VERSION in vg_version.h"
#endif

/*
 * The UI Pack version is read from the version macros that every UI Pack 14 defines, so that this
 * Abstraction Layer also accepts a MicroUI Abstraction Layer that gives no version header.
 */
#define INSTALLED_UI_PACK_VERSION ((LLUI_MAJOR_VERSION * 10000) + (LLUI_MINOR_VERSION * 100) + LLUI_PATCH_VERSION)

#if !defined(LLUI_MAJOR_VERSION) || !defined(LLUI_MINOR_VERSION) || !defined(LLUI_PATCH_VERSION) \
	|| !defined(MINIMUM_UI_PACK_VERSION)                                                         \
	|| (INSTALLED_UI_PACK_VERSION < MINIMUM_UI_PACK_VERSION)                                     \
	|| (INSTALLED_UI_PACK_VERSION >= (((MINIMUM_UI_PACK_VERSION / 10000) + 1) * 10000))
#error "The MicroVG Abstraction Layer requires the UI Pack range given by MINIMUM_UI_PACK_VERSION in vg_version.h"
#endif

// -----------------------------------------------------------------------------
// Includes
// -----------------------------------------------------------------------------

#include <stdint.h>

#include <LLUI_DISPLAY.h>
#include <LLVG_MATRIX_impl.h>

#include "vg_helper.h"
#include "vg_log.h"
#include "vg_trace.h"
#include "vg_drawing.h"
#include "bsp_util.h"

#if defined(VG_FEATURE_PATH) && \
	((VG_FEATURE_PATH == VG_FEATURE_PATH_SINGLE_ARRAY) || (VG_FEATURE_PATH == VG_FEATURE_PATH_DUAL_ARRAY))
#include "vg_path.h"
#endif

#if defined VG_FEATURE_FONT &&                                                              \
	(defined VG_FEATURE_FONT_FREETYPE_VECTOR || defined VG_FEATURE_FONT_FREETYPE_BITMAP) && \
	(VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_VECTOR || VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_BITMAP)
#include <assert.h>
#include <freetype/internal/ftobjs.h>
#include <inttypes.h>
#include "vg_freetype.h"
#endif

#if defined VG_FEATURE_FONT_COMPLEX_LAYOUT && (VG_FEATURE_FONT_COMPLEX_LAYOUT == 1)
#include "hb.h"
#include "hb-ft.h"
#endif

#if defined VG_FEATURE_FONT &&                                                              \
	(defined VG_FEATURE_FONT_FREETYPE_VECTOR || defined VG_FEATURE_FONT_FREETYPE_BITMAP) && \
	(VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_VECTOR || VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_BITMAP)
VG_LOG_DEFINE_MODULE()
#endif

// -----------------------------------------------------------------------------
// Defines
// -----------------------------------------------------------------------------

#define MIN_HIGH_SURROGATE  ((unsigned short)0xD800)
#define MAX_HIGH_SURROGATE  ((unsigned short)0xDBFF)
#define MIN_LOW_SURROGATE   ((unsigned short)0xDC00)
#define MAX_LOW_SURROGATE   ((unsigned short)0xDFFF)
#define MIN_SUPPLEMENTARY_CODE_POINT 0x010000

#define GET_NEXT_CHARACTER(t, l, o) ((o) >= (l) ? (unsigned short)0 : (t)[o])

#if defined VG_FEATURE_FONT_COMPLEX_LAYOUT && (VG_FEATURE_FONT_COMPLEX_LAYOUT == 1)
#define IS_SIMPLE_LAYOUT (0u == ((FT_ULong)face->face_flags & FT_FACE_FLAG_COMPLEX_LAYOUT))
#else
#define IS_SIMPLE_LAYOUT true
#endif // VG_FEATURE_FONT_COMPLEX_LAYOUT

// -----------------------------------------------------------------------------
// Public Globals
// -----------------------------------------------------------------------------

/*
 * @brief Identifies the MicroVG group to trace an event.
 */
int32_t LLVG_TRACE_group;

// -----------------------------------------------------------------------------
// Private Globals
// -----------------------------------------------------------------------------

static jfloat g_identity_matrix[LLVG_MATRIX_SIZE];

#if defined VG_FEATURE_FONT &&                                                              \
	(defined VG_FEATURE_FONT_FREETYPE_VECTOR || defined VG_FEATURE_FONT_FREETYPE_BITMAP) && \
	(VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_VECTOR || VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_BITMAP)
static FT_Face face;

// Freetype layout variables
static const unsigned short *current_text;
static unsigned int current_length;
static int current_offset;
static FT_UInt previous_glyph_index; // previous glyph index for kerning
#endif

#if defined VG_FEATURE_FONT &&                                                                                    \
	(defined VG_FEATURE_FONT_FREETYPE_VECTOR || defined VG_FEATURE_FONT_FREETYPE_BITMAP) &&                       \
	(VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_VECTOR || VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_BITMAP) && \
	defined VG_FEATURE_FONT_COMPLEX_LAYOUT && (VG_FEATURE_FONT_COMPLEX_LAYOUT == 1)
// Harfbuzz layout variables
static hb_glyph_info_t *glyph_info;
static hb_glyph_position_t *glyph_pos;
static unsigned int glyph_count;
static int current_glyph;
static hb_buffer_t *buf;
// The shaper built from the font face named by current_faceHandle, and that face's handle. A
// handle of 0 means no shaper is held.
static hb_font_t *hb_font;
static jint current_faceHandle;
#endif

// -----------------------------------------------------------------------------
// Internal functions
// -----------------------------------------------------------------------------

#if defined VG_FEATURE_FONT &&                                                              \
	(defined VG_FEATURE_FONT_FREETYPE_VECTOR || defined VG_FEATURE_FONT_FREETYPE_BITMAP) && \
	(VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_VECTOR || VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_BITMAP)
/*
 * @brief Asserts that a FreeType call succeeded. The call stays out of assert() so that NDEBUG
 * does not remove it.
 *
 * @param[in] error: the FreeType error code returned by the call.
 */
static inline void _vg_helper_freetype_assert_success(FT_Error error) {
	assert(FT_ERR(Ok) == error);
	(void)error;
}

/*
 * @brief Gives the LLVG error code of a glyph that FreeType cannot load.
 *
 * @param[in] error: the FreeType error code returned by FT_Load_Glyph().
 */
static inline jint _vg_helper_layout_error(int error) {
	return (FT_ERR(Out_Of_Memory) == error) ? LLVG_OUT_OF_MEMORY : LLVG_DATA_INVALID;
}

#endif

// -----------------------------------------------------------------------------
// LLVG_impl.h functions
// -----------------------------------------------------------------------------

// See the header file for the function documentation
void LLVG_IMPL_initialize(jint trace_group) {
	// initializes the tracer
	LLVG_TRACE_group = trace_group;

	// configures the matrix used as identity matrix (immutable)
	LLVG_MATRIX_IMPL_identity(g_identity_matrix);

	// Configures the drawing engine
	VG_DRAWING_initialize();

	// configures the path engine
#if defined(VG_FEATURE_PATH) && \
	((VG_FEATURE_PATH == VG_FEATURE_PATH_SINGLE_ARRAY) || (VG_FEATURE_PATH == VG_FEATURE_PATH_DUAL_ARRAY))
	VG_PATH_initialize();
#endif

	// configures the font engine
#if defined VG_FEATURE_FONT &&                                                              \
	(defined VG_FEATURE_FONT_FREETYPE_VECTOR || defined VG_FEATURE_FONT_FREETYPE_BITMAP) && \
	(VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_VECTOR || VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_BITMAP)

	VG_FREETYPE_initialize();
#endif
}

// -----------------------------------------------------------------------------
// vg_helper.h functions
// -----------------------------------------------------------------------------

// See the header file for the function documentation
int VG_HELPER_get_utf(const unsigned short *textCharRam, int length, int *offset) {
	unsigned short highPart = GET_NEXT_CHARACTER(textCharRam, length, *offset);
	int ret = 0; // means "error" (see doc)

	if ((highPart >= MIN_HIGH_SURROGATE) && (highPart <= MAX_HIGH_SURROGATE)) {
		if (*offset < (length - 1)) {
			unsigned short lowPart = GET_NEXT_CHARACTER(textCharRam, length, *(offset) + 1);

			if ((lowPart >= MIN_LOW_SURROGATE) && (lowPart <= MAX_LOW_SURROGATE)) {
				*offset += 2;

				ret = 0;
				ret += ((int)highPart - (int)MIN_HIGH_SURROGATE);
				ret <<= (int)10;
				ret += ((int)lowPart - (int)MIN_LOW_SURROGATE);
				ret += (int)MIN_SUPPLEMENTARY_CODE_POINT;
			}
			// else: invalid surrogate pair
		}
		// else: missing second part of surrogate pair
	} else {
		*offset += 1;

		// standard character
		ret = 0x0000FFFF & (int)highPart;
	}

	return ret;
}

#if defined VG_FEATURE_FONT &&                                                              \
	(defined VG_FEATURE_FONT_FREETYPE_VECTOR || defined VG_FEATURE_FONT_FREETYPE_BITMAP) && \
	(VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_VECTOR || VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_BITMAP)
// See the header file for the function documentation
void VG_HELPER_layout_configure(int faceHandle, const unsigned short *text, int length) {
	// Configuring starts a new iteration, so whatever a caller that stopped before the end of its own
	// iteration left open is released here.
	VG_HELPER_layout_stop();

	face = VG_FREETYPE_get_face(faceHandle);
	// For Misra rule 2.7
	(void)text;
	(void)length;

	if (IS_SIMPLE_LAYOUT) {
		// Freetype variables initialisation
		current_text = text;
		current_length = length;
		current_offset = 0;
		previous_glyph_index = 0;
	} else {
#if defined VG_FEATURE_FONT_COMPLEX_LAYOUT && (VG_FEATURE_FONT_COMPLEX_LAYOUT == 1)
		// load font in Harfbuzz only when faceHandle changes
		if (faceHandle != current_faceHandle) {
			if (0 != current_faceHandle) {
				hb_font_destroy(hb_font);
			}
			// FT_Set_Pixel_Sizes() must be called before hb_ft_font_create()
			_vg_helper_freetype_assert_success(FT_Set_Pixel_Sizes(face, 0, face->units_per_EM));
			hb_font = hb_ft_font_create(face, NULL);
			current_faceHandle = faceHandle;
		}

		buf = hb_buffer_create();
		hb_buffer_add_utf16(buf, (const uint16_t *)text, length, 0, -1);

		hb_buffer_guess_segment_properties(buf);

		hb_shape(hb_font, buf, NULL, 0);

		glyph_info = hb_buffer_get_glyph_infos(buf, &glyph_count);
		glyph_pos = hb_buffer_get_glyph_positions(buf, &glyph_count);

		current_glyph = 0;
#endif // VG_FEATURE_FONT_COMPLEX_LAYOUT
	}
}

// See the header file for the function documentation
void VG_HELPER_layout_dispose(int faceHandle) {
#if defined VG_FEATURE_FONT_COMPLEX_LAYOUT && (VG_FEATURE_FONT_COMPLEX_LAYOUT == 1)
	if (faceHandle == current_faceHandle) {
		hb_font_destroy(hb_font);
		hb_font = NULL;
		current_faceHandle = 0;
	}
#else
	(void)faceHandle;
#endif // VG_FEATURE_FONT_COMPLEX_LAYOUT
}

#endif /* if defined VG_FEATURE_FONT */

#if defined VG_FEATURE_FONT &&                                                              \
	(defined VG_FEATURE_FONT_FREETYPE_VECTOR || defined VG_FEATURE_FONT_FREETYPE_BITMAP) && \
	(VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_VECTOR || VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_BITMAP)
// See the header file for the function documentation
bool VG_HELPER_layout_load_glyph(uint32_t *glyph_idx, int *x_advance, int *y_advance, int *x_offset, int *y_offset,
                                 jint *error) {
	// Initiate return value with default values
	jint load_error = LLVG_SUCCESS;
	*glyph_idx = 0;
	*x_advance = 0;
	*y_advance = 0;
	*x_offset = 0;
	*y_offset = 0;

	bool ret = false;

	if (IS_SIMPLE_LAYOUT) {
		// Freetype layout
		FT_ULong next_char = VG_HELPER_get_utf(current_text, current_length, &current_offset);
		if (0U != next_char) {
			FT_UInt glyph_index = FT_Get_Char_Index(face, next_char);

			// cppcheck-suppress [misra-c2012-10.1] FT_LOAD_NO_SCALE of FreeType shifts a signed constant
			int ft_error = FT_Load_Glyph(face, glyph_index, FT_LOAD_NO_SCALE);
			if (FT_ERR(Ok) != ft_error) {
				VG_LOG_ERROR("Error while loading glyphid %u: 0x%x, refer to fterrdef.h", glyph_index,
				             ft_error);
				load_error = _vg_helper_layout_error(ft_error);
			} else {
				*x_advance = face->glyph->advance.x;

				// Compute Kerning
				// cppcheck-suppress [misra-c2012-10.1] FT_HAS_KERNING of FreeType masks a signed field
				if (FT_HAS_KERNING(face) && (0U != previous_glyph_index) && (0U != glyph_index)) {
					FT_Vector delta;
					_vg_helper_freetype_assert_success(FT_Get_Kerning(face, previous_glyph_index, glyph_index,
					                                                  FT_KERNING_UNSCALED,
					                                                  &delta));

					*x_offset = delta.x;
					*x_advance += delta.x;
				}

				previous_glyph_index = glyph_index;

				*glyph_idx = glyph_index;

				ret = true;
			}
		}
	} else {
#if defined VG_FEATURE_FONT_COMPLEX_LAYOUT && (VG_FEATURE_FONT_COMPLEX_LAYOUT == 1)
		// Harfbuzz layout
		if (((unsigned int)0) != glyph_count) {
			*glyph_idx = glyph_info[current_glyph].codepoint;
			*x_advance = glyph_pos[current_glyph].x_advance / 64;
			*y_advance = glyph_pos[current_glyph].y_advance / 64;
			*x_offset = glyph_pos[current_glyph].x_offset / 64;
			*y_offset = glyph_pos[current_glyph].y_offset / 64;

			glyph_count--;
			current_glyph++;

			// Load glyph
			// cppcheck-suppress [misra-c2012-10.1] FT_LOAD_NO_SCALE of FreeType shifts a signed constant
			int ft_error = FT_Load_Glyph(face, *glyph_idx, FT_LOAD_NO_SCALE);
			if (FT_ERR(Ok) != ft_error) {
				VG_LOG_ERROR("Error while loading glyphid %" PRIu32 ": 0x%x, refer to fterrdef.h", *glyph_idx,
				             ft_error);
				load_error = _vg_helper_layout_error(ft_error);
			} else {
				ret = true;
			}
		} else {
			if (NULL != buf) {
				hb_buffer_destroy(buf);
				buf = NULL;
			}
			ret = false;
		}
#endif // VG_FEATURE_FONT_COMPLEX_LAYOUT
	}

	if (NULL != error) {
		*error = load_error;
	}

	return ret;
}

// See the header file for the function documentation
void VG_HELPER_layout_stop(void) {
#if defined VG_FEATURE_FONT_COMPLEX_LAYOUT && (VG_FEATURE_FONT_COMPLEX_LAYOUT == 1)
	if (NULL != buf) {
		// The buffer, not the remaining count, is what says an iteration is still open: the count
		// reaches zero when the last glyph is handed out, one call before the iteration ends.
		hb_buffer_destroy(buf);
		buf = NULL;
		glyph_count = 0;
	}
#endif // VG_FEATURE_FONT_COMPLEX_LAYOUT
}

#endif /* if defined VG_FEATURE_FONT */

// See the header file for the function documentation
const jfloat * VG_HELPER_check_matrix(const jfloat *matrix) {
	return (NULL == matrix) ? g_identity_matrix : matrix;
}

// See the header file for the function documentation
uint32_t VG_HELPER_apply_alpha(uint32_t color, uint32_t alpha) {
	uint32_t color_alpha = (((color >> 24) & (uint32_t)0xff) * alpha) / (uint32_t)255;
	return (color & (uint32_t)0xffffff) | (color_alpha << 24);
}

// See the header file for the function documentation
void VG_HELPER_prepare_matrix(jfloat *dest, jfloat x, jfloat y, const jfloat *matrix) {
	const jfloat *local_matrix = VG_HELPER_check_matrix(matrix);

	if ((0.f != x) || (0.f != y)) {
		// Create translate matrix for initial x,y translation from graphicscontext.
		LLVG_MATRIX_IMPL_setTranslate(dest, x, y);
		LLVG_MATRIX_IMPL_concatenate(dest, local_matrix);
	} else {
		// use original matrix
		LLVG_MATRIX_IMPL_copy(dest, local_matrix);
	}
}

// -----------------------------------------------------------------------------
// Testsuite natives
// -----------------------------------------------------------------------------

// The Core Engine finds this SNI native by its name: no header declares it.
jint Java_com_microej_microvg_test_VGFeatures_getFeatures(void);

jint Java_com_microej_microvg_test_VGFeatures_getFeatures(void) {
	// The other copy of this bit table is VGFeatures.java of the MicroVG testsuite.
	static const uint32_t VG_FEATURES_PATH = (uint32_t)1U << 0;
	static const uint32_t VG_FEATURES_GRADIENT = (uint32_t)1U << 1;
	static const uint32_t VG_FEATURES_GRADIENT_FULL = (uint32_t)1U << 2;
	static const uint32_t VG_FEATURES_BUFFERED_VECTOR_IMAGE = (uint32_t)1U << 3;
	static const uint32_t VG_FEATURES_FONT = (uint32_t)1U << 4;
	static const uint32_t VG_FEATURES_FONT_COMPLEX_LAYOUT = (uint32_t)1U << 5;
	static const uint32_t VG_FEATURES_FREETYPE_TTF = (uint32_t)1U << 6;
	static const uint32_t VG_FEATURES_FREETYPE_OTF = (uint32_t)1U << 7;
	static const uint32_t VG_FEATURES_FREETYPE_COLORED_EMOJI = (uint32_t)1U << 8;

	// a configuration without a feature never reads its bit, which a compiler reports as an unused variable
	(void)VG_FEATURES_PATH;
	(void)VG_FEATURES_GRADIENT;
	(void)VG_FEATURES_GRADIENT_FULL;
	(void)VG_FEATURES_BUFFERED_VECTOR_IMAGE;
	(void)VG_FEATURES_FONT;
	(void)VG_FEATURES_FONT_COMPLEX_LAYOUT;
	(void)VG_FEATURES_FREETYPE_TTF;
	(void)VG_FEATURES_FREETYPE_OTF;
	(void)VG_FEATURES_FREETYPE_COLORED_EMOJI;

	uint32_t features = 0U;

#if defined(VG_FEATURE_PATH) && \
	((VG_FEATURE_PATH == VG_FEATURE_PATH_SINGLE_ARRAY) || (VG_FEATURE_PATH == VG_FEATURE_PATH_DUAL_ARRAY))
	features |= VG_FEATURES_PATH;
#endif

#if defined(VG_FEATURE_GRADIENT) && \
	((VG_FEATURE_GRADIENT == VG_FEATURE_GRADIENT_FULL) || (VG_FEATURE_GRADIENT == VG_FEATURE_GRADIENT_FIRST_COLOR))
	features |= VG_FEATURES_GRADIENT;
#endif

#if defined(VG_FEATURE_GRADIENT) && (VG_FEATURE_GRADIENT == VG_FEATURE_GRADIENT_FULL)
	features |= VG_FEATURES_GRADIENT_FULL;
#endif

#if defined(VG_FEATURE_BUFFERED_VECTOR_IMAGE) && (VG_FEATURE_BUFFERED_VECTOR_IMAGE == 1)
	features |= VG_FEATURES_BUFFERED_VECTOR_IMAGE;
#endif

#if defined(VG_FEATURE_FONT) && \
	((VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_VECTOR) || (VG_FEATURE_FONT == VG_FEATURE_FONT_FREETYPE_BITMAP))
	features |= VG_FEATURES_FONT;
#endif

#if defined(VG_FEATURE_FONT_COMPLEX_LAYOUT) && (VG_FEATURE_FONT_COMPLEX_LAYOUT == 1)
	features |= VG_FEATURES_FONT_COMPLEX_LAYOUT;
#endif

#if defined(VG_FEATURE_FREETYPE_TTF) && (VG_FEATURE_FREETYPE_TTF == 1)
	features |= VG_FEATURES_FREETYPE_TTF;
#endif

#if defined(VG_FEATURE_FREETYPE_OTF) && (VG_FEATURE_FREETYPE_OTF == 1)
	features |= VG_FEATURES_FREETYPE_OTF;
#endif

#if defined(VG_FEATURE_FREETYPE_COLORED_EMOJI) && (VG_FEATURE_FREETYPE_COLORED_EMOJI == 1)
	features |= VG_FEATURES_FREETYPE_COLORED_EMOJI;
#endif

	return (jint)features;
}

// The Core Engine finds this SNI native by its name: no header declares it.
jlong Java_com_microej_microvg_test_TestResource_getSNICloseFunctionForBufferedVectorImage(void);

jlong Java_com_microej_microvg_test_TestResource_getSNICloseFunctionForBufferedVectorImage(void) {
#if defined(VG_FEATURE_BUFFERED_VECTOR_IMAGE) && (VG_FEATURE_BUFFERED_VECTOR_IMAGE == 1)
	// A buffered vector image is a MicroUI image, which the Graphics Engine closes.
	// cppcheck-suppress [misra-c2012-11.6] NativeResource.closeOnGC() takes the address of the close function
	return (jlong)(uintptr_t)LLUI_DISPLAY_getImageCloseFunction();
#else
	return (jlong) - 1; // no meaning
#endif // #if defined(VG_FEATURE_BUFFERED_VECTOR_IMAGE) && (VG_FEATURE_BUFFERED_VECTOR_IMAGE == 1)
}

// -----------------------------------------------------------------------------
// EOF
// -----------------------------------------------------------------------------
