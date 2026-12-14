#include "app.h"

#include "image.h"
#include "view.h"

#include "ImGuiFileDialog.h"
#include "imgui-SFML.h"
#include "imgui.h"

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

#include <cstdio>
#include <filesystem>
#include <string>

namespace {

const char* kFilterOpen = "Obrazy{.bmp,.png,.jpg,.jpeg}";
const char* kFilterSave = "BMP{.bmp}";

#ifndef SAMPLES_DIR
#define SAMPLES_DIR "."
#endif

std::string defaultDialogPath()
{
    namespace fs = std::filesystem;
    std::error_code ec;
    const fs::path exe = fs::read_symlink("/proc/self/exe", ec);
    if (!ec) {
        const fs::path nextToBin = exe.parent_path() / "samples";
        if (fs::is_directory(nextToBin))
            return nextToBin.string();
    }
    if (fs::is_directory(SAMPLES_DIR))
        return SAMPLES_DIR;
    return ".";
}

float menuBarH()
{
    return ImGui::GetFrameHeight();
}

float statusBarH()
{
    return ImGui::GetFrameHeight();
}

float toolBarH()
{
    return ImGui::GetFrameHeight() * 1.6f;
}

sf::FloatRect contentArea(const sf::RenderWindow& window)
{
    const float top = menuBarH() + toolBarH();
    const float bottom = statusBarH();
    const auto size = window.getSize();
    return sf::FloatRect(
        {0.f, top},
        {static_cast<float>(size.x),
         static_cast<float>(size.y) - top - bottom});
}

std::string sizeHint(const ImageBuffer& left, const ImageBuffer& right,
                     bool hasLeft, bool hasRight)
{
    if (!hasLeft || !hasRight)
        return {};
    if (left.width == right.width && left.height == right.height)
        return {};
    char buf[128];
    std::snprintf(buf, sizeof(buf),
                  "Rozne rozmiary: lewy %dx%d, prawy %dx%d (skala wzgledna).",
                  left.width, left.height, right.width, right.height);
    return buf;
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
    float zoomSlider = 100.f;
    float relativeSlider = 100.f;
    bool showAbout = false;
    const std::string dialogPath = defaultDialogPath();

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>())
                window.close();
            viewport.handleEvent(event, contentArea(window));
        }

        ImGui::SFML::Update(window, deltaClock.restart());

        const bool hasRoi = viewport.getRoiInImagePixels().has_value();
        const auto& vs = viewport.getState();
        const double primaryZoom =
            (vs.relativeBase == RelativeBase::Right) ? vs.zoomR : vs.zoomL;
        zoomSlider = static_cast<float>(primaryZoom * 100.0);
        relativeSlider = vs.relativeScale * 100.f;

        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("Plik")) {
                if (ImGui::MenuItem("Otworz lewy...")) {
                    IGFD::FileDialogConfig cfg;
                    cfg.path = dialogPath;
                    ImGuiFileDialog::Instance()->OpenDialog(
                        "OpenLeft", "Otworz lewy obraz", kFilterOpen, cfg);
                }
                if (ImGui::MenuItem("Otworz prawy...")) {
                    IGFD::FileDialogConfig cfg;
                    cfg.path = dialogPath;
                    ImGuiFileDialog::Instance()->OpenDialog(
                        "OpenRight", "Otworz prawy obraz", kFilterOpen, cfg);
                }
                ImGui::Separator();
                if (ImGui::MenuItem("Zapisz roznice...", nullptr, false, hasLeft && hasRight)) {
                    IGFD::FileDialogConfig cfg;
                    cfg.path = dialogPath;
                    cfg.fileName = "roznica.bmp";
                    ImGuiFileDialog::Instance()->OpenDialog(
                        "SaveDiff", "Zapisz obraz roznicowy", kFilterSave, cfg);
                }
                if (ImGui::MenuItem("Zapisz wycinek (ROI)...", nullptr, false,
                                    hasLeft && hasRight && hasRoi)) {
                    IGFD::FileDialogConfig cfg;
                    cfg.path = dialogPath;
                    cfg.fileName = "wycinek.bmp";
                    ImGuiFileDialog::Instance()->OpenDialog(
                        "SaveRoi", "Zapisz sklejony wycinek", kFilterSave, cfg);
                }
                ImGui::Separator();
                if (ImGui::MenuItem("Wyjscie"))
                    window.close();
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("Widok")) {
                const bool discrete = (vs.mode == ZoomMode::Discrete);
                if (ImGui::MenuItem("Zoom skokowy", nullptr, discrete))
                    viewport.setZoomMode(ZoomMode::Discrete);
                if (ImGui::MenuItem("Zoom plynny", nullptr, !discrete))
                    viewport.setZoomMode(ZoomMode::Continuous);
                ImGui::Separator();
                if (ImGui::MenuItem("Dopasuj skale wzgledna", nullptr, false,
                                    hasLeft && hasRight))
                    viewport.fitRelativeScale();
                if (ImGui::MenuItem("Reset widoku"))
                    viewport.resetView();
                if (ImGui::MenuItem("Wyczysc ROI", nullptr, false, hasRoi))
                    viewport.clearRoi();
                ImGui::EndMenu();
            }
            if (ImGui::BeginMenu("About")) {
                if (ImGui::MenuItem("O programie..."))
                    showAbout = true;
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        if (showAbout) {
            ImGui::OpenPopup("About");
            showAbout = false;
        }
        if (ImGui::BeginPopupModal("About", nullptr,
                                   ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextUnformatted("Projekt nr 17: Porownywanie obrazow");
            ImGui::Separator();
            ImGui::TextUnformatted(
                "Emilia Wojtowicz - ImageCore (SRC/.../image):\n"
                "  wczytanie/zapis, obraz roznicowy, crop+stitch.");
            ImGui::Spacing();
            ImGui::TextUnformatted(
                "Wojciech Osowski - Viewport (SRC/.../view):\n"
                "  split, zoom/pan, skala wzgledna, ROI.");
            ImGui::Spacing();
            ImGui::TextUnformatted(
                "Krzysztof Wiewiora - App (SRC/.../app):\n"
                "  okno, menu, dialogi, CMake, dokumentacja PDF, 17.7z.");
            ImGui::Separator();
            if (ImGui::Button("OK", ImVec2(120.f, 0.f)))
                ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }

        const auto size = window.getSize();
        const float barH = menuBarH();
        const float toolsH = toolBarH();

        ImGui::SetNextWindowPos(ImVec2(0.f, barH));
        ImGui::SetNextWindowSize(ImVec2(static_cast<float>(size.x), toolsH));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.f, 4.f));
        if (ImGui::Begin("##toolbar", nullptr,
                         ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                             ImGuiWindowFlags_NoSavedSettings |
                             ImGuiWindowFlags_NoBringToFrontOnFocus |
                             ImGuiWindowFlags_NoScrollbar)) {
            ImGui::SetNextItemWidth(180.f);
            const float zMin = (vs.mode == ZoomMode::Discrete) ? 25.f : 10.f;
            const float zMax = (vs.mode == ZoomMode::Discrete) ? 800.f : 1600.f;
            if (ImGui::SliderFloat("Zoom %", &zoomSlider, zMin, zMax, "%.0f"))
                viewport.setZoom(static_cast<double>(zoomSlider) / 100.0);

            ImGui::SameLine();
            if (ImGui::Button("-"))
                viewport.zoomOut();
            ImGui::SameLine();
            if (ImGui::Button("+"))
                viewport.zoomIn();

            ImGui::SameLine();
            ImGui::SetNextItemWidth(180.f);
            if (ImGui::SliderFloat("Skala wzgledna %", &relativeSlider, 10.f, 400.f,
                                   "%.0f"))
                viewport.setRelativeScale(relativeSlider / 100.f);

            ImGui::SameLine();
            if (ImGui::Button("Dopasuj") && hasLeft && hasRight)
                viewport.fitRelativeScale();

            ImGui::SameLine();
            ImGui::TextUnformatted("baza:");
            ImGui::SameLine();
            if (ImGui::RadioButton("L", vs.relativeBase == RelativeBase::Left))
                viewport.setRelativeBase(RelativeBase::Left);
            ImGui::SameLine();
            if (ImGui::RadioButton("P", vs.relativeBase == RelativeBase::Right))
                viewport.setRelativeBase(RelativeBase::Right);

            ImGui::SameLine();
            ImGui::Text("tryb: %s",
                        vs.mode == ZoomMode::Discrete ? "skokowy" : "plynny");
        }
        ImGui::End();
        ImGui::PopStyleVar(2);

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
                const auto& st = viewport.getState();
                ImageBuffer out =
                    (st.relativeBase == RelativeBase::Right)
                        ? diff(rightImg, leftImg, st.relativeScale)
                        : diff(leftImg, rightImg, st.relativeScale);
                if (out.rgba.empty()) {
                    status = "Roznica pusta (brak danych).";
                } else if (saveBmp(path, out)) {
                    status = "Zapisano roznice: " + path;
                } else {
                    status = "Zapis sie nie udal: " + path;
                }
            }
            ImGuiFileDialog::Instance()->Close();
        }

        if (ImGuiFileDialog::Instance()->Display("SaveRoi")) {
            if (ImGuiFileDialog::Instance()->IsOk()) {
                const std::string path = ImGuiFileDialog::Instance()->GetFilePathName();
                const auto roi = viewport.getRoiInImagePixels();
                if (!roi) {
                    status = "Brak zaznaczenia ROI.";
                } else {
                    const auto& st = viewport.getState();
                    const bool baseRight = st.relativeBase == RelativeBase::Right;
                    ImageBuffer out = baseRight
                        ? cropStitch(rightImg, leftImg,
                                     roi->position.x, roi->position.y,
                                     roi->size.x, roi->size.y, st.relativeScale)
                        : cropStitch(leftImg, rightImg,
                                     roi->position.x, roi->position.y,
                                     roi->size.x, roi->size.y, st.relativeScale);
                    if (out.rgba.empty()) {
                        status = "Wycinek pusty (ROI poza obrazem albo zly rozmiar).";
                    } else if (saveBmp(path, out)) {
                        status = "Zapisano wycinek: " + path;
                    } else {
                        status = "Zapis wycinka sie nie udal: " + path;
                    }
                }
            }
            ImGuiFileDialog::Instance()->Close();
        }

        const auto area = contentArea(window);
        const float statusH = statusBarH();

        window.clear(sf::Color(40, 40, 40));
        window.resetGLStates();
        viewport.render(window, area);

        ImGui::SetNextWindowPos(ImVec2(0.f, static_cast<float>(size.y) - statusH));
        ImGui::SetNextWindowSize(ImVec2(static_cast<float>(size.x), statusH));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(8.f, 4.f));
        if (ImGui::Begin("##status", nullptr,
                         ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                             ImGuiWindowFlags_NoSavedSettings |
                             ImGuiWindowFlags_NoBringToFrontOnFocus)) {
            const auto hint = sizeHint(leftImg, rightImg, hasLeft, hasRight);
            if (hint.empty()) {
                ImGui::TextUnformatted(status.c_str());
            } else {
                ImGui::Text("%s  |  %s", status.c_str(), hint.c_str());
            }
        }
        ImGui::End();
        ImGui::PopStyleVar(2);

        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}
