#include "imgui/imgui.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"
#include "imgui/imgui_toggle.h"
#include "menu.h"
#include "funcs.h"

bool showMenu = true;

void RenderImGuiMenu()
{
    if (!showMenu)
        return;

    ImGui::Begin("DivisionJect", nullptr, ImGuiWindowFlags_AlwaysAutoResize);

    static float titleColor[3] = { 0.45f, 0.55f, 0.60f };
    static float backgroundColor[3] = { 0.10f, 0.10f, 0.10f };

    static const char* objectList[] = { "Player", "Enemy", "Weapon", "Item" };
    static int selectedObject = -1;

    if (ImGui::BeginTabBar("TabBar"))
    {
        // ─────────────────────────── Player Tab ───────────────────────────
        if (ImGui::BeginTabItem("Player"))
        {
            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::Button("Godmode", ImVec2(150, 0))) {
                Godmode();
            }
            if (ImGui::Button("Infinite Ammo", ImVec2(150, 0))) {
                InfiniteAmmo();
            }

            ImGui::EndTabItem();
        }

        // ─────────────────────────── World Tab ───────────────────────────
        if (ImGui::BeginTabItem("World"))
        {
            static int timeIndex = 0;
            const char* timeOptions[] = { "Day", "Night" };

            ImGui::Separator();
            ImGui::Spacing();

            if (ImGui::Button("Disable Weather", ImVec2(150, 0))){
                disableWeather();
            }

            ImGui::Combo(":", &timeIndex, timeOptions, IM_ARRAYSIZE(timeOptions));
			ImGui::SameLine();
            if (ImGui::Button("Set Time", ImVec2(90, 0))) {
                changeTime(timeIndex == 0); // 0 = Day, 1 = Night
            }

            ImGui::EndTabItem();
        }

        // ─────────────────────────── Object Browser Tab ───────────────────────────
        if (ImGui::BeginTabItem("Object Browser"))
        {
            ImGui::Separator();
            ImGui::Spacing();

            for (int i = 0; i < IM_ARRAYSIZE(objectList); ++i)
            {
                if (ImGui::Selectable(objectList[i], selectedObject == i)) {
                    selectedObject = i;
                }
            }

            if (selectedObject != -1) {
                ImGui::Text("Selected: %s", objectList[selectedObject]);
            }

            ImGui::EndTabItem();
        }

        // ─────────────────────────── Settings Tab ───────────────────────────
        if (ImGui::BeginTabItem("Settings"))
        {
            ImGui::Separator();
            ImGui::Spacing();

            ImGui::ColorEdit3("Title Color", titleColor);
            ImGui::ColorEdit3("Background Color", backgroundColor);

            ImGui::Spacing();
            if (ImGui::Button("Save Settings", ImVec2(150, 0))) {
                RunSaveSettings();
            }
            ImGui::SameLine();

            ImGui::EndTabItem();
        }

        // ─────────────────────────── Debug Tab ───────────────────────────
        if (ImGui::BeginTabItem("Debug"))
        {
            ImGui::Separator();
            ImGui::Spacing();

			ImGui::Text("Module Base: ", GetModuleBase());
            ImGui::EndTabItem();
        }

        ImGui::EndTabBar();
    }

    ImGui::End();
}