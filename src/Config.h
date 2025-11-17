#pragma once
#include <xstring>

struct Config
{
    static bool enabled;
    static std::string webhookID;
    static std::string webhookToken;
    static Config* instance();
    static void Load();


    static bool announceGuildCreation;
    static bool announcePlayerMaxLevel;
    static bool announceWorldBossDeath;
    static int playerLevelUp;
    static int playerDeath;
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
