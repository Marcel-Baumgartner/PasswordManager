#include <imgui.h>

#include "popups_ui.h"
#include "appstate.h"


// =========================
//	NO NAME POPUP
// =========================
void drawNoNamePopup(AppState& appState)
{
	if (appState.showNoNamePopup)
	{
		ImGui::OpenPopup("Fehler_NoName");
	}

	ImGuiViewport* viewport = ImGui::GetMainViewport();

	ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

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