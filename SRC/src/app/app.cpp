#include "app.h"

#include "imgui-SFML.h"
#include "imgui.h"

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

int runApp()
{
    sf::RenderWindow window(sf::VideoMode({1280, 720}), "Porownywanie obrazow");
    sf::Clock deltaClock;

    window.setFramerateLimit(60);
    if (!ImGui::SFML::Init(window))
        return 1;

    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {
            ImGui::SFML::ProcessEvent(window, *event);
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        ImGui::SFML::Update(window, deltaClock.restart());

        if (ImGui::BeginMainMenuBar()) {
            if (ImGui::BeginMenu("Plik")) {
                if (ImGui::MenuItem("Wyjscie"))
                    window.close();
                ImGui::EndMenu();
            }
            ImGui::EndMainMenuBar();
        }

        window.clear(sf::Color(40, 40, 40));
        ImGui::SFML::Render(window);
        window.display();
    }

    ImGui::SFML::Shutdown();
    return 0;
}
