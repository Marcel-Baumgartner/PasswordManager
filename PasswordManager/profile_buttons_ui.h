#pragma once

#include "appstate.h"
#include "database.h"

void drawEditButton(AppState& appState);
void drawCancelButton(AppState& appState);
void drawSaveProfileButton(AppState& appState, Database& db);
void drawDeleteProfileButton(AppState& appState, Database& db);