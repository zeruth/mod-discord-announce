#include "Config.h"
#include "Configuration/Config.h"

#include "Log.h"

bool Config::enabled = false;
std::string Config::webhookID;
std::string Config::webhookToken;

bool Config::announceGuildCreation = false;
bool Config::announcePlayerMaxLevel = false;
bool Config::announceWorldBossDeath = false;

int Config::playerDeath = -1;
int Config::playerLevelUp = -1;

Config* Config::instance()
{
    static Config inst;
    return &inst;
}

void Config::Load()
{
    enabled = sConfigMgr->GetOption<bool>("DiscordAnnounce.Enabled", false);
    webhookID = sConfigMgr->GetOption<std::string>("DiscordAnnounce.WebhookID", "");
    webhookToken = sConfigMgr->GetOption<std::string>("DiscordAnnounce.WebhookToken", "");

    if (webhookID.empty() || webhookToken.empty())
    {
        enabled = false;
        LOG_ERROR("server", "MOD DiscordAnnounce: Missing webhook ID/token.");
    }

    announceGuildCreation     = sConfigMgr->GetOption<bool>("DiscordAnnounce.GuildCreation", false);
    announcePlayerMaxLevel    = sConfigMgr->GetOption<bool>("DiscordAnnounce.PlayerMaxLevel", false);
    announceWorldBossDeath    = sConfigMgr->GetOption<bool>("DiscordAnnounce.WorldBossDeath", false);
    playerDeath               = sConfigMgr->GetOption<int>("DiscordAnnounce.PlayerDeath", -1);
    playerLevelUp             = sConfigMgr->GetOption<int>("DiscordAnnounce.PlayerLevelUp", -1);
}

/*
    This file is part of mod-discord-announce.

    mod-discord-announce is free software: you can redistribute it and/or modify it under the terms
    of the GNU Affero General Public License as published by the Free Software Foundation, either
    version 3 of the License, or any later version.
    mod-weekend-xp is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY;
    without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See
    the GNU Affero General Public License for more details.

    You should have received a copy of the GNU General Public License along with Foobar. If not,
    see <https://www.gnu.org/licenses/>.
*/
