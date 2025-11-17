#pragma once
#include "PlayerScript.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "HTTPManager.h"
#include "Config.h"

class AnnouncePlayer : public PlayerScript
{
public:
    AnnouncePlayer();
    void OnPlayerLevelChanged(Player* player, uint8 oldLevel) override;
    void OnPlayerKilledByCreature(Creature* killer, Player* killed) override;
    void OnPlayerCreatureKill(Player* player, Creature* boss) override;
    void OnPlayerAchievementComplete(Player*, AchievementEntry const*) override;
    template <class ... Args>
    void Enqueue(const char* fmt, Args&&... args);
    template <class ... Args>
    void EnqueueEmbed(const char* titleFmt, const char* descFmt, int color, Args&&... args);
};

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
