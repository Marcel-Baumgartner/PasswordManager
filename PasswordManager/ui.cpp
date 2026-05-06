#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>
#include <vector>
#include <string>

#include "ui.h"
#include "profile.h"
#include "storage.h"
#include "appview.h"
#include "appstate.h"
#include "helper.h"

using namespace std;

// HANDLE EVENTS
void handleEvents(sf::RenderWindow& window)
{
	sf::Event event;
	while (window.pollEvent(event))
	{
		ImGui::SFML::ProcessEvent(window, event);
		if (event.type == sf::Event::Closed)
			window.close();
	}
}

// RENDER UI
void renderUI(AppState& appState)
{
	ImGui::SetNextWindowPos(ImVec2(0, 0));
	ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);

	ImGuiWindowFlags flags = ImGuiWindowFlags_MenuBar |
		ImGuiWindowFlags_NoResize | 
		ImGuiWindowFlags_NoMove | 
		ImGuiWindowFlags_NoCollapse | 
		ImGuiWindowFlags_NoTitleBar;

	ImGui::Begin("Passwort Manager", nullptr, flags);

	if (appState.currentView == AppView::NewProfile)
	{
		drawNewProfile(appState);
	}
	else if (appState.currentView == AppView::ProfileList)
	{
		drawProfileList(appState);
	}
	else if (appState.currentView == AppView::SingleProfile)
	{
		drawSingleProfile(appState);
	}
	else if (appState.currentView == AppView::Editor)
	{
		drawEditor(appState);
	}

	ImGui::End();
}

void drawNewProfile(AppState& appState)
{
	drawMenuBar(appState);
	drawProfileName(appState);
	ImGui::Separator();
	drawEntries(appState);
	drawAddEntryButton(appState);
	ImGui::Separator();
	ImGui::Spacing();
	drawAddProfileButton(appState);
	ImGui::SameLine();
	drawDeleteProfileButton(appState);
	drawNoNamePopup(appState);
	drawDuplicateNamePopup(appState);
}

void drawEditor(AppState& appState)
{
	drawMenuBar(appState);
	drawProfileName(appState);
	ImGui::Separator();
	drawEntries(appState);
	drawAddEntryButton(appState);
	ImGui::Separator();
	ImGui::Spacing();
	drawAddProfileButton(appState);
	ImGui::SameLine();
	drawDeleteProfileButton(appState);
	drawNoNamePopup(appState);
	drawDuplicateNamePopup(appState);
}

void drawProfileList(AppState& appState)
{
	drawMenuBar(appState);
	drawProfileListTable(appState);
}

void drawSingleProfile(AppState& appState)
{
	drawMenuBar(appState);
	drawSingleProfileTable(appState);
}

void drawMenuBar(AppState& appState)
{
	if (ImGui::BeginMenuBar())
	{
		if (ImGui::BeginMenu("Menü"))
		{
			if (ImGui::MenuItem("Neu"))
			{
				appState.currentView = AppView::NewProfile;
				resetEditor(appState);
			}
			if (ImGui::MenuItem("Liste"))
			{
				appState.currentView = AppView::ProfileList;
			}
			ImGui::EndMenu();
		}
		ImGui::EndMenuBar();
	}
}

void drawProfileName(AppState& appState)
{
	ImGui::InputText("Name", appState.profile.name, IM_ARRAYSIZE(appState.profile.name));
}

void drawEntries(AppState& appState)
{
	for (int i = 0; i < (int)appState.profile.entries.size(); i++)
	{
		Entry& e = appState.profile.entries[i];

		ImGui::PushID(i);

		std::string headerID = "##header" + std::to_string(i);

		const char* label = (e.platform[0] != '\0')
			? e.platform
			: "Neuer Eintrag";

		bool open = ImGui::CollapsingHeader(headerID.c_str());

		ImGui::SameLine();
		ImGui::TextUnformatted(label);

		if (open)
		{
			ImGui::InputText("Plattform", e.platform, IM_ARRAYSIZE(e.platform));
			ImGui::InputText("Email", e.email, IM_ARRAYSIZE(e.email));
			ImGui::InputText("Benutzername", e.username, IM_ARRAYSIZE(e.username));
			ImGui::InputText("Passwort", e.password, IM_ARRAYSIZE(e.password));

			if (ImGui::Button("Löschen"))
			{
				appState.profile.entries.erase(appState.profile.entries.begin() + i);
				ImGui::PopID();
				break;
			}
		}

		ImGui::PopID();
	}
}

void drawAddEntryButton(AppState& appState)
{
	if (ImGui::Button("+"))
	{
		appState.profile.entries.push_back(Entry());
	}
}

void drawAddProfileButton(AppState& appState)
{
	if (ImGui::Button("Speichern"))
	{
		if (appState.profile.name[0] == '\0')
		{
			appState.showNoNamePopup = true;
		}
		else if (profileNameExists(appState) && appState.profile.name != appState.editingProfileName)
		{
			appState.showDuplicateNamePopup = true;
		}
		else
		{
			saveProfile(appState);
			loadAllProfiles(appState);
			appState.editingProfileName = "";
			appState.currentView = AppView::ProfileList;
		}
	}
}

void drawDeleteProfileButton(AppState& appState)
{
	if (ImGui::Button("Löschen"))
	{
		if (appState.currentView == AppView::Editor)
		{
			std::string filename = std::string(appState.profile.name) + ".json";
			std::filesystem::remove("profiles/" + filename);
			loadAllProfiles(appState);
			appState.editingProfileName = "";
			appState.currentView = AppView::ProfileList;
		}
		else if (appState.currentView == AppView::NewProfile)
		{
			appState.currentView = AppView::ProfileList;
		}
	}
}

void drawNoNamePopup(AppState& appState)
{
	if (appState.showNoNamePopup)
	{
		ImGui::OpenPopup("Fehler_NoName");
	}

	if (ImGui::BeginPopupModal("Fehler_NoName", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
	{
		ImGui::Text("Bitte zuerst einen Namen eingeben!");

		float windowWidth = ImGui::GetWindowSize().x;
		float buttonWidth = 50.0f;

		ImGui::SetCursorPosX((windowWidth - buttonWidth) * 0.5f);

		if (ImGui::Button("OK", ImVec2(buttonWidth, 0)))
		{
			appState.showNoNamePopup = false;
			ImGui::CloseCurrentPopup();
		}

		ImGui::EndPopup();
	}
}

void drawDuplicateNamePopup(AppState& appState)
{
	if (appState.showDuplicateNamePopup)
	{
		ImGui::OpenPopup("Fehler_Name");
	}

	if (ImGui::BeginPopupModal("Fehler_Name", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
	{
		ImGui::Text("Ein Profil mit diesem Namen existiert bereits!");

		float windowWidth = ImGui::GetWindowSize().x;
		float buttonWidth = 50.0f;

		ImGui::SetCursorPosX((windowWidth - buttonWidth) * 0.5f);
		
		if (ImGui::Button("OK", ImVec2(buttonWidth, 0)))
		{
			appState.showDuplicateNamePopup = false;
			ImGui::CloseCurrentPopup();
		}
		ImGui::EndPopup();
	}
}

void drawProfileListTable(AppState& appState)
{
	ImGui::InputText("Suche", appState.search, 128);

	if (ImGui::BeginTable("Profiles", 2,
		ImGuiTableFlags_Resizable |
		ImGuiTableFlags_NoSavedSettings |
		ImGuiTableFlags_Borders))
	{
		for (int i = 0; i < (int)appState.profiles.size(); i++)
		{
			const Profile& p = appState.profiles[i];

			const std::string name = toLower(p.name);
			const std::string query = toLower(appState.search);

			if (!query.empty())
			{
				if (name.find(query) == std::string::npos)
					continue;
			}

			ImGui::TableNextRow();
			ImGui::TableNextColumn();

			if (ImGui::Selectable(p.name, appState.selectedIndex == i))
			{
				appState.selectedIndex = i;
				appState.currentView = AppView::SingleProfile;
			}

			ImGui::TableNextColumn();
			ImGui::Text("Kundennummer");
		}

		ImGui::EndTable();
	}
}

void resetEditor(AppState& appState)
{
	appState.profile = Profile{};
}

void drawSingleProfileTable(AppState& appState)
{
	const int index = appState.selectedIndex;

	ImGui::Text(appState.profiles[index].name);
	ImGui::Separator();

	static ImGuiTableFlags flags = ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders;

	for (int i = 0; i < appState.profiles[index].entries.size(); i++)
	{
		string tableId = "Entry" + std::to_string(i);
		if (ImGui::BeginTable(tableId.c_str(), 2, flags))
		{
			ImGui::Spacing();

			ImGui::TableSetupColumn(appState.profiles[index].entries[i].platform, ImGuiTableColumnFlags_WidthFixed);
			ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch);
			ImGui::TableHeadersRow();

			ImGui::TableNextRow();
			ImGui::TableNextColumn();
			ImGui::Text("Benutzername:");
			ImGui::TableNextColumn();
			ImGui::Text(appState.profiles[index].entries[i].username);

			ImGui::TableNextRow();
			ImGui::TableNextColumn();
			ImGui::Text("Email:");
			ImGui::TableNextColumn();
			ImGui::Text(appState.profiles[index].entries[i].email);

			ImGui::TableNextRow();
			ImGui::TableNextColumn();
			ImGui::Text("Passwort:");
			ImGui::TableNextColumn();
			ImGui::Text(appState.profiles[index].entries[i].password);

			ImGui::EndTable();
		}
	}

	ImGui::Separator();
	
	if (ImGui::Button("Bearbeiten"))
	{
		appState.profile = appState.profiles[index];
		appState.editingProfileName = appState.profiles[index].name;
		appState.currentView = AppView::Editor;
	}
}