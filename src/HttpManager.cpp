#include <queue>

#include "Log.h"

#define CPPHTTPLIB_OPENSSL_SUPPORT
#include "httplib.h"
#include "Config.h"
#include "HttpManager.h"

HttpManager* HttpManager::instance()
{
    static HttpManager inst;
    return &inst;
}

Config sConfig;

void HttpManager::Init(Config* config)
{
    if (sConfig.webhookID.empty() || sConfig.webhookToken.empty())
    {
        LOG_ERROR("server", "DiscordAnnounce: webhook ID or token empty, skipping HTTPManager init");
        return;
    }

    webhookURL = "/api/webhooks/" + sConfig.webhookID + "/" + sConfig.webhookToken;
    webhookID  = sConfig.webhookID;

    LOG_INFO("server", "MOD DiscordAnnounce: Using webhook {}", webhookURL);

    // Start worker
    shouldStop = false;
    worker = std::thread(&HttpManager::ThreadMain, this);
}

void HttpManager::UpdateWebhookValues()
{
    webhookURL = "/api/webhooks/" + sConfig.webhookID + "/" + sConfig.webhookToken;
    webhookID = sConfig.webhookID;
    LOG_INFO("server", "MOD DiscordAnnounce: Using webhook {}", webhookURL);
}

void HttpManager::Shutdown()
{
    {
        std::lock_guard lock(mutex);
        shouldStop = true;
    }
    cv.notify_all();
    if (worker.joinable())
        worker.join();
}

inline std::string EscapeJSON(const std::string& input)
{
    std::string output;
    for (char c : input)
    {
        switch (c)
        {
        case '\"': output += "\\\""; break;
        case '\\': output += "\\\\"; break;
        case '\b': output += "\\b";  break;
        case '\f': output += "\\f";  break;
        case '\n': output += "\\n";  break;
        case '\r': output += "\\r";  break;
        case '\t': output += "\\t";  break;
        default:
            if (c >= 0 && c <= 0x1F)
            {
                char buf[7];
                snprintf(buf, sizeof(buf), "\\u%04x", c);
                output += buf;
            }
            else
            {
                output += c;
            }
        }
    }
    return output;
}

void HttpManager::EnqueueMessage(const std::string& msg)
{
    std::string payload = "{\"content\":\"" + EscapeJSON(msg) + "\"}";
    {
        std::lock_guard<std::mutex> lock(mutex);
        queue.push(payload);
    }
    cv.notify_one();
}

void HttpManager::EnqueueEmbed(const std::string& title, const std::string& description, int color)
{
    std::string payload = "{\"embeds\":[{\"title\":\"" + EscapeJSON(title) +
                          "\",\"description\":\"" + EscapeJSON(description) +
                          "\",\"color\":" + std::to_string(color) + "}]}";
    {
        std::lock_guard<std::mutex> lock(mutex);
        queue.push(payload);
    }
    cv.notify_one();
}

HttpManager::HttpManager() : shouldStop(false) {}

void HttpManager::StartWorker()
{
    try
    {
        worker = std::thread(&HttpManager::ThreadMain, this);
    }
    catch (const std::exception& e)
    {
        LOG_ERROR("server", "DiscordAnnounce: Failed to start worker thread: {}", e.what());
    }
}



void HttpManager::ThreadMain()
{
    httplib::Client client("https://discord.com"); // plain HTTP like before

    while (true)
    {
        std::string msg;

        {
            std::unique_lock lock(mutex);
            cv.wait(lock, [this] { return shouldStop || !queue.empty(); });

            if (shouldStop && queue.empty())
                break;

            if (!queue.empty())
            {
                msg = std::move(queue.front());
                queue.pop();
            }
            else
                continue;
        }

        auto res = client.Post(webhookURL, msg, "application/json");

        if (!res)
        {
            LOG_ERROR("server", "DiscordAnnounce HTTP error: {}", httplib::to_string(res.error()));
        }
        else if (res->status >= 400)
        {
            LOG_ERROR("server", "DiscordAnnounce HTTP status {}: {}, MSG {}", res->status, res->body, msg.c_str());
        }
        else
        {
            LOG_INFO("server", "DiscordAnnounce message sent successfully");
        }
    }
}

void HttpManager::Send(httplib::Client& cli, const std::string& msg) const
{
    std::string payload = msg; // already JSON escaped

    auto res = cli.Post(webhookURL, payload, "application/json");
    if (!res)
    {
        LOG_ERROR("server", "DiscordAnnounce: HTTP error {}, MSG {}", httplib::to_string(res.error()), msg.c_str());
        return;
    }

    if (res->status == 429) // rate limited
    {
        int ms = 1000;
        auto retryAfter = res->get_header_value("Retry-After");
        if (!retryAfter.empty()) ms = std::stoi(retryAfter);
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    }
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
