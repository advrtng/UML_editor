#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <optional>

enum class ToolbarAction {
    None,
    CreateClass,
    RenameClass,
    AddAttribute,
    AddMethod,
    CreateConnection,
    DeleteElement
};

class Toolbar {
private:
    struct Button {
        sf::RectangleShape shape;
        sf::Text text;
        ToolbarAction action;
    };

    sf::Font& font;
    std::vector<Button> buttons;

    sf::View uiView;
    float height = 55.f;
public:
    Toolbar(sf::Font& font, unsigned int windowWidth, unsigned int windowHeight);

    void Draw(sf::RenderWindow& window);

    std::optional<ToolbarAction> HandleClick(sf::RenderWindow& window,
        sf::Vector2i pixelPosition);

    void HandleResize(unsigned int width, unsigned int height);

    float GetHeight() const;
};