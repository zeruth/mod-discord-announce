#include "AnnouncePlayer.h"
#include "Config.h"
#include "ScriptMgr.h"
#include "Player.h"
#include "Guild.h"
#include "Chat.h"
#include "StringFormat.h"

#define CPPHTTPLIB_OPENSSL_SUPPORT
#define sConfig Config::instance()
#define sHTTP HttpManager::instance()

class AnnounceGuild;
class AnnounceWorld;
class AnnounceCommand;

void Addmod_discord_announceScripts()
{
    // Load configuration first
    sConfig->Load();

    // Initialize HTTP subsystem
    sHTTP->Init(sConfig);

    // Register all script handlers
    new AnnouncePlayer();
    /*new AnnounceGuild();
    new AnnounceWorld();
    new AnnounceCommand();*/

    LOG_INFO("server", "MOD DiscordAnnounce loaded successfully.");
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
