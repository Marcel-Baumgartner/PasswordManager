#include "appstate.h"
#include "ImGuiDatePicker.hpp"

#include <string>
#include <imgui.h>
#include <ctime>
#include <iostream>

using namespace std;

string toLower(string s)
{
    for (char& c : s)
        c = (char)tolower((unsigned char)c);
    return s;
}

std::string getFullName(const Profile& p)
{
    std::string full;

    if (!p.surname.empty())
        full += p.surname;

    if (!p.name.empty())
    {
        if (!full.empty())
            full += " ";

        full += p.name;
    }

    return full;
}

int packDate(const tm& t)
{
    return (t.tm_year + 1900) * 10000 + (t.tm_mon + 1) * 100 + t.tm_mday;
}

tm unpackDate(int value)
{
    tm t{};
    t.tm_year = (value / 10000) - 1900;
    t.tm_mon = ((value / 100) % 100) - 1;
    t.tm_mday = value % 100;
    return t;
}

void initDefaultDate(AppState& appState)
{
    tm t{};
    t.tm_year = 2025 - 1900;
    t.tm_mon = 0;
    t.tm_mday = 1;

    appState.defaultDate = packDate(t);
}

bool InputTextString(const char* label, std::string& str)
{
    char buffer[256] = {};

    if (str.size() < sizeof(buffer))
        memcpy(buffer, str.data(), str.size());
    else
        memcpy(buffer, str.data(), sizeof(buffer) - 1);

    if (ImGui::InputText(label, buffer, sizeof(buffer)))
    {
        str = buffer;
        return true;
    }

    return false;
}

bool InputTextStringMultiline(const char* label, std::string& str, const ImVec2& size = ImVec2(0, 100))
{
    std::vector<char> buffer(str.size() + 1 + 1024);
    memcpy(buffer.data(), str.c_str(), str.size() + 1);

    if (ImGui::InputTextMultiline(label, buffer.data(), buffer.size(), size))
    {
        str = buffer.data();
        return true;
    }

    return false;
}

bool isMaintenanceActive(const Profile& p)
{
    if (!p.maintenance)
        return false;

    time_t now = time(nullptr);

    tm localTime{};
    localtime_s(&localTime, &now);

    int currentDate = packDate(localTime);

    return currentDate >= p.m_from &&
        currentDate <= p.m_to;
}

bool isContractActive(const Profile& p)
{
    if (p.c_from_provider == 0 || p.c_to_provider == 0)
        return false;

    time_t now = time(nullptr);

    tm localTime{};
    localtime_s(&localTime, &now);

    int currentDate = packDate(localTime);

    int from = p.c_from_provider;
    int to = p.c_to_provider;

    if (from > to)
        std::swap(from, to);

    return currentDate >= from && currentDate <= to;
}