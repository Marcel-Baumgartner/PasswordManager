#pragma once

#include "json.hpp"
#include "profile.h"
#include "appstate.h"
#include <vector>

void to_json(nlohmann::json& j, const Entry& e);
void to_json(nlohmann::json& j, const Profile& p);
void from_json(const nlohmann::json& j, Entry& e);
void from_json(const nlohmann::json& j, Profile& p);	
void saveProfile(AppState& appState);
void loadAllProfiles(AppState& appState);