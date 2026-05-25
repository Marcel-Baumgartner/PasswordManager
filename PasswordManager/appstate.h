#pragma once

#include <vector>
#include <string>
#include "appview.h"
#include "profile.h"

struct AppState {
	ViewMode mode = ViewMode::View;
	
	std::vector<Profile> profiles;
	Profile profile;

	int selectedIndex = -1;
	
	std::string username;
	std::string password;
	bool loggedIn = false;
	bool loginError = false;

	char search[128] = "";
	int filterSeo = 0;
	int filterMaintenance = 0;
	int filterMaintenanceActive = 0;
	int filterContractActive = 0;

	int defaultDate = 0;

	bool showNoNamePopup = false;
};