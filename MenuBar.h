
#pragma once
#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>

enum class MenuAction {
    Help,
    About,
    SaveProject,
    LoadProject
};

class MenuBar {
private:
    struct MenuItem {
        sf::RectangleShape shape;
        sf::Text text;
        MenuAction action;
    };

    sf::Font& font;
    sf::View uiView;
    std::vector<MenuItem> items;
    std::vector<MenuItem> fileMenuItems;

    bool fileMenuOpen = false;

public:
    MenuBar(sf::Font& font, unsigned int width, unsigned int height);

    void Draw(sf::RenderWindow& window);

    void HandleResize(unsigned int width, unsigned int height);

    std::optional<MenuAction> HandleClick(
        sf::RenderWindow& window,
        sf::Vector2i pixelPosition
    );

    bool IsFileMenuOpen() const {
        return fileMenuOpen;
    }
};
