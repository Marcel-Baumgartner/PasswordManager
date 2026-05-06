#include "json.hpp"
#include <fstream>
#include <string>
#include <vector>
#include <filesystem>

#include "storage.h"
#include "profile.h"
#include "appstate.h"

using json = nlohmann::json;
using namespace std;

void to_json(json& j, const Entry& e)
{
    j = json{
        {"platform", e.platform},
        {"email", e.email},
        {"username", e.username},
        {"password", e.password}
    };
}

void to_json(json& j, const Profile& p)
{
    j = json{
        {"name", p.name},
        {"entries", p.entries}
    };
}

void from_json(const json& j, Entry& e)
{
    string platform = j.value("platform", "");
    string email    = j.value("email",    "");
    string username = j.value("username", "");
    string password = j.value("password", "");

    strncpy_s(e.platform,   sizeof(e.platform), platform.c_str(),   _TRUNCATE);
    strncpy_s(e.email,      sizeof(e.email),    email.c_str(),      _TRUNCATE);
    strncpy_s(e.username,   sizeof(e.username), username.c_str(),   _TRUNCATE);
    strncpy_s(e.password,   sizeof(e.password), password.c_str(),   _TRUNCATE);
}

void from_json(const json& j, Profile& p)
{
    string name = j.value("name", "");

    strncpy_s(p.name, sizeof(p.name), name.c_str(), _TRUNCATE);

    p.entries = j["entries"].get<vector<Entry>>();
}

void saveProfile(AppState& appState)
{
    string filename = string(appState.profile.name) + ".json";

    json j;
    j["name"] = appState.profile.name;
    j["entries"] = appState.profile.entries;

    std::ofstream file("profiles/" + filename);
    file << j.dump(4);
}

void loadAllProfiles(AppState& appState)
{
    appState.profiles.clear();

    string folder = "profiles";

    for (const auto& entry : filesystem::directory_iterator(folder))
    {
        if (entry.path().extension() == ".json")
        {
            ifstream file(entry.path());
            if (!file.is_open()) continue;

            json j;
            file >> j;

            Profile p;

            strncpy_s(p.name, j["name"].get<string>().c_str(), sizeof(p.name));

            p.entries = j["entries"].get<vector<Entry>>();

            appState.profiles.push_back(p);
        }
    }
}