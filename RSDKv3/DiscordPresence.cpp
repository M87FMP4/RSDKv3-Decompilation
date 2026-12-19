#include "DiscordPresence.hpp"

#include <discord_rpc.h>

#include <cstdio>
#include <cstring>
#include <ctime>

char discordClientId[0x100] = "";

namespace {
bool initialized = false;
std::time_t sessionStartTimestamp = 0;
char lastDetails[128] = "";
char lastState[128]   = "";
}

void DiscordPresence_Init(const char *clientId)
{
    if (!clientId || !clientId[0])
        return;

    DiscordEventHandlers handlers{};
    Discord_Initialize(clientId, &handlers, 0, nullptr);
    sessionStartTimestamp = std::time(nullptr);
    initialized = true;
}

void DiscordPresence_Update(const char *details, const char *state)
{
    if (!initialized)
        return;

    Discord_RunCallbacks();

    char nextDetails[sizeof(lastDetails)];
    char nextState[sizeof(lastState)];
    std::snprintf(nextDetails, sizeof(nextDetails), "%s", details ? details : "");
    std::snprintf(nextState, sizeof(nextState), "%s", state ? state : "");

    if (std::strcmp(nextDetails, lastDetails) == 0 && std::strcmp(nextState, lastState) == 0)
        return;

    std::snprintf(lastDetails, sizeof(lastDetails), "%s", nextDetails);
    std::snprintf(lastState, sizeof(lastState), "%s", nextState);

    DiscordRichPresence presence{};
    presence.details        = lastDetails;
    presence.state          = lastState;
    presence.startTimestamp = static_cast<int64_t>(sessionStartTimestamp);
    Discord_UpdatePresence(&presence);
}

void DiscordPresence_Shutdown()
{
    if (!initialized)
        return;

    Discord_ClearPresence();
    Discord_Shutdown();
    initialized = false;
}
