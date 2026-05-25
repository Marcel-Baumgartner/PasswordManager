#include <imgui.h>

#include "profile_buttons_ui.h"
#include "appstate.h"
#include "database.h"

// =========================
//	EDIT BUTTON
// =========================
void drawEditButton(AppState& appState)
{
	if (ImGui::Button("Bearbeiten"))
	{
		appState.mode = ViewMode::Edit;
	}
}


// =========================
//	CANCEL BUTTON
// =========================
void drawCancelButton(AppState& appState)
{
	if (ImGui::Button("Abbrechen"))
	{
		appState.mode = ViewMode::View;
	}
}


// =========================
//	SAVE BUTTON
// =========================
void drawSaveProfileButton(AppState& appState, Database& db)
{
	if (ImGui::Button("Speichern"))
	{
		if (appState.profile.name.empty() && appState.profile.surname.empty())
		{
			appState.showNoNamePopup = true;
			return;
		}

		db.saveProfile(appState.profile);
		db.saveEntries(appState.profile);
		db.saveDomains(appState.profile);
		db.saveEmails(appState.profile);

		db.loadAllProfiles(appState.profiles);

		appState.mode = ViewMode::View;
	}
}


// =========================
//	DELETE BUTTON
// =========================
void drawDeleteProfileButton(AppState& appState, Database& db)
{
	if (ImGui::Button("Profil Löschen"))
	{
		ImGui::OpenPopup("Profil Löschen##profile");
	}

	ImGuiViewport* viewport = ImGui::GetMainViewport();

	ImGui::SetNextWindowPos(
		viewport->GetCenter(),
		ImGuiCond_Appearing,
		ImVec2(0.5f, 0.5f)
	);

	if (ImGui::BeginPopupModal("Profil Löschen##profile", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
	{
		ImGui::Text("Profil wirklich löschen?");
		ImGui::Separator();

		if (ImGui::Button("Ja", ImVec2(120, 0)))
		{
			db.deleteEntries(appState.profile.id);
			db.deleteDomains(appState.profile.id);
			db.deleteEmails(appState.profile.id);
			db.deleteProfile(appState.profile.id);

			db.loadAllProfiles(appState.profiles);

			appState.profile = Profile{};
			appState.selectedIndex = -1;
			appState.mode = ViewMode::View;

			ImGui::CloseCurrentPopup();
		}

		ImGui::SameLine();

		if (ImGui::Button("Nein", ImVec2(120, 0)))
		{
			ImGui::CloseCurrentPopup();
		}

		ImGui::EndPopup();
	}
}