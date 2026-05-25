#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>
#include <vector>
#include <string>

#include "login_ui.h"
#include "profilelist_ui.h"
#include "profiles_ui.h"
#include "profile_buttons_ui.h"
#include "popups_ui.h"
#include "ui.h"
#include "profile.h"
#include "database.h"
#include "appview.h"
#include "appstate.h"
#include "helper.h"
#include "crypto.h"
#include "ImGuiDatePicker.hpp"

using namespace std;

// =========================
// HANDLE EVENTS
// =========================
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


// =========================
// RENDER UI
// =========================
void renderUI(AppState& appState, Database& db)
{
	ImGui::SetNextWindowPos(ImVec2(0, 0));
	ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);

	ImGuiWindowFlags flags =
		ImGuiWindowFlags_MenuBar |
		ImGuiWindowFlags_NoResize |
		ImGuiWindowFlags_NoMove |
		ImGuiWindowFlags_NoCollapse |
		ImGuiWindowFlags_NoTitleBar;

	ImGui::Begin("Passwort Manager", nullptr, flags);

	// LOGIN
	if (!appState.loggedIn)
	{
		drawLogin(appState, db);
		ImGui::End();
		return;
	}

	drawMenuBar(appState);

	float leftWidth = ImGui::GetIO().DisplaySize.x * 0.3f;

	ImGui::BeginChild("LeftPanel", ImVec2(leftWidth, 0), true);
	drawProfileList(appState, db);
	ImGui::EndChild();

	ImGui::SameLine();

	ImGui::BeginChild("RightPanel", ImVec2(0, 0), true);

	if (appState.mode == ViewMode::Create || appState.mode == ViewMode::Edit)
	{
		drawSaveDeleteButtons(appState, db);
		drawCurrentProfile(appState, db);

		ImGui::EndChild();
		ImGui::End();
		return;
	}

	if (appState.mode == ViewMode::View)
	{
		if (appState.selectedIndex < 0 || appState.selectedIndex >= (int)appState.profiles.size())
		{
			ImGui::Text("Kein Profil ausgewählt");
			ImGui::EndChild();
			ImGui::End();
			return;
		}

		drawEditButton(appState);

		ImGui::BeginDisabled();
		drawCurrentProfile(appState, db);
		ImGui::EndDisabled();

		ImGui::EndChild();
		ImGui::End();
		return;
	}
}


// =========================
//	MENU BAR
// =========================
void drawMenuBar(AppState& appState)
{
	if (ImGui::BeginMenuBar())
	{
		if (ImGui::BeginMenu("Menü"))
		{
			if (ImGui::MenuItem("Neu"))
			{
				appState.mode = ViewMode::Create;
				appState.selectedIndex = -1;
				appState.profile = Profile{};
			}

			ImGui::EndMenu();
		}
		ImGui::EndMenuBar();
	}
}


// =========================
//	PROFILE LIST
// =========================
void drawProfileList(AppState& appState, Database& db)
{
	drawFilter(appState);
	drawProfileListTable(appState, db);
}


// =========================
//	SAVE & DELETE BUTTONS
// =========================
void drawSaveDeleteButtons(AppState& appState, Database& db)
{
	if (appState.mode == ViewMode::Edit || appState.mode == ViewMode::Create)
	{
		drawCancelButton(appState);
		ImGui::SameLine();
		drawSaveProfileButton(appState, db);
	}

	if (appState.mode == ViewMode::Edit)
	{
		ImGui::SameLine();
		drawDeleteProfileButton(appState, db);
	}
}


// =========================
//	CURRENT PROFILE
// =========================
void drawCurrentProfile(AppState& appState, Database& db)
{
	ImGui::Separator();
	drawProfileName(appState);
	ImGui::Separator();
	drawProvider(appState);
	ImGui::Separator();
	drawSEO(appState);
	ImGui::Separator();
	drawDomains(appState);
	ImGui::Separator();
	drawEmails(appState);
	ImGui::Separator();
	drawEntries(appState);
	ImGui::Separator();
	drawNotes(appState);
	drawNoNamePopup(appState);
}