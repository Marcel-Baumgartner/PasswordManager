#include <imgui.h>
#include <SFML/Graphics.hpp>
#include <imgui-SFML.h>

void applyPinkTheme()
{
    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    ImVec4 pink = ImVec4(0.9f, 0.4f, 0.7f, 1.0f);
    ImVec4 pink_hover = ImVec4(1.0f, 0.5f, 0.8f, 1.0f);
    ImVec4 pink_active = ImVec4(0.8f, 0.3f, 0.6f, 1.0f);

    style.DisabledAlpha = 0.8f;

	colors[ImGuiCol_MenuBarBg] = pink;

    colors[ImGuiCol_Button] = pink;
    colors[ImGuiCol_ButtonHovered] = pink_hover;
    colors[ImGuiCol_ButtonActive] = pink_active;

    colors[ImGuiCol_Header] = pink;
    colors[ImGuiCol_HeaderHovered] = pink_hover;
    colors[ImGuiCol_HeaderActive] = pink_active;

    colors[ImGuiCol_FrameBg] = ImVec4(0.2f, 0.1f, 0.2f, 1.0f);
    colors[ImGuiCol_FrameBgHovered] = pink_hover;
    colors[ImGuiCol_FrameBgActive] = pink_active;

    colors[ImGuiCol_Tab] = pink;
    colors[ImGuiCol_TabHovered] = pink_hover;
    colors[ImGuiCol_TabActive] = pink_active;

    colors[ImGuiCol_PopupBg] = ImVec4(0.15f, 0.08f, 0.15f, 1.0f);

    colors[ImGuiCol_Border] = pink;

    colors[ImGuiCol_TitleBg] = pink_active;
    colors[ImGuiCol_TitleBgActive] = pink;

    colors[ImGuiCol_ModalWindowDimBg] =
        ImVec4(0.0f, 0.0f, 0.0f, 0.45f);
}

void setScale(float scale)
{
	ImGuiStyle& style = ImGui::GetStyle();
	style.ScaleAllSizes(scale);
}

void setFontSize(float size)
{
	ImGuiIO& io = ImGui::GetIO();
	io.FontDefault = io.Fonts->AddFontFromFileTTF("fonts/JackInput.ttf", size);
	ImGui::SFML::UpdateFontTexture();
}