#include <imgui.h>

#include "appstate.h"
#include "database.h"
#include "crypto.h"


// =========================
//	LOGIN
// =========================
void drawLogin(AppState& appState, Database& db)
{
	ImGuiIO& io = ImGui::GetIO();

	float windowWidth = 350.0f;
	float windowHeight = 220.0f;

	ImVec2 pos(
		(io.DisplaySize.x - windowWidth) * 0.5f,
		(io.DisplaySize.y - windowHeight) * 0.5f
	);

	ImGui::SetCursorPos(pos);

	ImGui::BeginChild("LoginBox", ImVec2(windowWidth, windowHeight), true);

	static char userBuf[128];
	static char passBuf[128];

	strncpy_s(userBuf, sizeof(userBuf), appState.username.c_str(), _TRUNCATE);
	strncpy_s(passBuf, sizeof(passBuf), appState.password.c_str(), _TRUNCATE);

	float inputWidth = 250.0f;
	float centerX = (windowWidth - inputWidth) * 0.5f;

	ImGui::Spacing();
	ImGui::Spacing();

	ImGui::SetCursorPosX(centerX);
	ImGui::SetNextItemWidth(inputWidth);
	ImGui::InputTextWithHint("##username", "Benutzername", userBuf, sizeof(userBuf));
	appState.username = userBuf;

	ImGui::Spacing();

	ImGui::SetCursorPosX(centerX);
	ImGui::SetNextItemWidth(inputWidth);
	ImGui::InputTextWithHint("##password", "Passwort", passBuf, sizeof(passBuf),
		ImGuiInputTextFlags_Password);
	appState.password = passBuf;

	if (appState.loginError)
	{
		ImGui::SetCursorPosX(centerX);
		ImGui::TextColored(ImVec4(1, 0, 0, 1), "Login fehlgeschlagen!");
	}

	ImGui::Spacing();
	ImGui::SetCursorPosX(centerX);

	bool loginPressed = ImGui::Button("Login", ImVec2(inputWidth, 30));

	bool enterPressed =
		ImGui::IsWindowFocused(ImGuiFocusedFlags_RootAndChildWindows) &&
		(ImGui::IsKeyPressed(ImGuiKey_Enter, false) ||
			ImGui::IsKeyPressed(ImGuiKey_KeypadEnter, false));

	if (loginPressed || enterPressed)
	{
		if (db.checkLogin(appState.username, sha256(appState.password)))
		{
			appState.loggedIn = true;
			appState.loginError = false;
		}
		else
		{
			appState.loginError = true;
		}
	}

	ImGui::EndChild();
}