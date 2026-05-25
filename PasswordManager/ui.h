#pragma once

#include <SFML/Graphics.hpp>

#include "profile.h"
#include "appview.h"
#include "appstate.h"
#include "database.h"
#include <vector>

void handleEvents(sf::RenderWindow& window);
void renderUI(AppState& appState, Database& db);

void drawMenuBar(AppState& appState);
void drawLogin(AppState& appState, Database& db);
void drawProfileList(AppState& appState, Database& db);
void drawSaveDeleteButtons(AppState& appState, Database& db);
void drawCurrentProfile(AppState& appState, Database& db);