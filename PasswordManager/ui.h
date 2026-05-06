#pragma once

#include <SFML/Graphics.hpp>

#include "profile.h"
#include "appview.h"
#include "appstate.h"
#include <vector>

void handleEvents(sf::RenderWindow& window);
void renderUI(AppState& appState);

void drawNewProfile(AppState& appState);
void drawEditor(AppState& appState);
void drawProfileList(AppState& appState);
void drawSingleProfile(AppState& appState);

void drawMenuBar(AppState& appState);
void drawProfileName(AppState& appState);
void drawEntries(AppState& appState	);
void drawAddEntryButton(AppState& appState);
void drawAddProfileButton(AppState& appState);
void drawDeleteProfileButton(AppState& appState);
void drawNoNamePopup(AppState& appState);
void drawDuplicateNamePopup(AppState& appState);
void drawProfileListTable(AppState& appState);
void resetEditor(AppState& appState);
void drawSingleProfileTable(AppState& appState);