#include <sqlite3.h>
#include <string>
#include <vector>

#include "database.h"
#include "profile.h"

using namespace std;

bool Database::open(const string& filename)
{
    if (sqlite3_open(filename.c_str(), &db) != SQLITE_OK)
        return false;

    const char* userSql =
        "CREATE TABLE IF NOT EXISTS users ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "username TEXT UNIQUE,"
        "password_hash TEXT);";

    sqlite3_exec(db, userSql, 0, 0, 0);

    const char* initUserSql =
        "INSERT OR IGNORE INTO users (username, password_hash) "
        "VALUES ('kleinelogowerkstatt', '653e3a45d5de21da31f8dac72a1ed9a8366964301c04bb11d333e1ea825a4b9d');";

    sqlite3_exec(db, initUserSql, 0, 0, 0);

    const char* sql =
        "CREATE TABLE IF NOT EXISTS profiles ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "surname TEXT,"
        "name TEXT,"
		"firm_name TEXT,"
        "start_seo INTEGER,"
        "tech_seo INTEGER,"
        "onpage_seo INTEGER,"
        "maintenance INTEGER,"
        "m_from INTEGER,"
        "m_to INTEGER,"
        "name_provider TEXT,"
        "customer_id_provider TEXT,"
        "username_provider TEXT,"
        "password_provider TEXT,"
        "c_from_provider INTEGER,"
        "c_to_provider INTEGER,"
        "notes TEXT);";

    sqlite3_exec(db, sql, 0, 0, 0);

    const char* entrySql =
        "CREATE TABLE IF NOT EXISTS entries ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "profile_id INTEGER,"
        "platform TEXT,"
        "email TEXT,"
        "username TEXT,"
        "password TEXT,"
        "FOREIGN KEY(profile_id) REFERENCES profiles(id));";

    sqlite3_exec(db, entrySql, 0, 0, 0);

    const char* domainSql =
        "CREATE TABLE IF NOT EXISTS domains ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "profile_id INTEGER,"
        "url TEXT,"
        "ssl INTEGER,"
		"redirect INTEGER,"
        "FOREIGN KEY(profile_id) REFERENCES profiles(id));";

    sqlite3_exec(db, domainSql, 0, 0, 0);

	const char* emailSql =
		"CREATE TABLE IF NOT EXISTS emails ("
		"id INTEGER PRIMARY KEY AUTOINCREMENT,"
		"profile_id INTEGER,"
		"email TEXT,"
		"username TEXT,"
		"password TEXT,"
		"server TEXT,"
		"FOREIGN KEY(profile_id) REFERENCES profiles(id));";

    sqlite3_exec(db, emailSql, 0, 0, 0);

    return true;
}

void Database::close()
{
    if (db)
    {
        sqlite3_close(db);
        db = nullptr;
    }
}
// =========================
// LOGIN
// =========================
bool Database::checkLogin(const string& user, const string& hash)
{
    string sql = "SELECT password_hash FROM users WHERE username = ?;";

    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return false;

    sqlite3_bind_text(stmt, 1, user.c_str(), -1, SQLITE_TRANSIENT);

    bool ok = false;

    if (sqlite3_step(stmt) == SQLITE_ROW)
    {
        std::string dbHash =
            (const char*)sqlite3_column_text(stmt, 0);

        if (dbHash == hash)
            ok = true;
    }

    sqlite3_finalize(stmt);
    return ok;
}

// =========================
// PROFILE
// =========================
bool Database::saveProfile(Profile& p)
{
    sqlite3_stmt* stmt = nullptr;

    // =========================
    // NEW PROFILE
    // =========================
    if (p.id <= 0)
    {
        std::string sql =
            "INSERT INTO profiles "
            "(surname, name, firm_name, start_seo, tech_seo, onpage_seo, maintenance, m_from, m_to, name_provider, customer_id_provider, username_provider, password_provider, c_from_provider, c_to_provider, notes) "
            "VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?);";

        if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
            return false;

        sqlite3_bind_text(stmt, 1, p.surname.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, p.name.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, p.firm_name.c_str(), -1, SQLITE_TRANSIENT);

        sqlite3_bind_int(stmt, 4, p.start_seo);
        sqlite3_bind_int(stmt, 5, p.tech_seo);
        sqlite3_bind_int(stmt, 6, p.onpage_seo);
        sqlite3_bind_int(stmt, 7, p.maintenance);

        sqlite3_bind_int(stmt, 8, p.m_from);
        sqlite3_bind_int(stmt, 9, p.m_to);
        sqlite3_bind_text(stmt, 10, p.name_provider.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 11, p.customer_id_provider.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 12, p.username_provider.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 13, p.password_provider.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 14, p.c_from_provider);
        sqlite3_bind_int(stmt, 15, p.c_to_provider);
		sqlite3_bind_text(stmt, 16, p.notes.c_str(), -1, SQLITE_TRANSIENT);

        if (sqlite3_step(stmt) != SQLITE_DONE)
        {
            sqlite3_finalize(stmt);
            return false;
        }

        p.id = (int)sqlite3_last_insert_rowid(db);

        sqlite3_finalize(stmt);
    }
    else
    {
        // =========================
        // UPDATE EXISTING PROFILE
        // =========================
        std::string sql =
            "UPDATE profiles SET "
            "surname = ?, name = ?, firm_name = ?, start_seo = ?, tech_seo = ?, "
            "onpage_seo = ?, maintenance = ?, m_from = ?, m_to = ?, name_provider = ?, customer_id_provider = ?, username_provider = ?, password_provider = ?, c_from_provider = ?, c_to_provider = ?, notes = ? "
            "WHERE id = ?;";

        if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
            return false;

        sqlite3_bind_text(stmt, 1, p.surname.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 2, p.name.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, p.firm_name.c_str(), -1, SQLITE_TRANSIENT);

        sqlite3_bind_int(stmt, 4, p.start_seo);
        sqlite3_bind_int(stmt, 5, p.tech_seo);
        sqlite3_bind_int(stmt, 6, p.onpage_seo);
        sqlite3_bind_int(stmt, 7, p.maintenance);

        sqlite3_bind_int(stmt, 8, p.m_from);
        sqlite3_bind_int(stmt, 9, p.m_to);

        sqlite3_bind_text(stmt, 10, p.name_provider.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 11, p.customer_id_provider.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 12, p.username_provider.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 13, p.password_provider.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 14, p.c_from_provider);
        sqlite3_bind_int(stmt, 15, p.c_to_provider);
		sqlite3_bind_text(stmt, 16, p.notes.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(stmt, 17, p.id);

        if (sqlite3_step(stmt) != SQLITE_DONE)
        {
            sqlite3_finalize(stmt);
            return false;
        }

        sqlite3_finalize(stmt);
    }

    return true;
}

void Database::loadAllProfiles(vector<Profile>& profiles)
{
    profiles.clear();

    std::string sql = "SELECT * FROM profiles;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return;

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        Profile p;

        p.id = sqlite3_column_int(stmt, 0);

        p.surname = (const char*)sqlite3_column_text(stmt, 1);
        p.name = (const char*)sqlite3_column_text(stmt, 2);
        p.firm_name = (const char*)sqlite3_column_text(stmt, 3);

        p.start_seo = sqlite3_column_int(stmt, 4);
        p.tech_seo = sqlite3_column_int(stmt, 5);
        p.onpage_seo = sqlite3_column_int(stmt, 6);
        p.maintenance = sqlite3_column_int(stmt, 7);

        p.m_from = sqlite3_column_int(stmt, 8);
        p.m_to = sqlite3_column_int(stmt, 9);
        p.name_provider = (const char*)sqlite3_column_text(stmt, 10);
        p.customer_id_provider = (const char*)sqlite3_column_text(stmt, 11);
        p.username_provider = (const char*)sqlite3_column_text(stmt, 12);
        p.password_provider = (const char*)sqlite3_column_text(stmt, 13);
        p.c_from_provider = sqlite3_column_int(stmt, 14);
        p.c_to_provider = sqlite3_column_int(stmt, 15);
		p.notes = (const char*)sqlite3_column_text(stmt, 16);

        profiles.push_back(p);
    }

    sqlite3_finalize(stmt);
}

void Database::deleteProfile(const int& profileId)
{
    std::string sql = "DELETE FROM profiles WHERE id = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_int(stmt, 1, profileId);
        sqlite3_step(stmt);
    }

    sqlite3_finalize(stmt);
}

// =========================
// ENTRIES
// =========================
void Database::saveEntries(const Profile& p)
{
    if (p.id == 0)
        return;

    // DELETE OLD ENTRIES
    std::string deleteSql =
        "DELETE FROM entries WHERE profile_id = ?;";

    sqlite3_stmt* deleteStmt;

    if (sqlite3_prepare_v2(db, deleteSql.c_str(), -1, &deleteStmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_int(deleteStmt, 1, p.id);
        sqlite3_step(deleteStmt);
        sqlite3_finalize(deleteStmt);
    }

    // INSERT NEW ENTRIES
    std::string insertSql =
        "INSERT INTO entries "
        "(profile_id, platform, email, username, password) "
        "VALUES (?, ?, ?, ?, ?);";

    for (const Entry& e : p.entries)
    {
        sqlite3_stmt* stmt;

        if (sqlite3_prepare_v2(db, insertSql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
            continue;

        sqlite3_bind_int(stmt, 1, p.id);

        sqlite3_bind_text(stmt, 2, e.platform.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 3, e.email.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 4, e.username.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(stmt, 5, e.password.c_str(), -1, SQLITE_TRANSIENT);

        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
    }
}

void Database::loadEntries(Profile& p)
{
    p.entries.clear();

    std::string sql =
        "SELECT platform, email, username, password "
        "FROM entries WHERE profile_id = ?;";

    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return;

    sqlite3_bind_int(stmt, 1, p.id);

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        Entry e;

        e.platform = (const char*)sqlite3_column_text(stmt, 0);
        e.email = (const char*)sqlite3_column_text(stmt, 1);
        e.username = (const char*)sqlite3_column_text(stmt, 2);
        e.password = (const char*)sqlite3_column_text(stmt, 3);

        p.entries.push_back(e);
    }

    sqlite3_finalize(stmt);
}

void Database::deleteEntries(const int& profileId)
{
    std::string sql = "DELETE FROM entries WHERE profile_id = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_int(stmt, 1, profileId);
        sqlite3_step(stmt);
    }

    sqlite3_finalize(stmt);
}

// =========================
// DOMAINS
// =========================
void Database::saveDomains(const Profile& p)
{
    if (p.id == 0)
        return;

    // DELETE old domains
    std::string deleteSql =
        "DELETE FROM domains WHERE profile_id = ?;";

    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, deleteSql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_int(stmt, 1, p.id);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
    }

    // INSERT new domains
    std::string insertSql =
        "INSERT INTO domains (profile_id, url, ssl, redirect) VALUES (?, ?, ?, ?);";

    for (const Domain& d : p.domains)
    {
        sqlite3_stmt* ins;

        if (sqlite3_prepare_v2(db, insertSql.c_str(), -1, &ins, nullptr) != SQLITE_OK)
            continue;

        sqlite3_bind_int(ins, 1, p.id);
        sqlite3_bind_text(ins, 2, d.url.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(ins, 3, d.ssl ? 1 : 0);
        sqlite3_bind_int(ins, 4, d.redirect ? 1 : 0);

        sqlite3_step(ins);
        sqlite3_finalize(ins);
    }
}

void Database::loadDomains(Profile& p)
{
    p.domains.clear();

    std::string sql =
        "SELECT url, ssl, redirect FROM domains WHERE profile_id = ?;";

    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return;

    sqlite3_bind_int(stmt, 1, p.id);

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        Domain d;

        d.url = (const char*)sqlite3_column_text(stmt, 0);
        d.ssl = sqlite3_column_int(stmt, 1) != 0;
        d.redirect = sqlite3_column_int(stmt, 2) != 0;

        p.domains.push_back(d);
    }

    sqlite3_finalize(stmt);
}

void Database::deleteDomains(const int& profileId)
{
    std::string sql = "DELETE FROM domains WHERE profile_id = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_int(stmt, 1, profileId);
        sqlite3_step(stmt);
    }

    sqlite3_finalize(stmt);
}

// =========================
// EMAILS
// =========================
void Database::saveEmails(const Profile& p)
{
	if (p.id == 0)
		return;

	// DELETE old emails
	std::string deleteSql =
		"DELETE FROM emails WHERE profile_id = ?;";

	sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, deleteSql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_int(stmt, 1, p.id);
        sqlite3_step(stmt);
        sqlite3_finalize(stmt);
    }

    // INSERT new emails
    std::string insertSql =
        "INSERT INTO emails (profile_id, email, username, password, server) VALUES (?, ?, ?, ?, ?);";

    for (const Email& e : p.emails)
    {
        sqlite3_stmt* ins;

        if (sqlite3_prepare_v2(db, insertSql.c_str(), -1, &ins, nullptr) != SQLITE_OK)
            continue;

        sqlite3_bind_int(ins, 1, p.id);
        sqlite3_bind_text(ins, 2, e.email.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(ins, 3, e.username.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(ins, 4, e.password.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_text(ins, 5, e.server.c_str(), -1, SQLITE_TRANSIENT);

        sqlite3_step(ins);
        sqlite3_finalize(ins);
    }
}

void Database::loadEmails(Profile& p)
{
    p.emails.clear();

    std::string sql =
        "SELECT email, username, password, server FROM emails WHERE profile_id = ?;";

    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
        return;

    sqlite3_bind_int(stmt, 1, p.id);

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        Email e;

        e.email = (const char*)sqlite3_column_text(stmt, 0);
        e.username = (const char*)sqlite3_column_text(stmt, 1);
        e.password = (const char*)sqlite3_column_text(stmt, 2);
        e.server = (const char*)sqlite3_column_text(stmt, 3);

        p.emails.push_back(e);
    }

    sqlite3_finalize(stmt);
}

void Database::deleteEmails(const int& profileId)
{
    std::string sql = "DELETE FROM emails WHERE profile_id = ?;";
    sqlite3_stmt* stmt;

    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) == SQLITE_OK)
    {
        sqlite3_bind_int(stmt, 1, profileId);
        sqlite3_step(stmt);
    }

    sqlite3_finalize(stmt);
}