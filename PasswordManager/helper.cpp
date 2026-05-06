#include <string>
#include "appstate.h"

using namespace std;

string toLower(string s)
{
    for (char& c : s)
        c = (char)tolower((unsigned char)c);
    return s;
}

bool profileNameExists(AppState& appState)
{
	for (const Profile& p : appState.profiles)
	{
		if (strcmp(p.name, appState.profile.name) == 0)
			return true;
	}
	return false;
}