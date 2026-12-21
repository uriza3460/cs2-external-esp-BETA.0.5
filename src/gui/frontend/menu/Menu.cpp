#include "Menu.hpp"

#include <cstring>
#include <shellapi.h>

#include "assets/fonts/Icons.h"
#include "config/Current.hpp"
#include "core/engine/cache/Cache.hpp"
#include "core/scripting/Scripting.hpp"
#include "gui/renderer/Renderer.hpp"
#include "gui/renderer/window/Window.hpp"

#pragma comment(lib, "Shell32.lib")

namespace {
	void RenderBhopControls() {
		ImGui::Spacing();
		ImGui::Text("Movement");
		ImGui::Separator();

		if (ImGui::Checkbox("Bhop Macro", &cfg::bhop::menu_enabled) && !cfg::bhop::menu_enabled)
			cfg::bhop::toggle_state = false;

		ImGui::BeginDisabled(!cfg::bhop::menu_enabled);
		{
			const char* modes[] = { "Hold", "Toggle" };
			ImGui::Combo("Bhop Mode", &cfg::bhop::mode, modes, IM_ARRAYSIZE(modes));

			const char* keys[] = { "Mouse 4 (Side 1)", "Mouse 5 (Side 2)", "Space" };
			const int key_codes[] = { 0x05, 0x06, 0x20 }; // VK_XBUTTON1, VK_XBUTTON2, VK_SPACE
			if (cfg::bhop::key_index < 0 || cfg::bhop::key_index >= IM_ARRAYSIZE(keys))
				cfg::bhop::key_index = 0;

			if (ImGui::Combo("Bhop Key", &cfg::bhop::key_index, keys, IM_ARRAYSIZE(keys)))
				cfg::bhop::key = key_codes[cfg::bhop::key_index];

			ImGui::SliderInt("Jump Delay (ms)", &cfg::bhop::delay_ms, 12, 80);

			if (cfg::bhop::status_indicator) {
				if (cfg::bhop::mode == 0) {
					ImGui::TextDisabled("Trigger: %s -> Jump: Space", keys[cfg::bhop::key_index]);
				} else {
					ImGui::TextColored(
						cfg::bhop::toggle_state ? ImVec4(0.2f, 0.9f, 0.3f, 1.f) : ImVec4(0.7f, 0.7f, 0.7f, 1.f),
						cfg::bhop::toggle_state ? "Status: [ON]" : "Status: [OFF]"
					);
				}
			}
		}
		ImGui::EndDisabled();
	}
} // namespace

bool Menu::Init() {
	return GetInstance().InitImpl();
}

void Menu::Render() {
	return GetInstance().RenderImpl();
}

void Menu::RenderStartupHelp() {
	return GetInstance().RenderStartupHelpImpl();
}

ImVec2 Menu::GetPos() {
	return GetInstance().pos;
}

ImVec2 Menu::GetSize() {
	return GetInstance().size;
}

bool Menu::InitImpl() {
	SetupStyles();
	theme::ThemeManager::Get().Init();

	LOGF(INFO, "Successfully initialized menu...");
	return true;
}

void Menu::RenderImpl() {
	if (!isSetup)
		return;

	const ImGuiIO& io = ImGui::GetIO();
	const ImVec2 screen = io.DisplaySize;
	constexpr ImGuiColorEditFlags color_flags =
		ImGuiColorEditFlags_NoInputs | ImGuiColorEditFlags_NoLabel | ImGuiColorEditFlags_None;

#ifdef _DEBUG
	constexpr const char* title = "cs2-external-esp | recode [DEV]";
#else
	constexpr const char* title = "cs2-external-esp | recode";
#endif

	ImGui::SetNextWindowSize(ImVec2(600, 370), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowPos(ImVec2(screen.x * 0.5f - 300.f, screen.y * 0.5f - 150.f), ImGuiCond_FirstUseEver);

	if (ImGui::Begin(title, nullptr, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize)) {
		this->pos = ImGui::GetWindowPos();
		this->size = ImGui::GetWindowSize();

		static int active_tab = 0;

		if (ImGui::BeginChild("##main_split")) {
			const ImVec2 avail = ImGui::GetContentRegionAvail();

			ImGui::BeginChild("##tab_buttons", ImVec2(120, avail.y), true);
			{
				ImGui::PushStyleVar(ImGuiStyleVar_ButtonTextAlign, ImVec2(0.1f, 0.5f));
				for (const auto& tab : tabs) {
					const bool is_active = (active_tab == tab.id);

					if (is_active) {
						const ImGuiStyle& style = ImGui::GetStyle();
						const ImVec4 active_tab_color = style.Colors[ImGuiCol_TabActive];
						ImGui::PushStyleColor(ImGuiCol_Button, active_tab_color);
						ImGui::PushStyleColor(ImGuiCol_ButtonHovered, active_tab_color);
						ImGui::PushStyleColor(ImGuiCol_ButtonActive, active_tab_color);
					}

					if (ImGui::Button((tab.icon + " " + tab.label).c_str(), ImVec2(-1, 28)))
						active_tab = tab.id;

					if (is_active)
						ImGui::PopStyleColor(3);
				}
				ImGui::PopStyleVar(1);

				const float space = ImGui::GetContentRegionAvail().y;
				ImGui::SetCursorPosY(ImGui::GetCursorPos().y + space - 16.f * 3.f);

				ImGui::Dummy(ImVec2(11, 0)); ImGui::SameLine();
				ImGui::TextLinkOpenURL(Icons::DISCORD, "https://discord.gg/pRew8ZDkyp");
				ImGui::SameLine();
				ImGui::Dummy(ImVec2(11, 0)); ImGui::SameLine();
				ImGui::TextLinkOpenURL(Icons::GITHUB, "https://github.com/IMXNOOBX/cs2-external-esp");
				ImGui::Separator();

				ImGui::Checkbox("Enable", &cfg::enabled);
			}
			ImGui::EndChild();

			ImGui::SameLine();

			ImGui::BeginChild("##tab_content", ImVec2(0, avail.y), true);
			{
				if (active_tab == Tab::PLAYER) {
					ImGui::Text("Visuals");
					ImGui::Separator();

					ImGui::BeginGroup();
					{
						ImGui::Checkbox("Box", &cfg::esp::box);
						ImGui::BeginDisabled(!cfg::esp::box);
						{
							ImGui::SameLine();
							ImGui::ColorEdit4("Team box color", cfg::esp::colors::box_team.data(), color_flags);
							ImGui::SameLine();
							ImGui::ColorEdit4("Enemy box color", cfg::esp::colors::box_enemy.data(), color_flags);
						}
						ImGui::EndDisabled();

						ImGui::Checkbox("Skeleton", &cfg::esp::skeleton);
						ImGui::BeginDisabled(!cfg::esp::skeleton);
						{
							ImGui::SameLine();
							ImGui::ColorEdit4("Team skeleton color", cfg::esp::colors::skeleton_team.data(), color_flags);
							ImGui::SameLine();
							ImGui::ColorEdit4("Enemy skeleton color", cfg::esp::colors::skeleton_enemy.data(), color_flags);
						}
						ImGui::EndDisabled();

						ImGui::Checkbox("Head Tracker", &cfg::esp::head_tracker);
						ImGui::BeginDisabled(!cfg::esp::head_tracker);
						{
							ImGui::SameLine();
							ImGui::ColorEdit4("Team head tracker color", cfg::esp::colors::tracker_team.data(), color_flags);
							ImGui::SameLine();
							ImGui::ColorEdit4("Enemy head tracker color", cfg::esp::colors::tracker_enemy.data(), color_flags);
						}
						ImGui::EndDisabled();

						ImGui::Checkbox("Tracers", &cfg::esp::tracers);
						ImGui::BeginDisabled(!cfg::esp::tracers);
						{
							ImGui::SameLine();
							ImGui::ColorEdit4("Team tracer color", cfg::esp::colors::tracer_team.data(), color_flags);
							ImGui::SameLine();
							ImGui::ColorEdit4("Enemy tracer color", cfg::esp::colors::tracer_enemy.data(), color_flags);
						}
						ImGui::EndDisabled();
					}
					ImGui::EndGroup();

					ImGui::SameLine();

					ImGui::BeginGroup();
					{
						ImGui::Checkbox("Health", &cfg::esp::health);
						if (cfg::esp::health)
							ImGui::Checkbox("Health Number", &cfg::esp::health_number);
						ImGui::Checkbox("Armor", &cfg::esp::armor);

						ImGui::Checkbox("Spotted", &cfg::esp::spotted);
						ImGui::SetItemTooltip("ESP will only be visible if the player has been spotted by you");

						ImGui::Checkbox("Show Team", &cfg::esp::team);
					}
					ImGui::EndGroup();

					ImGui::Spacing();
					ImGui::Text("Flags");
					ImGui::Separator();

					ImGui::BeginGroup();
					{
						ImGui::Checkbox("Flashed", &cfg::esp::flags::flashed);
						ImGui::BeginDisabled(!cfg::esp::flags::flashed);
						{
							ImGui::SameLine();
							ImGui::ColorEdit4("Team flashed color", cfg::esp::colors::flags::flashed_team.data(), color_flags);
							ImGui::SameLine();
							ImGui::ColorEdit4("Enemy flashed color", cfg::esp::colors::flags::flashed_enemy.data(), color_flags);
						}
						ImGui::EndDisabled();

						ImGui::Checkbox("Reloading", &cfg::esp::flags::reloading);
						ImGui::BeginDisabled(!cfg::esp::flags::reloading);
						{
							ImGui::SameLine();
							ImGui::ColorEdit4("Team reloading color", cfg::esp::colors::flags::reloading_team.data(), color_flags);
							ImGui::SameLine();
							ImGui::ColorEdit4("Enemy reloading color", cfg::esp::colors::flags::reloading_enemy.data(), color_flags);
						}
						ImGui::EndDisabled();

						ImGui::Checkbox("Defusing", &cfg::esp::flags::defusing);
						ImGui::BeginDisabled(!cfg::esp::flags::defusing);
						{
							ImGui::SameLine();
							ImGui::ColorEdit4("Team defusing color", cfg::esp::colors::flags::defusing_team.data(), color_flags);
							ImGui::SameLine();
							ImGui::ColorEdit4("Enemy defusing color", cfg::esp::colors::flags::defusing_enemy.data(), color_flags);
						}
						ImGui::EndDisabled();

						ImGui::Checkbox("Scoped", &cfg::esp::flags::scoped);
						ImGui::BeginDisabled(!cfg::esp::flags::scoped);
						{
							ImGui::SameLine();
							ImGui::ColorEdit4("Team scoped color", cfg::esp::colors::flags::scoped_team.data(), color_flags);
							ImGui::SameLine();
							ImGui::ColorEdit4("Enemy scoped color", cfg::esp::colors::flags::scoped_enemy.data(), color_flags);
						}
						ImGui::EndDisabled();

						ImGui::Checkbox("Has C4", &cfg::esp::flags::has_c4);
						ImGui::BeginDisabled(!cfg::esp::flags::has_c4);
						{
							ImGui::SameLine();
							ImGui::ColorEdit4("Team C4 color", cfg::esp::colors::flags::c4_team.data(), color_flags);
							ImGui::SameLine();
							ImGui::ColorEdit4("Enemy C4 color", cfg::esp::colors::flags::c4_enemy.data(), color_flags);
						}
						ImGui::EndDisabled();
					}
					ImGui::EndGroup();

					ImGui::SameLine();

					ImGui::BeginGroup();
					{
						ImGui::Checkbox("Name", &cfg::esp::flags::name);
						ImGui::Checkbox("Money", &cfg::esp::flags::money);
						ImGui::Checkbox("Weapon", &cfg::esp::flags::weapon);
						ImGui::Checkbox("Ammo", &cfg::esp::flags::ammo);
						ImGui::Checkbox("Ping", &cfg::esp::flags::ping);
					}
					ImGui::EndGroup();
				}
				else if (active_tab == Tab::WORLD) {
					ImGui::Text("Bomb");
					ImGui::Separator();
					ImGui::Checkbox("Bomb ESP", &cfg::esp::bomb);
					ImGui::SameLine();
					ImGui::ColorEdit4("Bomb color", cfg::esp::bomb_color.data(), color_flags);
					ImGui::Checkbox("Bomb Location", &cfg::world::bomb::location);
					ImGui::Checkbox("Bomb Timer", &cfg::world::bomb::timer);

					ImGui::Spacing();
					ImGui::Text("Spectator list");
					ImGui::Separator();
					ImGui::Checkbox("Enable", &cfg::world::spectators::enabled);
					if (cfg::world::spectators::enabled) {
						ImGui::Checkbox("Detailed", &cfg::world::spectators::detailed);
						ImGui::Checkbox("Only Self", &cfg::world::spectators::self_only);
						ImGui::SetItemTooltip("Only display users spectating you");
					}

					ImGui::Spacing();
					ImGui::Text("Misc");
					ImGui::Separator();
					ImGui::Checkbox("Crosshair", &cfg::world::crosshair::enabled);
					ImGui::Checkbox("Velocity Graph", &cfg::world::velocity::enabled);
#ifdef _DEBUG
					if (cfg::world::velocity::enabled) {
						ImGui::SliderInt("Sample rate", &cfg::world::velocity::sample_rate, 1, 100);
						ImGui::SliderFloat("Sample length", &cfg::world::velocity::sample_length, 1, 20, "%.1f");
					}
#endif

					RenderBhopControls();

					ImGui::Spacing();
					ImGui::Text("Radar");
					ImGui::Separator();
					ImGui::Checkbox("Radar", &cfg::world::radar::enabled);
					ImGui::BeginDisabled(!cfg::world::radar::enabled);
					{
						ImGui::SameLine();
						ImGui::SliderFloat("Range", &cfg::world::radar::range, 100.f, 8000.f, "%.0f u");
						ImGui::Checkbox("Disable Rotation", &cfg::world::radar::no_rotate);
					}
					ImGui::EndDisabled();
				}
				else if (active_tab == Tab::SCRIPTS) {
					ImGui::Text("Scripts");
					ImGui::SameLine();
					ImGui::TextLinkOpenURL("Documentation", "https://github.com/IMXNOOBX/cs2-external-esp/blob/main/SCRIPTING.md");
					ImGui::Separator();

					if (ImGui::Button("Refresh"))
						scripting::Scripting::Get().RefreshScripts();
					ImGui::SetItemTooltip("Rescan the current directory and scripts folder");

					const auto& scripts = scripting::Scripting::Get().GetScripts();
					int loaded_count = 0;
					for (const auto& script : scripts) {
						if (script.loaded)
							++loaded_count;
					}

					ImGui::SameLine();
					ImGui::TextDisabled("%d/%d loaded", loaded_count, static_cast<int>(scripts.size()));
					ImGui::Separator();

					for (const auto& script : scripts) {
						ImGui::PushID(script.path.c_str());

						if (ImGui::TextLink(script.name.c_str())) {
							const auto result = reinterpret_cast<intptr_t>(ShellExecuteA(
								nullptr, "open", script.path.c_str(), nullptr, nullptr, SW_SHOWNORMAL));
							if (result <= 32)
								LOGF(WARNING, "Failed to open {}", script.path);
						}

						ImGui::SameLine();
						if (script.loaded) {
							if (ImGui::SmallButton("Unload"))
								scripting::Scripting::Get().UnloadScript(script.path);
						} else {
							if (ImGui::SmallButton("Load"))
								scripting::Scripting::Get().LoadScript(script.path);
						}

						for (const auto& button : script.buttons) {
							if (ImGui::Button(button.label.c_str(), ImVec2(150.f, 30.f)))
								scripting::Scripting::Get().ExecuteFunction(script.path, button.function);
						}

						ImGui::Separator();
						ImGui::PopID();
					}
				}
				else if (active_tab == Tab::SETTINGS) {
					ImGui::Spacing();
					ImGui::Text("Misc");
					ImGui::Separator();

					if (ImGui::Checkbox("Streamproof", &cfg::settings::streamproof)) {
						Window::SetAffinity(
							Window::hwnd,
							cfg::settings::streamproof ? WindowAffinity::Invisible : WindowAffinity::Disabled
						);
					}

					ImGui::Checkbox("Watermark", &cfg::settings::watermark);

					if (ImGui::Checkbox("VSync", &cfg::settings::vsync))
						Window::vsync = cfg::settings::vsync;

					ImGui::Checkbox("Free CPU", &cfg::settings::free_cpu);
					ImGui::SliderInt("FPS Limit", &cfg::settings::fps_limit, 0, 1000, cfg::settings::fps_limit == 0 ? "Unlimited" : "%d");

#ifdef _DEBUG
					ImGui::Text("Dev");
					ImGui::Separator();
					if (ImGui::Checkbox("Console", &cfg::dev::console) && !cfg::dev::console)
						LogHelper::Free();
					ImGui::SliderInt("Cache Refresh Rate", &cfg::dev::cache_refresh_rate, 0, 100, "%dms");
					ImGui::Checkbox("Force Show Flags", &cfg::dev::force_show_flags);
#endif
				}
			}
			ImGui::EndChild();
		}
		ImGui::EndChild();
	}

	ImGui::End();
}

void Menu::SetupStyles() {
	ImGuiStyle& style = ImGui::GetStyle();
	style.Colors[ImGuiCol_Text] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
	style.Colors[ImGuiCol_TextDisabled] = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
	style.Colors[ImGuiCol_WindowBg] = ImColor(10, 10, 10);
	style.Colors[ImGuiCol_ChildBg] = ImColor(10, 10, 10);
	style.Colors[ImGuiCol_Border] = ImColor(50, 50, 50);
	style.Colors[ImGuiCol_FrameBg] = ImColor(75, 75, 75);
	style.Colors[ImGuiCol_TabActive] = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
	style.FrameBorderSize = 1.0f;
	style.WindowRounding = 12.f;
	style.ChildRounding = 10.f;
	style.FrameRounding = 5.f;
	style.PopupRounding = 5.f;
	style.GrabRounding = 3.f;

	ImGuiIO& io = ImGui::GetIO();
	io.Fonts->Clear();
	io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\arial.ttf", 16.0f);

	ImFontConfig merge_icon_cfg{};
	merge_icon_cfg.FontDataOwnedByAtlas = false;
	merge_icon_cfg.MergeMode = true;
	merge_icon_cfg.GlyphOffset = Vec2_t(0, 3.5f);

	static const ImWchar icon_ranges[] = { 0xE100, 0xE108, 0 };
	io.Fonts->AddFontFromMemoryTTF(icons_font, icons_font_len, 20.f, &merge_icon_cfg, icon_ranges);
}

void Menu::RenderStartupHelpImpl() {
	static bool has_opened_menu = false;
	if (has_opened_menu)
		return;

	ImGuiIO& io = ImGui::GetIO();
	const ImVec2 screen = io.DisplaySize;
	ImDrawList* d = ImGui::GetBackgroundDrawList();

	if (Renderer::IsOpen())
		has_opened_menu = true;

	constexpr const char* help = "To OPEN the menu, Use Insert or Right Shift keys\nTo CLOSE, press the End key";
	const ImVec2 size = ImGui::CalcTextSize(help);
	d->AddText(ImVec2(screen.x * 0.5f - size.x * 0.5f, 80.f), IM_COL32(255, 255, 255, 255), help);
}
