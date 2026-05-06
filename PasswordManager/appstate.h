#pragma once

#include <vector>
#include <string>
#include "appview.h"
#include "profile.h"

struct AppState {
	AppView currentView = AppView::ProfileList;

	Profile profile;

	std::vector<Profile> profiles;

	char search[128] = "";
	int selectedIndex = -1;

	bool showNoNamePopup = false;
	bool showDuplicateNamePopup = false;

	std::string editingProfileName = "";
};