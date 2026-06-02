// Copyright (c) 2026 MOD Audio Limited
// SPDX-License-Identifier: MIT

#ifndef DISTRHO_PLUGIN_INFO_H_INCLUDED
#define DISTRHO_PLUGIN_INFO_H_INCLUDED

#define DISTRHO_PLUGIN_BRAND "MOD Audio"
#define DISTRHO_PLUGIN_NAME "Res-O Center Filter"
#define DISTRHO_PLUGIN_URI "urn:mod-audio:res-o-center-filter"

#define DISTRHO_PLUGIN_HAS_UI 0
#define DISTRHO_PLUGIN_IS_RT_SAFE 1
#define DISTRHO_PLUGIN_NUM_INPUTS 1
#define DISTRHO_PLUGIN_NUM_OUTPUTS 1

enum Parameters {
    kFilter = 0,
    kResonance,
    kParameterCount
};

#endif
