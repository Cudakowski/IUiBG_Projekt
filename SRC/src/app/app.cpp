#include "app.h"

#include "image.h"
#include "view.h"

#include "ImGuiFileDialog.h"
#include "imgui-SFML.h"
#include "imgui.h"

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

#include <string>

namespace {

const char* kFilterOpen = "Obrazy{.bmp,.png,.jpg,.jpeg}";
const char* kFilterSave = "BMP{.bmp}";

#ifndef SAMPLES_DIR
#define SAMPLES_DIR "."
#endif

sf::FloatRect contentArea(const sf::RenderWindow& window)
{
    const float barH = ImGui::GetFrameHeight();
    const float statusH = ImGui::GetFrameHeight();
    const auto size = window.getSize();
    return sf::FloatRect(
        {0.f, barH},
        {static_cast<float>(size.x),
         static_cast<float>(size.y) - barH - statusH});
}

}

int runApp()
{
    sf::RenderWindow window(sf::VideoMode({1280, 720}), "Porownywanie obrazow");
    sf::Clock deltaClock;

    window.setFramerateLimit(60);
    if (!ImGui::SFML::Init(window))
        return 1;

    Viewport viewport;
    ImageBuffer leftImg;
    ImageBuffer rightImg;
    bool hasLeft = false;
    bool hasRight = false;

    std::string status = "Otworz lewy i prawy obraz z menu Plik.";

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>())
                window.close();
            viewport.handleEvent(event, contentArea(window));
        }

        ImGui::SFML::Update(window, deltaClock.restart());

        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("Plik")) {
                if (ImGui::MenuItem("Otworz lewy...")) {
                    IGFD::FileDialogConfig cfg;
                    cfg.path = SAMPLES_DIR;
                    ImGuiFileDialog::Instance()->OpenDialog(
                        "OpenLeft", "Otworz lewy obraz", kFilterOpen, cfg);
                }
                if (ImGui::MenuItem("Otworz prawy...")) {
                    IGFD::FileDialogConfig cfg;
                    cfg.path = SAMPLES_DIR;
                    ImGuiFileDialog::Instance()->OpenDialog(
                        "OpenRight", "Otworz prawy obraz", kFilterOpen, cfg);
                }
                ImGui::Separator();
                if (ImGui::MenuItem("Zapisz roznice...", nullptr, false, hasLeft && hasRight)) {
                    IGFD::FileDialogConfig cfg;
                    cfg.path = SAMPLES_DIR;
                    cfg.fileName = "roznica.bmp";
                    ImGuiFileDialog::Instance()->OpenDialog(
                        "SaveDiff", "Zapisz obraz roznicowy", kFilterSave, cfg);
                }
                ImGui::Separator();
                if (ImGui::MenuItem("Wyjscie"))
                    window.close();
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        if (ImGuiFileDialog::Instance()->Display("OpenLeft")) {
            if (ImGuiFileDialog::Instance()->IsOk()) {
                const std::string path = ImGuiFileDialog::Instance()->GetFilePathName();
                ImageBuffer buf;
                if (loadImage(path, buf) && viewport.setLeftImage(buf)) {
                    leftImg = std::move(buf);
                    hasLeft = true;
                    status = "Lewy: " + path;
                } else {
                    status = "Nie udalo sie wczytac lewego: " + path;
                }
            }
            ImGuiFileDialog::Instance()->Close();
        }

        if (ImGuiFileDialog::Instance()->Display("OpenRight")) {
            if (ImGuiFileDialog::Instance()->IsOk()) {
                const std::string path = ImGuiFileDialog::Instance()->GetFilePathName();
                ImageBuffer buf;
                if (loadImage(path, buf) && viewport.setRightImage(buf)) {
                    rightImg = std::move(buf);
                    hasRight = true;
                    status = "Prawy: " + path;
                } else {
                    status = "Nie udalo sie wczytac prawego: " + path;
                }
            }
            ImGuiFileDialog::Instance()->Close();
        }

        if (ImGuiFileDialog::Instance()->Display("SaveDiff")) {
            if (ImGuiFileDialog::Instance()->IsOk()) {
                const std::string path = ImGuiFileDialog::Instance()->GetFilePathName();
                ImageBuffer out = diff(leftImg, rightImg);
                if (out.rgba.empty()) {
                    status = "Roznica pusta (rozne rozmiary albo brak danych).";
                } else if (saveBmp(path, out)) {
                    status = "Zapisano roznice: " + path;
                } else {
                    status = "Zapis sie nie udal: " + path;
                }
            }
            ImGuiFileDialog::Instance()->Close();
        }

        const auto area = contentArea(window);
        const auto size = window.getSize();
        const float statusH = ImGui::GetFrameHeight();

        window.clear(sf::Color(40, 40, 40));
        viewport.render(window, area);

        ImGui::SetNextWindowPos(ImVec2(0.f, static_cast<float>(size.y) - statusH));
        ImGui::SetNextWindowSize(ImVec2(static_cast<float>(size.x), statusH));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.f, 4.f));
        if (ImGui::Begin("##status", nullptr,
                         ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                             ImGuiWindowFlags_NoSavedSettings |
                             ImGuiWindowFlags_NoBringToFrontOnFocus)) {
            ImGui::TextUnformatted(status.c_str());
        }
        ImGui::End();
        ImGui::PopStyleVar(2);

        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}
