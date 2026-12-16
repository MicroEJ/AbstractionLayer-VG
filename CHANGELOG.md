# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

For the changes of each VG Pack release and how to upgrade, read the [VG Pack changelog](https://docs.microej.com/en/latest/VEEPortingGuide/vgChangeLog.html) and the [VG Pack migration guide](https://docs.microej.com/en/latest/VEEPortingGuide/vgMigrationGuide.html).

## [8.1.0] - 2026-12-16

- Compatible with MicroEJ VG Pack 1.9.x.

### Added

- Draw a MicroUI `RenderableString` of a vector font from an image recorded once.
- Add the values `VG_FEATURE_PATH_NONE` and `VG_FEATURE_FONT_NONE` to disable the paths or the fonts from a define of the BSP.
  Migration: compare the value of `VG_FEATURE_PATH` and `VG_FEATURE_FONT`, which are now always defined.
- Add `VG_FREETYPE_has_character()` to know whether a font has a glyph for a character.
- Implement `UI_FONT_has_character()` and `UI_FONT_string_width()` of the MicroUI Abstraction Layer for vector fonts.
- Add `vg_version.h`, which gives the version of this Abstraction Layer and the versions of the packs it requires.
- Add the logs `VG_LOG_WARNING()` and `VG_LOG_DEBUG()`.
- Implement the native `VGFeatures.getFeatures()` of the MicroVG testsuite 4.6.0.

### Changed

- Require the MicroUI Abstraction Layer 14.6.0.
- Stop the build when the version of the UI Pack or of the VG Pack is not supported (see `vg_version.h`).
- Replace `VG_FEATURE_FONT_EXTERNAL` with `VG_FEATURE_EXTERNAL_RESOURCES`, for the external fonts and vector images.
  Migration: the build stops on the old define, see the VG Pack migration guide.
- Stop the build when `VG_FEATURE_EXTERNAL_RESOURCES` is `1` and `LLEXT_RES_impl.h` is not found.
- Read the offset and the length that the VG Pack 1.9.0 adds to the text functions of its Low Level API.
- Rename the global variables `library` and `renderer` to `VG_FREETYPE_library` and `VG_FREETYPE_renderer`.
- Add the parameter `error` to `VG_HELPER_layout_load_glyph()`.
- Move the sources to `inc/` and `src/`.
- Set the default log level `VG_LOG_LEVEL` to 2 (warning) in place of 3 (info).
- Change the prefix of the logs from `MICROVG` to `microvg`.
- Refuse to load an external font read in place when its resource fails to close.
- Stop a debug build on an unexpected FreeType error.
- Stop supporting the test `TestResource` of the MicroVG testsuite 4.5.0 and older on the device.

### Fixed

- Report an error when the read of an external font resource fails, instead of using wrong bytes.
- Refuse to load a font that has no Unicode charmap, which drew no character.
- Report an error when FreeType cannot load a glyph, instead of drawing the previous glyph again.
- Fix the uninitialized value that the string drawings returned when MicroUI refused the drawing.
- Fix the build with GCC 14 and the newlib C library.
- Fix the build with `VG_FEATURE_GRADIENT_FIRST_COLOR`.
- Fix the warnings of GCC `-Wall -Wextra -Wdouble-promotion`.
- Fix deviations to MISRA C:2012.

### Removed

- Remove `VG_LOG_ERROR_PRINT()`, `VG_LOG_INFO_PRINT()` and `VG_LOG_INFO_ENABLED`.
  Migration: set `VG_LOG_LEVEL`, to 3 for the info logs.
- Remove the deprecated `MEJ_LOG_ERROR_MICROVG()` and `MEJ_LOG_INFO_MICROVG()`.
- Remove the weak `LLUI_DISPLAY_waitAsynchronousDrawingEnd()`, which served the UI Packs 14.4.0 to 14.5.1.

## [8.0.3] - 2026-10-06

- Compatible with MicroEJ VG Pack 1.8.x.

### Changed

- Align the README with the other MicroEJ Abstraction Layers.
- Move the sources to `src/main/c/inc` and `src/main/c/src`: a VEE Port that uses this repository as a git submodule updates its include paths and its source list.

## [8.0.2] - 2026-09-15

- Compatible with MicroEJ VG Pack 1.8.x.

### Fixed

- Release the complex text layouter's state when the font face it was built from is closed.

## [8.0.1] - 2026-02-10

- Compatible with MicroEJ VG Pack 1.8.x.

### Added

- Add some assertions.

### Fixed

- Fix some configurations when the related option is not enabled.

## [8.0.0] - 2026-01-23

- Compatible with MicroEJ VG Pack 1.8.x.

### Added

- Add the implementation of the MicroVG native function `LLVG_IMPL_initialize()`; the _GPU_ Abstraction Layer cannot implement this function anymore.
- Add a stub implementation of `LLUI_DISPLAY_waitAsynchronousDrawingEnd()` to keep a backward compatibility with UI Packs [14.4.0-14.5.1].

### Changed

- Make this module compatible with MicroUI module 14.4.0.
- Improve traces of drawing functions.
- Change the type of the paremeter `glyph_idx` in the function `VG_HELPER_layout_load_glyph()`. 
- Change the options configuration to follow the general rule of `vg_conguration.h`: default values are `0` (means "disabled"):
	* `VG_FEATURE_FREETYPE_TTF`
	* `VG_FEATURE_FREETYPE_OTF`
	* `VG_FEATURE_FREETYPE_COLORED_EMOJI`
	* `VG_FEATURE_FONT_COMPLEX_LAYOUT`
	* `VG_FEATURE_FONT_EXTERNAL`
	* `VG_FEATURE_BUFFERED_VECTOR_IMAGE`
- Align font closing like other UI elements.

### Removed

- Remove the function `VG_HELPER_initialize()` (replaced by implementation of the function `LLVG_IMPL_initialize()`).
- Remove the weak implementation of the function `VG_DRAWING_initialize()`: the _GPU_ Abstraction Layer must initialize its components.
- Remove the traces "image" (moved in MicroVG library).

## [7.0.2] - 2025-09-16

- Compatible with MicroEJ VG Pack 1.7.x.

### Changed

- Update the license file.

### Fixed

- Fix the usage of `LLTRACE_impl.h` with the Architecture 8.x.
- Fix the default options in `vg_conguration.h`: some options are disabled by default. 

## [7.0.1] - 2025-04-09

- Compatible with MicroEJ VG Pack 1.7.x.

### Fixed

- Fix the dependency to Freetype (MicroUI Font drawings with vector fonts).

## [7.0.0] - 2024-10-09

- Compatible with MicroEJ VG Pack 1.7.x.

### Added

- Add `ui_font_drawing_vg.c` that implements the extension of MicroUI Font from a MicroVG Font.
- Add `VG_FREETYPE_string_width` (extracted from `LLVG_FONT_IMPL_string_width`).

### Changed

- Make this module compatible with MicroUI module 14.1.0.
- Change the version of `MICROVG_CONFIGURATION_VERSION` (4).

## [6.0.1] - 2024-07-23

- Compatible with MicroEJ VG Pack 1.6.x.

### Fixed

- Fix the signature of `LLVG_BVI_IMPL_map_context`.

## [6.0.0] - 2024-07-19

- Compatible with MicroEJ VG Pack 1.6.x.

### Added

- Add the API `VG_HELPER_prepare_matrix` that allows to translate the application matrix with the drawing destination point.
- Add the `drawString` painter over Freetype with vector backend.
    - Add `VG_FREETYPE_initialize`.
    - Add `VG_FREETYPE_draw_string`.
    - Add `VG_FREETYPE_IMPL_convert_color`.
- Add `LLVG_GRADIENT_impl_stub.c`: generic implementation of gradient "single color".
- Add the implementation of `LLVG_MATRIX_IMPL_transformPoint()`.
- Add the API `VG_DRAWING_initialize`, called during the initialization step.
- Add the API `VG_DRAWING_image_is_closed`.
- Add dual-array mode for paths, storing commands and parameters separately. Define the constant `VG_FEATURE_PATH` to `VG_FEATURE_PATH_DUAL_ARRAY` to use it.
    - Add `VG_PATH_get_path_param_begin`.
    - Add `VG_PATH_get_path_param_end`.
    - Add `VG_PATH_get_path_command_begin`.
    - Add `VG_PATH_get_path_command_end`.
- Add macros for mapping the following buffered vector image functions:
    - `UI_DRAWING_BVI_drawImage`.
    - `UI_DRAWING_BVI_drawFlippedImage`.
    - `UI_DRAWING_BVI_drawRotatedImageNearestNeighbor`.
    - `UI_DRAWING_BVI_drawRotatedImageBilinear`.
    - `UI_DRAWING_BVI_drawScaledImageNearestNeighbor`.
    - `UI_DRAWING_BVI_drawScaledImageBilinear`.

### Changed

- Rename files:
    - `microvg_configuration.h` becomes `vg_configuration.h`.
    - `LLVG_BVI_stub.c` becomes `LLVG_BVI_impl_stub.c`.
    - `LLVG_FONT_freetype.c` becomes `LLVG_FONT_impl_freetype.c`.
    - `LLVG_FONT_stub.c` becomes `LLVG_FONT_impl_stub.c`.
    - `LLVG_PATH_impl.c` becomes `LLVG_PATH_impl_single.c` and `LLVG_PATH_impl_dual.c`.
    - `LLVG_PATH_stub.c` becomes `LLVG_PATH_impl_stub.c`.
    - `microvg_helper.h` becomes `vg_helper.h`.
    - `microvg_trace.h` becomes `vg_trace.h`.
    - `microvg_helper.c` becomes `vg_helper.c`.
    - `microvg_path.h` becomes `vg_path.h`.
    - `microvg_font_freetype.h` becomes `vg_freetype.h`.
- Rename functions:
    - `MICROVG_PATH_get_path_encoder_format` becomes `VG_PATH_get_path_encoder_format`.
    - `MICROVG_PATH_convert_path_command` becomes `VG_PATH_convert_path_command`.
    - `MICROVG_PATH_initialize` becomes `VG_PATH_initialize`.
    - `MICROVG_PATH_get_path_header_size` becomes `VG_PATH_get_path_header_size`.
    - `MICROVG_PATH_get_path_command_size` becomes `VG_PATH_get_path_command_size`.
    - `MICROVG_PATH_get_command_parameter_number` becomes `VG_PATH_get_command_parameter_number`.
    - `MICROVG_PATH_append_path_command0` becomes `VG_PATH_append_path_command0`.
    - `MICROVG_PATH_append_path_command1` becomes `VG_PATH_append_path_command1`.
    - `MICROVG_PATH_append_path_command2` becomes `VG_PATH_append_path_command2`.
    - `MICROVG_PATH_append_path_command3` becomes `VG_PATH_append_path_command3`.
    - `MICROVG_HELPER_initialize` becomes `VG_HELPER_initialize`.
    - `MICROVG_HELPER_get_utf` becomes `VG_HELPER_get_utf`.
    - `MICROVG_HELPER_layout_configure` becomes `VG_HELPER_layout_configure`.
    - `MICROVG_HELPER_layout_load_glyph` becomes `VG_HELPER_layout_load_glyph`.
    - `MICROVG_HELPER_check_matrix` becomes `VG_HELPER_check_matrix`.
    - `MICROVG_HELPER_apply_alpha` becomes `VG_HELPER_apply_alpha`.
- Change the signature of all drawing functions: remove the parameters `x` and `y` (not backward compatible).
- Change the behavior of `VG_HELPER_initialize()`: it initializes the Abstraction Layer according to the configuration of `vg_configuration.h`.
- Change the version of `MICROVG_CONFIGURATION_VERSION` (3).
- Decrease the Freetype's heap default size (Freetype Abstraction Layer 3.0.0 requires less memory).

### Fixed

- Fix the list of MicroUI drawing functions in a buffered vector image.

### Removed

- Remove the file `LLVG_impl.c`: the function `LLVG_IMPL_initialize()` must be explicitly implemented by each backend.
- Remove the generic implementation of linear gradients (`microvg_gradient.h` and `LLVG_GRADIENT_impl.c`): the implementation is GPU-specific.
    - Remove `MICROVG_GRADIENT_get_gradient_scale_size`.
    - Remove `MICROVG_GRADIENT_get_gradient_header_size`.
- Remove the generic implementation of `Java_ej_microvg_VectorGraphicsNatives_getImage`: the implementation is GPU-specific.

## [5.0.0] - 2024-02-15

- Compatible with MicroEJ VG Pack 1.5.x.

### Added

- Add the API that allows to fix the release of the BVI resources.
- Add the API that allows to translate the application matrix with the drawing destination point.
- Add the `drawString` painter over Freetype with vector backend.

### Changed

- Make the Abstraction Layer compatible with VG pack 1.5.0 and higher.
- Make the Abstraction Layer compatible with the UI Pack 14.0.0 (MicroUI Abstraction Layer 4.0.0).
- Change the signature of all drawing functions: remove the parameters `x` and `y` (not backward compatible).

### Fixed

- Fix traces when debugging the SNI resources with external resource support.
- Remove an unused include.
- Do not define Freetype variables if `VG_FEATURE_FONT` is not defined.
- Do not call `MICROVG_PATH_initialize` if `VG_FEATURE_PATH` is not defined.

## [4.0.0] - 2023-11-13

- Compatible with MicroEJ VG Pack 1.4.2.

### Added

- Add some traces when debugging the SNI resources (external VectorFont).

### Changed

- Make the Abstraction Layer compatible with VG pack 1.4.2 and higher.

### Fixed

- Fix dynamic paths larger than 64 KB (not backward compatible).
- Fix some comments.

## [3.0.1] - 2023-07-21

- Compatible with MicroEJ VG Pack 1.4.x.

### Changed

- Make the Abstraction Layer compatible with VG pack 1.4.0 and higher.

### Fixed

- Fix the SystemView log identifiers.
- Fix the documentation of `MICROVG_HELPER_get_utf()`.
- Fix FreeType fonts closing twice.

## [3.0.0] - 2023-05-09

- Compatible with MicroEJ VG Pack 1.3.x.

### Added

- Add the compatibility with multiple Graphics Context output formats (UI Pack 13.5.0).
- Add stub implementations for all MicroVG library algorithms.
- Add `LLVG_PAINTER_impl.c` to implement all MicroVG drawings and dispatch them to `vg_drawing.h` (like MicroUI and `LLUI_PAINTER_impl.c` / `ui_drawing.h`).
- Add the MicroVG BufferedVectorImage definition (the functions to implement to draw into it).

### Changed

- Make the Abstraction Layer compatible with VG pack 1.3.0 and higher.
- MicroVG Abstraction Layer now depends on MicroUI Abstraction Layer (to manage the support of multiple Graphics Context output formats).

### Fixed

- Remove an extraneous file.
- Fix issue when measuring string width in complex layout mode.

### Removed

- Remove the useless implementation of `LLVG_PATH_IMPL_mergePaths` (useless since VG Pack 1.2).
- Remove partial Freetype implementation that manipulates the font's glyphs as bitmaps (not compatible anymore with VG pack 1.3.0).

## [2.1.0] - 2022-12-30

- Compatible with MicroEJ VG Pack 1.2.x.

### Added

- Add `LLVG_MATRIX_IMPL_multiply(c,a,b)` (C = AxB): faster than `setConcat` when destination and source target the same matrix.
- Add an entry point to initialize the path engine on startup.

### Changed

- Make the Abstraction Layer compatible with VG pack 1.2.0 and higher.
- Prevent a copy in a temp matrix when calling `postXXX` functions.

### Fixed

- Fix `A.setConcat(B,A)`

## [2.0.0] - 2022-09-02

- Compatible with MicroEJ VG Pack 1.1.x.

### Added

- Add an option to load a font from the external resources.
- Configure freetype from microvg_configuration.h header file.
- Add microvg_configuration.h versionning.
- Add an option to select the text layouter between Freetype and Harfbuzz.
- Add a function to apply an opacity on a color.

### Changed

- Make the Abstraction Layer compatible with VG pack 1.1.0 and higher.
- Manage the closed fonts.
- Use mej_log.h global log library for console logs.


## [1.0.0] - 2022-05-13

### Added

- Abstraction Layer creation.
- Initial revision based on `com.microej.clibrary.llimpl#vector-font#1.0.0`.
- Add UTF16 characters parsing in `LLVG_FONT_IMPL_string_width()`.

---
_Copyright 2021-2026 MicroEJ Corp. All rights reserved._\
_MicroEJ Corp. PROPRIETARY/CONFIDENTIAL. Use is subject to license terms._\
_Build: 7E4D1F7C_
