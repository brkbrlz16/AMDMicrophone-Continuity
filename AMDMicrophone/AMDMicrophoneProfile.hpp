//
//  AMDMicrophoneProfile.hpp
//  AMDMicrophone
//
//  Build-time hardware and signal-path profiles.
//
//  Every tunable is wrapped in #ifndef so it can be overridden from the
//  xcodebuild command line (GCC_PREPROCESSOR_DEFINITIONS). Profiles 0 and 1
//  keep exactly their previous values.
//

#ifndef AMDMicrophoneProfile_hpp
#define AMDMicrophoneProfile_hpp

#define AMDMIC_PROFILE_GENERIC 0
#define AMDMIC_PROFILE_RYZEN_5500U_RIGHT_GAIN2 1
#define AMDMIC_PROFILE_RYZEN_5800H_TUNING 2

#ifndef AMDMIC_PROFILE
#define AMDMIC_PROFILE AMDMIC_PROFILE_GENERIC
#endif

#define AMDMIC_SOURCE_AVERAGE 0
#define AMDMIC_SOURCE_LEFT 1
#define AMDMIC_SOURCE_RIGHT 2

#define AMDMIC_STR_(x) #x
#define AMDMIC_STR(x) AMDMIC_STR_(x)

#ifndef AMDMIC_SAMPLE_RATE
#define AMDMIC_SAMPLE_RATE 48000
#endif
#ifndef AMDMIC_PDM_CLOCK_CONTROL
#define AMDMIC_PDM_CLOCK_CONTROL 7
#endif
#ifndef AMDMIC_PDM_DECIMATION_FACTOR
#define AMDMIC_PDM_DECIMATION_FACTOR 2
#endif

#if AMDMIC_PROFILE == AMDMIC_PROFILE_GENERIC

// Compatibility profile: keep the upstream signal path and change only DMA
// continuity/timestamp handling.
#define AMDMIC_PROFILE_NAME "generic-continuity"
#define AMDMIC_DEVICE_NAME "AMD Digital Microphone (Continuity Generic)"
#define AMDMIC_DEVICE_SHORT_NAME "AMDMic Continuity Generic"
#define AMDMIC_SOURCE_MODE AMDMIC_SOURCE_AVERAGE
#define AMDMIC_DEFAULT_VOLUME 100
#define AMDMIC_USE_UPSTREAM_EXPANDER 1
#define AMDMIC_INPUT_SOFTWARE_GAIN 3.0f
#define AMDMIC_STARTUP_FADE_FRAMES (AMDMIC_SAMPLE_RATE / 2)
#ifndef AMDMIC_HARDWARE_GAIN
#define AMDMIC_HARDWARE_GAIN 2
#endif

#elif AMDMIC_PROFILE == AMDMIC_PROFILE_RYZEN_5500U_RIGHT_GAIN2

// Tested profile: AMD Ryzen 5 5500U, Renoir-compatible ACP 1022:15e2 rev 0x01.
#define AMDMIC_PROFILE_NAME "ryzen-5500u-right-gain2"
#define AMDMIC_DEVICE_NAME "AMD Digital Microphone (Ryzen 5500U)"
#define AMDMIC_DEVICE_SHORT_NAME "AMDMic Ryzen 5500U"
#define AMDMIC_SOURCE_MODE AMDMIC_SOURCE_RIGHT
#define AMDMIC_DEFAULT_VOLUME 50
#define AMDMIC_USE_UPSTREAM_EXPANDER 0
#define AMDMIC_INPUT_SOFTWARE_GAIN 2.0f
#define AMDMIC_STARTUP_FADE_FRAMES (AMDMIC_SAMPLE_RATE / 20)
#ifndef AMDMIC_HARDWARE_GAIN
#define AMDMIC_HARDWARE_GAIN 2
#endif

#elif AMDMIC_PROFILE == AMDMIC_PROFILE_RYZEN_5800H_TUNING

// Tuned profile for a Ryzen 7 5800H laptop (Huawei MateBook 16).
// Same signal path as the 5500U profile (high-pass, linear volume, soft
// limiter) but with more gain. Tested defaults: average of both channels,
// hardware gain 3, software gain 10, volume 100, limiter knee 0.70.
// Everything below can still be overridden at build time:
//   AMDMIC_SOURCE_MODE        0 average, 1 left, 2 right
//   AMDMIC_HARDWARE_GAIN      0..3 (2-bit ACP_WOV_GAIN_CONTROL field)
//   AMDMIC_INPUT_SOFTWARE_GAIN  maximum software gain (reached at volume 100)
//   AMDMIC_DEFAULT_VOLUME     0..100 (software gain = volume/100 * max)
//   AMDMIC_SOFT_LIMITER_KNEE  lower = earlier, softer saturation
//   AMDMIC_VARIANT            token appended to the profile name
#ifndef AMDMIC_VARIANT
#define AMDMIC_VARIANT avg_hw3_sw10
#endif
#define AMDMIC_PROFILE_NAME "ryzen-5800h-" AMDMIC_STR(AMDMIC_VARIANT)
#define AMDMIC_DEVICE_NAME "AMD Digital Microphone (Ryzen 7 5800H)"
#define AMDMIC_DEVICE_SHORT_NAME "AMDMic Ryzen 7 5800H"
#ifndef AMDMIC_SOURCE_MODE
#define AMDMIC_SOURCE_MODE AMDMIC_SOURCE_AVERAGE
#endif
#ifndef AMDMIC_HARDWARE_GAIN
#define AMDMIC_HARDWARE_GAIN 3
#endif
#ifndef AMDMIC_DEFAULT_VOLUME
#define AMDMIC_DEFAULT_VOLUME 100
#endif
#define AMDMIC_USE_UPSTREAM_EXPANDER 0
#ifndef AMDMIC_INPUT_SOFTWARE_GAIN
#define AMDMIC_INPUT_SOFTWARE_GAIN 10.0f
#endif
#ifndef AMDMIC_SOFT_LIMITER_KNEE
#define AMDMIC_SOFT_LIMITER_KNEE 0.70f
#endif
#define AMDMIC_STARTUP_FADE_FRAMES (AMDMIC_SAMPLE_RATE / 20)

#else
#error Unsupported AMDMIC_PROFILE
#endif

#ifndef AMDMIC_SOFT_LIMITER_KNEE
#define AMDMIC_SOFT_LIMITER_KNEE 0.82f
#endif

#define AMDMIC_INPUT_EXPANDER_THRESHOLD 0.018f
#define AMDMIC_INPUT_EXPANDER_FLOOR 0.18f
#define AMDMIC_INPUT_EXPANDER_ATTACK 0.05f
#define AMDMIC_INPUT_EXPANDER_RELEASE 0.001f
#ifndef AMDMIC_HIGHPASS_COEFFICIENT
#define AMDMIC_HIGHPASS_COEFFICIENT 0.99f
#endif
#define AMDMIC_SOFT_LIMITER_STRENGTH (1.0f / (1.0f - AMDMIC_SOFT_LIMITER_KNEE))

#endif /* AMDMicrophoneProfile_hpp */
