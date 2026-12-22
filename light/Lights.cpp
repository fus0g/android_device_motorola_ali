/*
 * SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2019, Harshit Jain (HIDL version); AIDL port for Android 17
 */
#define LOG_TAG "android.hardware.light-service.msm8953"

#include "Lights.h"

#include <android-base/logging.h>

#include <fstream>
#include <functional>
#include <map>
#include <mutex>
#include <string>

namespace aidl::android::hardware::light {

#define LEDS "/sys/class/leds/"
#define LCD_LED LEDS "lcd-backlight/"
#define BRIGHTNESS "brightness"
#define WHITE LEDS "white/"

static std::mutex globalLock;

static void set(const std::string& path, int value) {
    std::ofstream file(path);
    if (!file.is_open()) {
        LOG(ERROR) << "failed to write " << value << " to " << path;
        return;
    }
    file << value;
}

static inline bool isLit(const HwLightState& state) {
    return state.color & 0x00ffffff;
}

static void Backlight(const HwLightState& state) {
    set(LCD_LED BRIGHTNESS, state.color & 0xFF);
}

static inline void Led(const HwLightState& state, int pattern) {
    set(WHITE BRIGHTNESS, isLit(state) ? pattern : 0);
}

static void Notification(const HwLightState& state) { Led(state, 1); }          // fast blink
static void Attention(const HwLightState& state) { Led(state, 2); }             // slow blink
static void ChargingNotification(const HwLightState& state) { Led(state, 3); }  // steady

static const std::map<LightType, std::function<void(const HwLightState&)>> kLights = {
        {LightType::BACKLIGHT, Backlight},
        {LightType::NOTIFICATIONS, Notification},
        {LightType::BATTERY, ChargingNotification},
        {LightType::ATTENTION, Attention},
};

ndk::ScopedAStatus Lights::setLightState(int32_t id, const HwLightState& state) {
    // ids are the LightType values (see getLights)
    auto it = kLights.find(static_cast<LightType>(id));
    if (it == kLights.end()) {
        return ndk::ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
    }
    std::lock_guard<std::mutex> lock(globalLock);
    it->second(state);
    return ndk::ScopedAStatus::ok();
}

ndk::ScopedAStatus Lights::getLights(std::vector<HwLight>* lights) {
    for (const auto& light : kLights) {
        HwLight hwLight;
        hwLight.id = static_cast<int32_t>(light.first);
        hwLight.type = light.first;
        hwLight.ordinal = 0;
        lights->push_back(hwLight);
    }
    return ndk::ScopedAStatus::ok();
}

}  // namespace aidl::android::hardware::light
