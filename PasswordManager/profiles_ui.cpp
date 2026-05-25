#include <imgui.h>

#include "profiles_ui.h"
#include "helper.h"
#include "ImGuiDatePicker.hpp"


// =========================
//	PROFILE NAME
// =========================
void drawProfileName(AppState& appState)
{
	ImGui::PushItemWidth(400);
	InputTextString("Vorname", appState.profile.surname);
	InputTextString("Nachname", appState.profile.name);
	InputTextString("Firmenname", appState.profile.firm_name);
	ImGui::PopItemWidth();
}


// =========================
//	PROVIDER
// =========================
void drawProvider(AppState& appState)
{
	ImGui::SetWindowFontScale(1.2f);
	ImGui::Text("Provider");
	ImGui::SetWindowFontScale(1.0f);
	ImGui::Separator();

	ImGui::PushItemWidth(400);
	InputTextString("Name##provider", appState.profile.name_provider);
	InputTextString("Kundennummer##provider", appState.profile.customer_id_provider);
	InputTextString("Benutzername##provider", appState.profile.username_provider);
	InputTextString("Passwort##provider", appState.profile.password_provider);
	ImGui::PopItemWidth();

	if (appState.profile.c_from_provider == 0)
		appState.profile.c_from_provider = appState.defaultDate;

	if (appState.profile.c_to_provider == 0)
		appState.profile.c_to_provider = appState.defaultDate;

	ImGui::AlignTextToFramePadding();
	ImGui::TextUnformatted("Vertrag von");
	ImGui::SameLine();

	tm fromDate = unpackDate(appState.profile.c_from_provider);
	ImGui::SetNextItemWidth(200);
	if (ImGui::DatePicker("##c_from_provider", fromDate, false, 0.0f))
		appState.profile.c_from_provider = packDate(fromDate);

	ImGui::SameLine();
	ImGui::Text("bis");
	ImGui::SameLine();

	tm toDate = unpackDate(appState.profile.c_to_provider);
	ImGui::SetNextItemWidth(200);
	if (ImGui::DatePicker("##c_to_provider", toDate, false, 0.0f))
		appState.profile.c_to_provider = packDate(toDate);
}


// =========================
//	SEO
// =========================
void drawSEO(AppState& appState)
{
	ImGui::SetWindowFontScale(1.2f);
	ImGui::Text("SEO");
	ImGui::SetWindowFontScale(1.0f);
	ImGui::Separator();

	ImGui::Checkbox("Starter SEO", &appState.profile.start_seo);
	ImGui::SameLine();
	ImGui::Checkbox("Technische SEO", &appState.profile.tech_seo);
	ImGui::SameLine();
	ImGui::Checkbox("On-Page SEO", &appState.profile.onpage_seo);

	if (!appState.profile.start_seo && !appState.profile.tech_seo && !appState.profile.onpage_seo)
	{
		appState.profile.maintenance = false;
	}

	if (appState.profile.start_seo || appState.profile.tech_seo || appState.profile.onpage_seo)
	{
		ImGui::Checkbox("Wartung", &appState.profile.maintenance);
	}

	if (!appState.profile.maintenance)
		return;

	ImGui::SameLine();
	ImGui::Text("von");
	ImGui::SameLine();

	if (appState.profile.m_from == 0)
		appState.profile.m_from = appState.defaultDate;

	if (appState.profile.m_to == 0)
		appState.profile.m_to = appState.defaultDate;

	tm fromDate = unpackDate(appState.profile.m_from);

	ImGui::SetNextItemWidth(200);
	if (ImGui::DatePicker("##m_from", fromDate, false, 0.0f))
		appState.profile.m_from = packDate(fromDate);

	ImGui::SameLine();
	ImGui::Text("bis");
	ImGui::SameLine();

	tm toDate = unpackDate(appState.profile.m_to);

	ImGui::SetNextItemWidth(200);
	if (ImGui::DatePicker("##m_to", toDate, false, 0.0f))
		appState.profile.m_to = packDate(toDate);
}


// =========================
//	DOMAINS
// =========================
void drawDomains(AppState& appState)
{
	if (appState.profile.domains.empty())
	{
		appState.profile.domains.push_back(Domain());
	}

	Domain& mainDomain = appState.profile.domains[0];

	ImGui::SetWindowFontScale(1.2f);
	ImGui::Text("Domains");
	ImGui::SetWindowFontScale(1.0f);
	ImGui::Separator();

	ImGui::SetNextItemWidth(400);

	InputTextString("##main", mainDomain.url);

	ImGui::SameLine();

	ImGui::Checkbox("SSL##main", &mainDomain.ssl);

	mainDomain.redirect = true;

	int deleteIndex = -1;

	for (int i = 1; i < (int)appState.profile.domains.size(); i++)
	{
		Domain& d = appState.profile.domains[i];

		ImGui::PushID(i);

		ImGui::SetNextItemWidth(400);

		InputTextString(("##domain" + std::to_string(i)).c_str(), d.url);

		ImGui::SameLine();

		ImGui::Checkbox(("SSL##domain" + std::to_string(i)).c_str(), &d.ssl);

		ImGui::SameLine();

		ImGui::Checkbox(("Umleitung##domain" + std::to_string(i)).c_str(), &d.redirect);

		if (appState.mode == ViewMode::Edit || appState.mode == ViewMode::Create)
		{
			ImGui::SameLine();
			if (ImGui::Button(("-##domain" + std::to_string(i)).c_str()))
			{
				deleteIndex = i;
			}
		}

		ImGui::PopID();
	}

	if (deleteIndex != -1)
	{
		appState.profile.domains.erase(appState.profile.domains.begin() + deleteIndex);
	}

	if (appState.mode == ViewMode::Edit || appState.mode == ViewMode::Create)
	{
		if (ImGui::Button("+##domain"))
		{
			appState.profile.domains.push_back(Domain());
		}
	}
}


// =========================
//	EMAILS
// =========================
void drawEmails(AppState& appState)
{
	int deleteIndex = -1;

	ImGui::SetWindowFontScale(1.2f);
	ImGui::Text("Emails");
	ImGui::SetWindowFontScale(1.0f);
	ImGui::Separator();

	for (int i = 0; i < (int)appState.profile.emails.size(); i++)
	{
		Email& e = appState.profile.emails[i];

		ImGui::PushID(i);

		if (appState.mode == ViewMode::View)
		{
			ImGui::SetNextItemOpen(true, ImGuiCond_Always);
		}

		std::string headerID = "##headeremail" + std::to_string(i);

		const char* label =
			(!e.email.empty())
			? e.email.c_str()
			: "Neue Email";

		bool open = ImGui::CollapsingHeader(headerID.c_str());

		ImGui::SameLine();
		ImGui::TextUnformatted(label);

		if (open)
		{
			ImGui::PushItemWidth(400);
			InputTextString(("Email##email" + std::to_string(i)).c_str(), e.email);
			InputTextString(("Benutzername##email" + std::to_string(i)).c_str(), e.username);
			InputTextString(("Passwort##email" + std::to_string(i)).c_str(), e.password);
			InputTextString(("Eingangs-/Ausgangsserver##email" + std::to_string(i)).c_str(), e.server);
			ImGui::PopItemWidth();

			if (appState.mode == ViewMode::Edit || appState.mode == ViewMode::Create)
			{
				if (ImGui::Button(("Löschen##email" + std::to_string(i)).c_str()))
				{
					deleteIndex = i;
				}
			}
		}

		ImGui::PopID();
	}

	if (deleteIndex != -1)
	{
		appState.profile.emails.erase(appState.profile.emails.begin() + deleteIndex);
	}

	if (appState.mode == ViewMode::Edit || appState.mode == ViewMode::Create)
	{
		if (ImGui::Button("+##email"))
		{
			appState.profile.emails.push_back(Email());
		}
	}
}


// =========================
//	ENTRIES
// =========================
void drawEntries(AppState& appState)
{
	int deleteIndex = -1;

	ImGui::SetWindowFontScale(1.2f);
	ImGui::Text("Einträge");
	ImGui::SetWindowFontScale(1.0f);
	ImGui::Separator();

	for (int i = 0; i < (int)appState.profile.entries.size(); i++)
	{
		Entry& e = appState.profile.entries[i];

		ImGui::PushID(i);

		if (appState.mode == ViewMode::View)
		{
			ImGui::SetNextItemOpen(true, ImGuiCond_Always);
		}

		std::string headerID = "##headerentry" + std::to_string(i);

		const char* label =
			(!e.platform.empty())
			? e.platform.c_str()
			: "Neuer Eintrag";

		bool open = ImGui::CollapsingHeader(headerID.c_str());

		ImGui::SameLine();
		ImGui::TextUnformatted(label);

		if (open)
		{
			ImGui::PushItemWidth(400);
			InputTextString(("Plattform##entry" + std::to_string(i)).c_str(), e.platform);
			InputTextString(("Email##entry" + std::to_string(i)).c_str(), e.email);
			InputTextString(("Benutzername##entry" + std::to_string(i)).c_str(), e.username);
			InputTextString(("Passwort##entry" + std::to_string(i)).c_str(), e.password);
			ImGui::PopItemWidth();

			if (appState.mode == ViewMode::Edit || appState.mode == ViewMode::Create)
			{
				if (ImGui::Button(("Löschen##entry" + std::to_string(i)).c_str()))
				{
					deleteIndex = i;
				}
			}
		}

		ImGui::PopID();
	}

	if (deleteIndex != -1)
	{
		appState.profile.entries.erase(appState.profile.entries.begin() + deleteIndex);
	}

	if (appState.mode == ViewMode::Edit || appState.mode == ViewMode::Create)
	{
		if (ImGui::Button("+##entry"))
		{
			appState.profile.entries.push_back(Entry());
		}
	}
}


// =========================
//	NOTES
// =========================
void drawNotes(AppState& appState)
{
	ImGui::SetWindowFontScale(1.2f);
	ImGui::Text("Bemerkungen");
	ImGui::SetWindowFontScale(1.0f);
	ImGui::Separator();

	InputTextStringMultiline("##notes", appState.profile.notes, ImVec2(600, 300));
}