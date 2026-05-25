#pragma once

#include <string>
#include "appstate.h"

std::string toLower(std::string s);
std::string getFullName(const Profile& p);
int packDate(const tm& t);
tm unpackDate(int value);
void initDefaultDate(AppState& appState);
bool InputTextString(const char* label, std::string& str);
bool InputTextStringMultiline(const char* label, std::string& str, const ImVec2& size = ImVec2(0, 100));
bool isMaintenanceActive(const Profile& p);
bool isContractActive(const Profile& p);