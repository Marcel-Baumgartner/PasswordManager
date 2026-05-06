#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>
#include <vector>

#include "ui.h"
#include "profile.h"
#include "storage.h"
#include "appview.h"
#include "appstate.h"

using namespace std;

int main()
{
    AppState appState;
    loadAllProfiles(appState);

    sf::RenderWindow window(sf::VideoMode(800, 600), "Passwort Manager");
    window.setFramerateLimit(60);

    ImGui::SFML::Init(window);

    ImGui::GetStyle().ScaleAllSizes(2.0f);

    ImGuiIO& io = ImGui::GetIO();
    io.FontDefault = io.Fonts->AddFontFromFileTTF("fonts/JackInput.ttf", 18.0f);
    ImGui::SFML::UpdateFontTexture();

    sf::Clock deltaClock;

    while (window.isOpen())
    {
        handleEvents(window);

        ImGui::SFML::Update(window, deltaClock.restart());

        // ImGui::ShowDemoWindow();

        renderUI(appState);

        window.clear();
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
}