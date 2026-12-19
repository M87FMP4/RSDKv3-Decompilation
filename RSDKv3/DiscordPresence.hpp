#ifndef DISCORDPRESENCE_H
#define DISCORDPRESENCE_H

extern char discordClientId[0x100];

void DiscordPresence_Init(const char *clientId);
void DiscordPresence_Update(const char *details, const char *state);
void DiscordPresence_Shutdown();

#endif
