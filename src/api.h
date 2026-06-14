#pragma once
#include <stdint.h>

struct UsageData {
    float    h5;
    float    d7;
    uint32_t h5ResetEpoch;
    uint32_t d7ResetEpoch;
    bool     ok;
    char     error[64];
};

bool fetchUsage(const char* token, UsageData& out);

// Per-model 7-day usage from GET /api/oauth/usage (utilization is 0–100). Fields are
// best-effort: hasOpus/hasSonnet are false when the API returns null for that model.
struct ModelUsage {
    bool  ok;            // true once a fetch has succeeded
    bool  hasOpus;
    float opus7d;
    bool  hasSonnet;
    float sonnet7d;
    bool  extraEnabled;  // extra (pay-as-you-go) usage turned on
    bool  hasCredits;
    long  usedCredits;
};

bool fetchModelUsage(const char* token, ModelUsage& out);
