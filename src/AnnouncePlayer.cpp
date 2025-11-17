#include "AnnouncePlayer.h"

#include "DiscordColors.h"
#include "Log.h"

#define sConfig Config::instance()
#define sHTTP HttpManager::instance()

AnnouncePlayer::AnnouncePlayer() : PlayerScript("AnnouncePlayer") { }

    void AnnouncePlayer::OnPlayerLevelChanged(Player* player, uint8 oldLevel)
    {
        if (!sConfig->enabled)
            return;

        uint8 level = player->GetLevel();

        if (sConfig->announcePlayerMaxLevel && player->IsMaxLevel())
        {
            EnqueueEmbed(
                "Maxed Level",
                "{} reached max level",
                DiscordColors::Yellow,
                player->GetName(), level
            );
            return;
        }

        if (sConfig->playerLevelUp != -1 && level >= static_cast<uint8>(sConfig->playerLevelUp))
        {
            EnqueueEmbed(
                "Level Up",
                "{} reached level {}",
                DiscordColors::Yellow,
                player->GetName(), level
            );
        }
    }

    void AnnouncePlayer::OnPlayerKilledByCreature(Creature* killer, Player* killed)
    {
        if (!sConfig->enabled || sConfig->playerDeath == -1)
            return;

        uint8 level = killed->GetLevel();
        if (level >= static_cast<uint8>(sConfig->playerDeath))
        {
            EnqueueEmbed(
                "Player Killed",
                "{} (Level {}) was slain by {} (Level {})",
                DiscordColors::Red,
                killed->GetName(), killed->GetLevel(),
                killer->GetName(), killer->GetLevel()
            );
        }
    }

    void AnnouncePlayer::OnPlayerCreatureKill(Player* player, Creature* boss)
    {
        if (!sConfig->enabled || !sConfig->announceWorldBossDeath)
            return;

        if (boss->GetMap()->IsRaid() && boss->GetLevel() > 80 && boss->IsDungeonBoss())
        {
            EnqueueEmbed(
                "World Boss Kill",
                "{} (Level{}) has killed {} (Level {})",
                DiscordColors::Yellow,
                player->GetName(), player->GetLevel(),
                boss->GetName(), boss->GetLevel()
            );
        }
    }

void AnnouncePlayer::OnPlayerAchievementComplete(Player* player, AchievementEntry const* achievement_entry)
{
    if (!sConfig->enabled)
        return;

    const char* achievementName = achievement_entry->name[0];

    EnqueueEmbed(
        "Achievement",
        "{} has completed '{}' ({})",
        DiscordColors::Yellow,
        player->GetName(),
        achievementName,
        achievement_entry->points
    );
}


template <typename... Args>
void AnnouncePlayer::Enqueue(const char* fmt, Args&&... args)
{
    // Format the message
    std::string message = Acore::StringFormat(fmt, std::forward<Args>(args)...);

    // Log for debugging
    LOG_INFO("server", "MOD DiscordAnnounce: {}", message);

    // Send safely (plain text, escaped for JSON)
    sHTTP->EnqueueMessage(message);
}

template <typename... Args>
void AnnouncePlayer::EnqueueEmbed(const char* title, const char* descFmt, int color, Args&&... args)
{
    // Format the description
    std::string description = Acore::StringFormat(descFmt, std::forward<Args>(args)...);

    // Escape for JSON
    std::string escTitle = title;
    std::string escDesc  = description;

    // Log for debugging
    LOG_INFO("server", "MOD DiscordAnnounce: Embed title='{}' desc='{}' color={:#06X}", escTitle, escDesc, color);

    // Send to HTTPManager
    sHTTP->EnqueueEmbed(escTitle, escDesc, color);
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
