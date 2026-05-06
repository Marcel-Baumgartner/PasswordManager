#pragma once

#include <vector>

struct Entry {
	char platform[128] = "";
	char username[128] = "";
	char email[128] = "";
	char password[128] = "";
};

struct Profile {
	char name[128] = "";
	std::vector<Entry> entries;
};