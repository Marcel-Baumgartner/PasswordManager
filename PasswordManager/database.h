#pragma once

#include <sqlite3.h>
#include <string>

#include "profile.h"

class Database
{
public:
    bool open(const std::string& filename);
    void close();

    bool checkLogin(const std::string& user, const std::string& hash);

    bool saveProfile(Profile& p);
    void loadAllProfiles(std::vector<Profile>& out);
    void deleteProfile(const int& profileId);

    void saveEntries(const Profile& p);
    void loadEntries(Profile& p);
    void deleteEntries(const int& profileId);

    void saveDomains(const Profile& p);
    void loadDomains(Profile& p);
    void deleteDomains(const int& profileId);

	void saveEmails(const Profile& p);
	void loadEmails(Profile& p);
	void deleteEmails(const int& profileId);

private:
    sqlite3* db;
};