#include <imgui.h>

#include "profilelist_ui.h"
#include "appstate.h"
#include "database.h"
#include "helper.h"

// =========================
//	FILTER
// =========================
void drawFilter(AppState& appState)
{
	ImGui::InputText("Suche", appState.search, 128);

	if (ImGui::CollapsingHeader("Filter"))
	{
		const char* filterModesSeo[] = { "-", "Mit", "Ohne" };
		const char* filterModesMaintenance[] = { "-", "Mit", "Ohne" };
		const char* filterModesMaintenanceActive[] = { "-", "Aktiv", "Inaktiv" };
		const char* filterModesContractActive[] = { "-", "Aktiv", "Inaktiv" };

		// SEO 
		ImGui::SetNextItemWidth(80);
		ImGui::Combo("SEO", &appState.filterSeo, filterModesSeo, 3);

		// Maintenance
		if (appState.filterSeo == 0 || appState.filterSeo == 2)
		{
			ImGui::BeginDisabled(true);
			appState.filterMaintenance = 0;
		}

		ImGui::SetNextItemWidth(80);
		ImGui::Combo("Wartung", &appState.filterMaintenance, filterModesMaintenance, 3);

		ImGui::SameLine();

		if (appState.filterSeo == 0 || appState.filterSeo == 2)
		{
			ImGui::EndDisabled();
		}

		// Maintenance Active
		if (appState.filterMaintenance == 0 || appState.filterMaintenance == 2)
		{
			ImGui::BeginDisabled(true);
			appState.filterMaintenanceActive = 0;
		}

		ImGui::SetNextItemWidth(120);
		ImGui::Combo("##MaintenanceActive", &appState.filterMaintenanceActive, filterModesMaintenanceActive, 3);

		if (appState.filterMaintenance == 0 || appState.filterMaintenance == 2)
		{
			ImGui::EndDisabled();
		}

		// Contract Active
		ImGui::SetNextItemWidth(120);
		ImGui::Combo("Provider-Vertrag##ContractActive", &appState.filterContractActive, filterModesContractActive, 3);
	}

	ImGui::Separator();
}


// =========================
//	PROFILE LIST
// =========================
void drawProfileListTable(AppState& appState, Database& db)
{
	if (ImGui::BeginTable("Profiles", 2,
		ImGuiTableFlags_Resizable |
		ImGuiTableFlags_NoSavedSettings |
		ImGuiTableFlags_Borders))
	{
		for (int i = 0; i < (int)appState.profiles.size(); i++)
		{
			const Profile& p = appState.profiles[i];

			const std::string fullName = toLower(p.surname + " " + p.name);
			const std::string query = toLower(appState.search);

			// SEARCH
			if (!query.empty() && fullName.find(query) == std::string::npos)
				continue;

			// SEO
			bool seo = p.start_seo || p.tech_seo || p.onpage_seo;
			if (appState.filterSeo == 1 && !seo) continue;
			if (appState.filterSeo == 2 && seo) continue;

			// MAINTENANCE
			if (appState.filterMaintenance == 1 && !p.maintenance) continue;
			if (appState.filterMaintenance == 2 && p.maintenance) continue;

			// ACTIVE FILTERS
			if (appState.filterMaintenanceActive == 1 && !isMaintenanceActive(p)) continue;
			if (appState.filterMaintenanceActive == 2 && isMaintenanceActive(p)) continue;

			if (appState.filterContractActive == 1 && !isContractActive(p)) continue;
			if (appState.filterContractActive == 2 && isContractActive(p)) continue;

			ImGui::TableNextRow();
			ImGui::TableNextColumn();

			bool selected = (appState.selectedIndex == i);

			if (ImGui::Selectable(getFullName(p).c_str(), selected))
			{
				// select new profile
				appState.selectedIndex = i;

				// load profile
				appState.profile = appState.profiles[i];

				db.loadEntries(appState.profile);
				db.loadDomains(appState.profile);
				db.loadEmails(appState.profile);

				appState.mode = ViewMode::View;
			}

			ImGui::TableNextColumn();
			ImGui::Text("%s", p.customer_id_provider.c_str());
		}

		ImGui::EndTable();
	}
}