#pragma once

#include <vector>
#include <string>
#include <ctime>

struct Domain {
    std::string url;
    bool ssl = false;
	bool redirect = false;
};

struct Email {
    std::string email;
	std::string username;
	std::string password;
    std::string server;
};

struct Entry {
	std::string platform;
	std::string username;
	std::string email;
	std::string password;
};

struct Profile
{
    int id = 0;

    std::string surname;
    std::string name;
    std::string firm_name;

    bool start_seo = false;
    bool tech_seo = false;
    bool onpage_seo = false;
    bool maintenance = false;
    int m_from = 0;
    int m_to = 0;

    std::string name_provider;
    std::string customer_id_provider;
    std::string username_provider;
    std::string password_provider;
    int c_from_provider = 0;
    int c_to_provider = 0;

    std::string notes;

    std::vector<Entry> entries;
    std::vector<Domain> domains;
    std::vector<Email> emails;
};