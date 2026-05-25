#include <SFML/Graphics.hpp>
#include <imgui.h>
#include <imgui-SFML.h>
#include <sqlite3.h>
#include <vector>

#include "ui.h"
#include "profile.h"
#include "appview.h"
#include "appstate.h"
#include "design.h"
#include "database.h"
#include "helper.h"

using namespace std;

int main()
{
    AppState appState;
    Database db;

    initDefaultDate(appState);

    db.open("profiles.db");
    db.loadAllProfiles(appState.profiles);

    sf::RenderWindow window(sf::VideoMode(1280, 720), "Passwort Manager");
    window.setFramerateLimit(60);

    ImGui::SFML::Init(window);

    ImGui::CreateContext();
	applyPinkTheme();
	setScale(2.0f);
    setFontSize(18.0f);

    sf::Clock deltaClock;

    while (window.isOpen())
    {
        handleEvents(window);

        ImGui::SFML::Update(window, deltaClock.restart());

        renderUI(appState, db);

        window.clear();
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
}