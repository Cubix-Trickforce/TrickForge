#pragma once

struct TFConfig {
    bool enabled = true;
    bool showLoadPopup = true;
    bool hideInLevel = true;
    int rngMode = 0;
    float triggerWeight = 0.5f;
};

inline TFConfig g_tfConfig;
