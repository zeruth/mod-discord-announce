#pragma once
#include "httplib.h"
#include "Config.h"

class HttpManager
{
public:
    void UpdateWebhookValues();
    void Shutdown();
    void Init(Config* config);
    static HttpManager* instance();
    void EnqueueMessage(const std::string& msg);
    void EnqueueEmbed(const std::string& title, const std::string& description, int color);
    HttpManager();
private:
    std::thread worker;
    std::queue<std::string> queue;
    std::mutex mutex;
    std::condition_variable cv;

    std::string webhookID;
    std::string webhookURL;
    bool shouldStop;
    void StartWorker();
    void ThreadMain();
    void Send(httplib::Client& cli, const std::string& msg) const;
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
