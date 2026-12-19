
#include "MenuBar.h"
#include <vector>

MenuBar::MenuBar(
    sf::Font& font,
    unsigned int width,
    unsigned int height
) : font(font) {

    // Основные пункты меню
    std::vector<std::pair<sf::String, MenuAction>> menuItems = {
        { sf::String(L"Файл"), MenuAction::SaveProject },
        { sf::String(L"Справка"), MenuAction::Help },
        { sf::String(L"О программе"), MenuAction::About }
    };

    float x = 10.f;

    for (const auto& item : menuItems) {
        MenuItem menuItem{
            sf::RectangleShape(sf::Vector2f(100.f, 30.f)),
            sf::Text(font, item.first, 16),
            item.second
        };

        menuItem.shape.setPosition({ x, 0.f });
        menuItem.shape.setFillColor(sf::Color(210, 210, 210));

        menuItem.text.setPosition({ x + 8.f, 4.f });
        menuItem.text.setFillColor(sf::Color::Black);

        items.push_back(menuItem);

        x += 110.f;
    }

    // Выпадающее меню "Файл"
    std::vector<std::pair<sf::String, MenuAction>> fileItems = {
        { sf::String(L"Сохранить"), MenuAction::SaveProject },
        { sf::String(L"Загрузить"), MenuAction::LoadProject }
    };

    for (size_t i = 0; i < fileItems.size(); i++) {
        MenuItem menuItem{
            sf::RectangleShape(sf::Vector2f(130.f, 30.f)),
            sf::Text(font, fileItems[i].first, 16),
            fileItems[i].second
        };

        menuItem.shape.setPosition({ 10.f, 30.f + i * 30.f });
        menuItem.shape.setFillColor(sf::Color(210, 210, 210));

        menuItem.text.setPosition({ 18.f, 34.f + i * 30.f });
        menuItem.text.setFillColor(sf::Color::Black);

        fileMenuItems.push_back(menuItem);
    }

    HandleResize(width, height);
}

void MenuBar::Draw(sf::RenderWindow& window) {
    window.setView(uiView);

    sf::RectangleShape background({
        static_cast<float>(window.getSize().x),
        30.f
        });

    background.setFillColor(sf::Color(170, 170, 170));
    window.draw(background);

    for (const auto& item : items) {
        window.draw(item.shape);
        window.draw(item.text);
    }

    // Рисуем выпадающее меню
    if (fileMenuOpen) {
        for (const auto& item : fileMenuItems) {
            window.draw(item.shape);
            window.draw(item.text);
        }
    }
}

void MenuBar::HandleResize(unsigned int width, unsigned int height) {
    uiView.setSize({
        static_cast<float>(width),
        static_cast<float>(height)
        });

    uiView.setCenter({
        static_cast<float>(width) / 2.f,
        static_cast<float>(height) / 2.f
        });
}

std::optional<MenuAction> MenuBar::HandleClick(
    sf::RenderWindow& window,
    sf::Vector2i pixelPosition
) {
    sf::Vector2f mousePosition =
        window.mapPixelToCoords(pixelPosition, uiView);

    // Сначала проверяем выпадающее меню
    if (fileMenuOpen) {
        for (const auto& item : fileMenuItems) {
            if (item.shape.getGlobalBounds().contains(mousePosition)) {
                fileMenuOpen = false;
                return item.action;
            }
        }
    }

    // Проверяем основные пункты меню
    for (const auto& item : items) {
        if (item.shape.getGlobalBounds().contains(mousePosition)) {

            // Первый пункт — Файл
            if (item.action == MenuAction::SaveProject) {
                fileMenuOpen = !fileMenuOpen;
                return std::nullopt;
            }

            fileMenuOpen = false;
            return item.action;
        }
    }

    fileMenuOpen = false;
    return std::nullopt;
}
