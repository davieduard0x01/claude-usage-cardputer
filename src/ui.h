#pragma once
#include "api.h"
#ifdef MANGO_UI
#include "status.h"
#endif

void uiInit();
// Usage-alert threshold in percent (0 disables). When 5h or 7d usage crosses it,
// the offending bar turns red and the dashboard is framed in red.
void uiSetAlertThreshold(int pct);
void uiBootProgress(int percent, const char* label);
void uiSetupScreen(const char* apName, const char* apPass);
void uiPinScreen(int pos, const int digits[4]);
void uiConnecting(const char* ssid, int attempt = 0);
void uiDashboard(const UsageData& data, unsigned long lastFetchMs, int rssi, int batPct);
// Lightweight in-place update of the clock + reset countdowns (no bars, no full clear)
// so the periodic refresh doesn't flicker. Call when only time has passed, not data.
void uiDashboardClock(const UsageData& data, unsigned long lastFetchMs, int rssi);
void uiError(const char* title, const char* detail = nullptr);
void uiLockout(int attempts, int maxAttempts, int lockoutSec);
#ifdef MANGO_UI
// Latest model health for the dashboard's mascot row; cached until the next call.
void uiSetModelStatus(const ModelStatus& s);
// Latest per-model 7d usage (from /api/oauth/usage) for the detail screen.
void uiSetModelUsage(const ModelUsage& u);
// Brief header spinner shown when a manual refresh (R) starts.
void uiRefreshAnim();
// Detail screen (the 'M' key): exact 5h/7d figures, reset countdowns, per-model
// 7d usage, and a colored per-model health row.
void uiDetailScreen(const UsageData& data);
// Flip the panel 180° (and clear it); caller redraws the current screen.
void uiToggleRotation();
// Close (true) or open (false) the healthy mascots' eyes on the dashboard.
void uiBlinkTick(bool closed);
#endif // MANGO_UI
