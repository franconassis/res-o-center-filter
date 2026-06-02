// Copyright (c) 2026 MOD Audio Limited
// SPDX-License-Identifier: MIT
//
// Res-O Center Filter: a mono center-flat resonant filter for MOD devices.
// The Filter knob is flat at center, low-pass to the left, high-pass to the right.
// The Resonance knob controls the filter Q.

#include "DistrhoPlugin.hpp"
#include "DistrhoPluginInfo.h"
#include <cmath>

START_NAMESPACE_DISTRHO

class ResOCenterFilterPlugin : public Plugin
{
public:
    ResOCenterFilterPlugin()
        : Plugin(kParameterCount, 0, 0),
          fFilter(0.0f),
          fResonance(0.0f),
          fIc1eq(0.0f),
          fIc2eq(0.0f),
          fCutoffHz(1000.0f),
          fQ(0.70710678f),
          fLastMode(0)
    {
    }

protected:
    const char* getLabel() const override
    {
        return "Res-O Center Filter";
    }

    const char* getDescription() const override
    {
        return "Two-knob mono resonant filter with center-flat sweep. Left is resonant low-pass, right is resonant high-pass.";
    }

    const char* getMaker() const override
    {
        return "MOD Audio";
    }

    const char* getHomePage() const override
    {
        return "https://mod.audio";
    }

    const char* getLicense() const override
    {
        return "MIT";
    }

    uint32_t getVersion() const override
    {
        return d_version(1, 0, 0);
    }

    int64_t getUniqueId() const override
    {
        return d_cconst('R', 'O', 'C', 'F');
    }

    void activate() override
    {
        fIc1eq = 0.0f;
        fIc2eq = 0.0f;
        fCutoffHz = 1000.0f;
        fQ = 0.70710678f;
        fLastMode = 0;
    }

    void initParameter(uint32_t index, Parameter& parameter) override
    {
        switch (index)
        {
        case kFilter:
            parameter.hints = kParameterIsAutomatable;
            parameter.name = "Filter";
            parameter.symbol = "filter";
            parameter.ranges.def = 0.0f;
            parameter.ranges.min = -1.0f;
            parameter.ranges.max = 1.0f;
            break;

        case kResonance:
            parameter.hints = kParameterIsAutomatable;
            parameter.name = "Resonance";
            parameter.symbol = "resonance";
            parameter.ranges.def = 0.0f;
            parameter.ranges.min = 0.0f;
            parameter.ranges.max = 1.0f;
            break;

        default:
            break;
        }
    }

    float getParameterValue(uint32_t index) const override
    {
        switch (index)
        {
        case kFilter:
            return fFilter;
        case kResonance:
            return fResonance;
        default:
            return 0.0f;
        }
    }

    void setParameterValue(uint32_t index, float value) override
    {
        switch (index)
        {
        case kFilter:
            fFilter = clamp(value, -1.0f, 1.0f);
            break;
        case kResonance:
            fResonance = clamp(value, 0.0f, 1.0f);
            break;
        default:
            break;
        }
    }

    void run(const float** inputs, float** outputs, uint32_t frames) override
    {
        const float* const in = inputs[0];
        float* const out = outputs[0];

        const float sweep = clamp(fFilter, -1.0f, 1.0f);
        const float deadband = 0.02f;

        int mode = 0;
        float targetCutoffHz = fCutoffHz;

        if (sweep < -deadband)
        {
            mode = -1;
            const float amount = (-sweep - deadband) / (1.0f - deadband);
            targetCutoffHz = logMap(amount, 18000.0f, 50.0f);
        }
        else if (sweep > deadband)
        {
            mode = 1;
            const float amount = (sweep - deadband) / (1.0f - deadband);
            targetCutoffHz = logMap(amount, 20.0f, 8000.0f);
        }

        const float targetQ = resonanceToQ(fResonance);

        if (fLastMode == 0 && mode != 0)
        {
            fCutoffHz = targetCutoffHz;
            fQ = targetQ;
        }

        float cutoffHz = fCutoffHz;
        float q = fQ;
        const float cutoffStep = frames > 0 ? (targetCutoffHz - cutoffHz) / static_cast<float>(frames) : 0.0f;
        const float qStep = frames > 0 ? (targetQ - q) / static_cast<float>(frames) : 0.0f;

        for (uint32_t i = 0; i < frames; ++i)
        {
            const float x = in[i];

            if (mode == 0)
            {
                out[i] = x;
                fIc1eq *= 0.995f;
                fIc2eq *= 0.995f;
                continue;
            }

            cutoffHz += cutoffStep;
            q += qStep;

            float low = 0.0f;
            float high = 0.0f;
            processSvf(x, cutoffHz, q, low, high);

            out[i] = (mode < 0) ? low : high;
        }

        fCutoffHz = targetCutoffHz;
        fQ = targetQ;
        fLastMode = mode;
    }

private:
    static float clamp(float value, float minValue, float maxValue)
    {
        if (value < minValue)
            return minValue;
        if (value > maxValue)
            return maxValue;
        return value;
    }

    static float logMap(float amount, float startHz, float endHz)
    {
        const float a = clamp(amount, 0.0f, 1.0f);
        return startHz * std::pow(endHz / startHz, a);
    }

    static float resonanceToQ(float resonance)
    {
        const float r = clamp(resonance, 0.0f, 1.0f);
        const float curved = r * r;
        return 0.70710678f + curved * (8.0f - 0.70710678f);
    }

    void processSvf(float input, float cutoffHz, float q, float& low, float& high)
    {
        const float sampleRate = static_cast<float>(getSampleRate());
        const float safeRate = sampleRate > 1.0f ? sampleRate : 48000.0f;
        const float safeCutoff = clamp(cutoffHz, 5.0f, safeRate * 0.45f);
        const float safeQ = clamp(q, 0.5f, 8.0f);
        const float pi = 3.14159265358979323846f;

        const float g = std::tan((pi * safeCutoff) / safeRate);
        const float r = 1.0f / (2.0f * safeQ);
        const float h = 1.0f / (1.0f + 2.0f * r * g + g * g);

        high = (input - (2.0f * r + g) * fIc1eq - fIc2eq) * h;
        const float band = g * high + fIc1eq;
        low = g * band + fIc2eq;

        fIc1eq = 2.0f * band - fIc1eq;
        fIc2eq = 2.0f * low - fIc2eq;
    }

    float fFilter;
    float fResonance;
    float fIc1eq;
    float fIc2eq;
    float fCutoffHz;
    float fQ;
    int fLastMode;

    DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ResOCenterFilterPlugin)
};

Plugin* createPlugin()
{
    return new ResOCenterFilterPlugin();
}

END_NAMESPACE_DISTRHO
