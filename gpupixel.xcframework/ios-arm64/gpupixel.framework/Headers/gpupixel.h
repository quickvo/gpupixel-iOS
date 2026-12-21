/*
 * GPUPixel
 *
 * Created by PixPark on 2021/6/24.
 * Copyright © 2021 PixPark. All rights reserved.
 */

#pragma once

#if __has_include(<Foundation/Foundation.h>)
#import <Foundation/Foundation.h>
#endif

#if defined(__APPLE__)
#if __has_include(<gpupixel/RTCBeautyFilter.h>)
#import <gpupixel/RTCBeautyFilter.h>
#elif __has_include("iOS/Filter/Objc/RTCBeautyFilter.h")
#import "iOS/Filter/Objc/RTCBeautyFilter.h"
#endif
#endif

#ifdef __cplusplus

// core
#include "gpupixel/gpupixel_define.h"
// utils
#include "gpupixel/utils/math_toolbox.h"

// source
#include "gpupixel/source/source.h"
#include "gpupixel/source/source_image.h"
#include "gpupixel/source/source_raw_data.h"

// sink
#include "gpupixel/sink/sink.h"
#include "gpupixel/sink/sink_raw_data.h"
#include "gpupixel/sink/sink_render.h"
#if defined(GPUPIXEL_MAC) || defined(GPUPIXEL_IOS)
#include "gpupixel/sink/sink_view.h"
#endif
// face detect
#include "gpupixel/face_detector/face_detector.h"
#include "gpupixel/pose_detector/pose_detector.h"
#include "gpupixel/pose_detector/wave_gesture.h"
// ios_pose_detector.h is not part of the public iOS package yet.
// #include "gpupixel/pose_detector/ios_pose_detector.h"

// base filters
#include "gpupixel/filter/filter.h"
#include "gpupixel/filter/filter_group.h"

// face filters
#include "gpupixel/filter/beauty_face_filter.h"
#include "gpupixel/filter/blusher_filter.h"
#include "gpupixel/filter/face_makeup_filter.h"
#include "gpupixel/filter/face_reshape_filter.h"
#include "gpupixel/filter/lipstick_filter.h"
#include "gpupixel/filter/brow_filter.h"
#include "gpupixel/filter/eyesline_filter.h"
#include "gpupixel/filter/eyeslash_filter.h"
#include "gpupixel/filter/eyespupil_filter.h"
#include "gpupixel/filter/teeth_white_filter.h"
#include "gpupixel/filter/small_murder_filter.h"
#include "gpupixel/filter/eyeshadow_filter.h"
#include "gpupixel/filter/chun_yu_filter.h"
#include "gpupixel/filter/shenyan_filter.h"

// general filters
#include "gpupixel/filter/bilateral_filter.h"
#include "gpupixel/filter/box_blur_filter.h"
#include "gpupixel/filter/soft_blur_filter.h"
#include "gpupixel/filter/grain_filter.h"
#include "gpupixel/filter/glow_filter.h"
#include "gpupixel/filter/box_high_pass_filter.h"
#include "gpupixel/filter/brightness_filter.h"
#include "gpupixel/filter/canny_edge_detection_filter.h"
#include "gpupixel/filter/color_invert_filter.h"
#include "gpupixel/filter/color_matrix_filter.h"
#include "gpupixel/filter/contrast_filter.h"
#include "gpupixel/filter/convolution3x3_filter.h"
#include "gpupixel/filter/crosshatch_filter.h"
#include "gpupixel/filter/directional_non_maximum_suppression_filter.h"
#include "gpupixel/filter/directional_sobel_edge_detection_filter.h"
#include "gpupixel/filter/emboss_filter.h"
#include "gpupixel/filter/exposure_filter.h"
#include "gpupixel/filter/gaussian_blur_filter.h"
#include "gpupixel/filter/gaussian_blur_mono_filter.h"
#include "gpupixel/filter/glass_sphere_filter.h"
#include "gpupixel/filter/grayscale_filter.h"
#include "gpupixel/filter/halftone_filter.h"
#include "gpupixel/filter/hsb_filter.h"
#include "gpupixel/filter/hue_filter.h"
#include "gpupixel/filter/ios_blur_filter.h"
#include "gpupixel/filter/luminance_range_filter.h"
#include "gpupixel/filter/nearby_sampling3x3_filter.h"
#include "gpupixel/filter/non_maximum_suppression_filter.h"
#include "gpupixel/filter/pixellation_filter.h"
#include "gpupixel/filter/posterize_filter.h"
#include "gpupixel/filter/rgb_filter.h"
#include "gpupixel/filter/saturation_filter.h"
#include "gpupixel/filter/single_component_gaussian_blur_filter.h"
#include "gpupixel/filter/single_component_gaussian_blur_mono_filter.h"
#include "gpupixel/filter/sketch_filter.h"
#include "gpupixel/filter/smooth_toon_filter.h"
#include "gpupixel/filter/sobel_edge_detection_filter.h"
#include "gpupixel/filter/sphere_refraction_filter.h"
#include "gpupixel/filter/toon_filter.h"
#include "gpupixel/filter/weak_pixel_inclusion_filter.h"
#include "gpupixel/filter/white_balance_filter.h"
#include "gpupixel/filter/temperature_filter.h"
#include "gpupixel/filter/background_segment_filter.h"
#include "gpupixel/filter/background_segment_filter2.h"
#include "gpupixel/filter/effect_glitch_filter.h"
#include "gpupixel/filter/effect_inout_filter.h"
#include "gpupixel/filter/effect_mosaic_filter.h"
#include "gpupixel/filter/effect_opendoor_filter.h"
#include "gpupixel/filter/effect_scale_filter.h"
#include "gpupixel/filter/effect_sceen2_filter.h"
#include "gpupixel/filter/effect_sceen3_filter.h"
#include "gpupixel/filter/effect_sceen4_filter.h"
#include "gpupixel/filter/effect_sceen6_filter.h"
#include "gpupixel/filter/effect_sceen9_filter.h"
#include "gpupixel/filter/effect_shake_filter.h"
#include "gpupixel/filter/effect_sharpen_filter.h"
#include "gpupixel/filter/effect_shinewhite_filter.h"
#include "gpupixel/filter/effect_soulout_filter.h"
#include "gpupixel/filter/effect_water_filter.h"
#include "gpupixel/filter/sepia_filter.h"
#include "gpupixel/filter/gama_filter.h"
#include "gpupixel/filter/flipX_filter.h"
#include "gpupixel/filter/highlight_shadow_filter.h"
#include "gpupixel/filter/vignette_filter.h"
#include "gpupixel/filter/lookup_filter.h"
#include "gpupixel/filter/transform_filter.h"
#include "gpupixel/filter/sticker2d_effect.h"
#include "gpupixel/filter/effect_white_filter.h"
// #include "gpupixel/filter/effect_text_filter.h"  // TODO: 待 EffectTextFilter 完善后再启用
#include "gpupixel/filter/effect_sweet_filter.h"
#include "gpupixel/filter/lookup_filter.h"
#include "gpupixel/filter/pass_filter.h"
#include "gpupixel/filter/eyes_shine_filter.h"
#include "gpupixel/filter/eyesface_down_filter.h"
#include "gpupixel/filter/christmas_filter.h"
#include "gpupixel/filter/joker_filter.h"
#include "gpupixel/filter/ya_guang_filter.h"
#include "gpupixel/filter/shensui_filter.h"
#include "gpupixel/filter/iris_filter.h"
#include "gpupixel/filter/touxiang_filter.h"
#include "gpupixel/filter/xuemei_filter.h"
#include "gpupixel/filter/hanxi_filter.h"
#include "gpupixel/filter/style_makeup_filter.h"
#include "gpupixel/filter/blue_girl_filter.h"

namespace gpupixel {

/**
 * GPUPixel Utility Class: Provides resource path management functionality
 */
class GPUPIXEL_API GPUPixel {
 public:
  /**
   * Set resource root directory
   * @param root Root directory path
   */
  static void SetResourcePath(const std::string& path);

  static std::string GetVersion(){ return "1.0.0";};

  static void ReleaseResource();

};

}  // namespace gpupixel

#endif
