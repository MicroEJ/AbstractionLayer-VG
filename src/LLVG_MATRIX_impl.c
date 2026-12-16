/*
 * C
 *
 * Copyright 2021-2026 MicroEJ Corp. All rights reserved.
 * MicroEJ Corp. PROPRIETARY/CONFIDENTIAL. Use is subject to license terms.
 *
 * Build: 7E4D1F7C
 */

/**
 * @file
 * @brief MicroEJ MicroVG library low level API: basic implementation
 * of matrix APIs.
 * @author MicroEJ Developer Team
 * @version 8.1.0
 */

// -----------------------------------------------------------------------------
// Includes
// -----------------------------------------------------------------------------

#include <math.h>
#include <string.h>

#include <LLVG_MATRIX_impl.h>

#include "vg_helper.h"

// -----------------------------------------------------------------------------
// Macros and Defines
// -----------------------------------------------------------------------------

// Index of each element of the 3x3 matrix, stored row by row
#define MATRIX_ROW0_COL0 0
#define MATRIX_ROW0_COL1 1
#define MATRIX_ROW0_COL2 2
#define MATRIX_ROW1_COL0 3
#define MATRIX_ROW1_COL1 4
#define MATRIX_ROW1_COL2 5
#define MATRIX_ROW2_COL0 6
#define MATRIX_ROW2_COL1 7
#define MATRIX_ROW2_COL2 8

// -----------------------------------------------------------------------------
// LLVG_MATRIX_impl.h functions
// -----------------------------------------------------------------------------

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_identity(jfloat *matrix) {
	LLVG_MATRIX_IMPL_setTranslate(matrix, 0, 0);
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_copy(jfloat *dest, const jfloat *src) {
	(void)memcpy(dest, src, sizeof(float) * (size_t)LLVG_MATRIX_SIZE);
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_multiply(jfloat *dest, const jfloat *a, const jfloat *b) {
	dest[MATRIX_ROW0_COL0] = (a[MATRIX_ROW0_COL0] * b[MATRIX_ROW0_COL0]) + (a[MATRIX_ROW0_COL1] * b[MATRIX_ROW1_COL0]) +
	                         (a[MATRIX_ROW0_COL2] * b[MATRIX_ROW2_COL0]);
	dest[MATRIX_ROW0_COL1] = (a[MATRIX_ROW0_COL0] * b[MATRIX_ROW0_COL1]) + (a[MATRIX_ROW0_COL1] * b[MATRIX_ROW1_COL1]) +
	                         (a[MATRIX_ROW0_COL2] * b[MATRIX_ROW2_COL1]);
	dest[MATRIX_ROW0_COL2] = (a[MATRIX_ROW0_COL0] * b[MATRIX_ROW0_COL2]) + (a[MATRIX_ROW0_COL1] * b[MATRIX_ROW1_COL2]) +
	                         (a[MATRIX_ROW0_COL2] * b[MATRIX_ROW2_COL2]);

	dest[MATRIX_ROW1_COL0] = (a[MATRIX_ROW1_COL0] * b[MATRIX_ROW0_COL0]) + (a[MATRIX_ROW1_COL1] * b[MATRIX_ROW1_COL0]) +
	                         (a[MATRIX_ROW1_COL2] * b[MATRIX_ROW2_COL0]);
	dest[MATRIX_ROW1_COL1] = (a[MATRIX_ROW1_COL0] * b[MATRIX_ROW0_COL1]) + (a[MATRIX_ROW1_COL1] * b[MATRIX_ROW1_COL1]) +
	                         (a[MATRIX_ROW1_COL2] * b[MATRIX_ROW2_COL1]);
	dest[MATRIX_ROW1_COL2] = (a[MATRIX_ROW1_COL0] * b[MATRIX_ROW0_COL2]) + (a[MATRIX_ROW1_COL1] * b[MATRIX_ROW1_COL2]) +
	                         (a[MATRIX_ROW1_COL2] * b[MATRIX_ROW2_COL2]);

	dest[MATRIX_ROW2_COL0] = (a[MATRIX_ROW2_COL0] * b[MATRIX_ROW0_COL0]) + (a[MATRIX_ROW2_COL1] * b[MATRIX_ROW1_COL0]) +
	                         (a[MATRIX_ROW2_COL2] * b[MATRIX_ROW2_COL0]);
	dest[MATRIX_ROW2_COL1] = (a[MATRIX_ROW2_COL0] * b[MATRIX_ROW0_COL1]) + (a[MATRIX_ROW2_COL1] * b[MATRIX_ROW1_COL1]) +
	                         (a[MATRIX_ROW2_COL2] * b[MATRIX_ROW2_COL1]);
	dest[MATRIX_ROW2_COL2] = (a[MATRIX_ROW2_COL0] * b[MATRIX_ROW0_COL2]) + (a[MATRIX_ROW2_COL1] * b[MATRIX_ROW1_COL2]) +
	                         (a[MATRIX_ROW2_COL2] * b[MATRIX_ROW2_COL2]);
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_setTranslate(jfloat *matrix, jfloat x, jfloat y) {
	matrix[MATRIX_ROW0_COL0] = 1.0f;
	matrix[MATRIX_ROW0_COL1] = 0.0f;
	matrix[MATRIX_ROW0_COL2] = x;
	matrix[MATRIX_ROW1_COL0] = 0.0f;
	matrix[MATRIX_ROW1_COL1] = 1.0f;
	matrix[MATRIX_ROW1_COL2] = y;
	matrix[MATRIX_ROW2_COL0] = 0.0f;
	matrix[MATRIX_ROW2_COL1] = 0.0f;
	matrix[MATRIX_ROW2_COL2] = 1.0f;
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_setScale(jfloat *matrix, jfloat sx, jfloat sy) {
	LLVG_MATRIX_IMPL_identity(matrix);
	LLVG_MATRIX_IMPL_scale(matrix, sx, sy);
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_setRotate(jfloat *matrix, jfloat degrees) {
	LLVG_MATRIX_IMPL_identity(matrix);
	LLVG_MATRIX_IMPL_rotate(matrix, degrees);
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_setConcat(jfloat *dest, const jfloat *a, const jfloat *b) {
	if (dest == a) {
		// cppcheck-suppress [misra-c2012-18.8] the size is a define
		float temp[LLVG_MATRIX_SIZE];
		LLVG_MATRIX_IMPL_copy(temp, a);
		LLVG_MATRIX_IMPL_multiply(dest, temp, b);
	} else if (dest == b) {
		// cppcheck-suppress [misra-c2012-18.8] the size is a define
		float temp[LLVG_MATRIX_SIZE];
		LLVG_MATRIX_IMPL_copy(temp, b);
		LLVG_MATRIX_IMPL_multiply(dest, a, temp);
	} else {
		LLVG_MATRIX_IMPL_multiply(dest, a, b);
	}
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_translate(jfloat *matrix, jfloat x, jfloat y) {
	matrix[MATRIX_ROW0_COL2] = (matrix[MATRIX_ROW0_COL0] * x) + (matrix[MATRIX_ROW0_COL1] * y) +
	                           matrix[MATRIX_ROW0_COL2];
	matrix[MATRIX_ROW1_COL2] = (matrix[MATRIX_ROW1_COL0] * x) + (matrix[MATRIX_ROW1_COL1] * y) +
	                           matrix[MATRIX_ROW1_COL2];
	matrix[MATRIX_ROW2_COL2] = (matrix[MATRIX_ROW2_COL0] * x) + (matrix[MATRIX_ROW2_COL1] * y) +
	                           matrix[MATRIX_ROW2_COL2];
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_scale(jfloat *matrix, jfloat scaleX, jfloat scaleY) {
	matrix[MATRIX_ROW0_COL0] *= scaleX;
	matrix[MATRIX_ROW0_COL1] *= scaleY;
	matrix[MATRIX_ROW1_COL0] *= scaleX;
	matrix[MATRIX_ROW1_COL1] *= scaleY;
	matrix[MATRIX_ROW2_COL0] *= scaleX;
	matrix[MATRIX_ROW2_COL1] *= scaleY;
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_rotate(jfloat *matrix, jfloat angleDegrees) {
	float angleRadians = DEG_TO_RAD(angleDegrees);

	// computes cosine and sine values.
	float cosAngle = cosf(angleRadians);
	float sinAngle = sinf(angleRadians);

	float tmp;

	tmp = (cosAngle * matrix[MATRIX_ROW0_COL0]) + (sinAngle * matrix[MATRIX_ROW0_COL1]);
	matrix[MATRIX_ROW0_COL1] = (cosAngle * matrix[MATRIX_ROW0_COL1]) - (sinAngle * matrix[MATRIX_ROW0_COL0]);
	matrix[MATRIX_ROW0_COL0] = tmp;

	tmp = (cosAngle * matrix[MATRIX_ROW1_COL0]) + (sinAngle * matrix[MATRIX_ROW1_COL1]);
	matrix[MATRIX_ROW1_COL1] = (cosAngle * matrix[MATRIX_ROW1_COL1]) - (sinAngle * matrix[MATRIX_ROW1_COL0]);
	matrix[MATRIX_ROW1_COL0] = tmp;

	tmp = (cosAngle * matrix[MATRIX_ROW2_COL0]) + (sinAngle * matrix[MATRIX_ROW2_COL1]);
	matrix[MATRIX_ROW2_COL1] = (cosAngle * matrix[MATRIX_ROW2_COL1]) - (sinAngle * matrix[MATRIX_ROW2_COL0]);
	matrix[MATRIX_ROW2_COL0] = tmp;
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_concatenate(jfloat *matrix, const jfloat *other) {
	// cppcheck-suppress [misra-c2012-18.8] the size is a define
	float temp[LLVG_MATRIX_SIZE];
	LLVG_MATRIX_IMPL_copy(temp, matrix);
	LLVG_MATRIX_IMPL_multiply(matrix, temp, other);
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_postTranslate(jfloat *matrix, jfloat dx, jfloat dy) {
	// cppcheck-suppress [misra-c2012-18.8] the size is a define
	float a[LLVG_MATRIX_SIZE];
	// cppcheck-suppress [misra-c2012-18.8] the size is a define
	float b[LLVG_MATRIX_SIZE];
	LLVG_MATRIX_IMPL_setTranslate(a, dx, dy);
	LLVG_MATRIX_IMPL_copy(b, matrix);
	LLVG_MATRIX_IMPL_multiply(matrix, a, b);
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_postScale(jfloat *matrix, jfloat sx, jfloat sy) {
	// cppcheck-suppress [misra-c2012-18.8] the size is a define
	float a[LLVG_MATRIX_SIZE];
	// cppcheck-suppress [misra-c2012-18.8] the size is a define
	float b[LLVG_MATRIX_SIZE];
	LLVG_MATRIX_IMPL_identity(a);
	LLVG_MATRIX_IMPL_scale(a, sx, sy);
	LLVG_MATRIX_IMPL_copy(b, matrix);
	LLVG_MATRIX_IMPL_multiply(matrix, a, b);
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_postRotate(jfloat *matrix, jfloat degrees) {
	// cppcheck-suppress [misra-c2012-18.8] the size is a define
	float a[LLVG_MATRIX_SIZE];
	// cppcheck-suppress [misra-c2012-18.8] the size is a define
	float b[LLVG_MATRIX_SIZE];
	LLVG_MATRIX_IMPL_identity(a);
	LLVG_MATRIX_IMPL_rotate(a, degrees);
	LLVG_MATRIX_IMPL_copy(b, matrix);
	LLVG_MATRIX_IMPL_multiply(matrix, a, b);
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_postConcat(jfloat *matrix, const jfloat *other) {
	// cppcheck-suppress [misra-c2012-18.8] the size is a define
	float a[LLVG_MATRIX_SIZE];
	LLVG_MATRIX_IMPL_copy(a, matrix);
	LLVG_MATRIX_IMPL_multiply(matrix, other, a);
}

// See the header file for the function documentation
void LLVG_MATRIX_IMPL_transformPoint(jfloat *x, jfloat *y, const jfloat *matrix) {
	// transform width
	jfloat tw = (*x * matrix[MATRIX_ROW2_COL0]) + (*y * matrix[MATRIX_ROW2_COL1]) + matrix[MATRIX_ROW2_COL2];
	if (tw <= 0.0f) {
		*x = 0;
		*y = 0;
	} else {
		// transform x and y
		jfloat tx = (*x * matrix[MATRIX_ROW0_COL0]) + (*y * matrix[MATRIX_ROW0_COL1]) + matrix[MATRIX_ROW0_COL2];
		jfloat ty = (*x * matrix[MATRIX_ROW1_COL0]) + (*y * matrix[MATRIX_ROW1_COL1]) + matrix[MATRIX_ROW1_COL2];

		// compute projected x and y
		*x = tx / tw;
		*y = ty / tw;
	}
}

// -----------------------------------------------------------------------------
// EOF
// -----------------------------------------------------------------------------
