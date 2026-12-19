
#include "Toolbar.h"

Toolbar::Toolbar(sf::Font& font, unsigned int windowWidth, unsigned int windowHeight)
    : font(font)
{
    std::vector<std::pair<std::string, ToolbarAction>> actions = {
        { "New Class", ToolbarAction::CreateClass },
        { "Rename", ToolbarAction::RenameClass },
        { "+ Attribute", ToolbarAction::AddAttribute },
        { "+ Method", ToolbarAction::AddMethod },
        { "Connection", ToolbarAction::CreateConnection },
        { "Delete", ToolbarAction::DeleteElement }
    };

    float x = 10.f;

    for (const auto& action : actions) {
        Button button{
            sf::RectangleShape(sf::Vector2f(110.f, 35.f)),
            sf::Text(font, action.first, 16),
            action.second
        };

        button.shape.setPosition({ x, 40.f });
        button.shape.setFillColor(sf::Color(220, 220, 220));
        button.shape.setOutlineColor(sf::Color::Black);
        button.shape.setOutlineThickness(1.f);

        button.text.setFillColor(sf::Color::Black);
        button.text.setPosition({ x + 8.f, 46.f });

        buttons.push_back(button);
        x += 120.f;
    }

    HandleResize(windowWidth, windowHeight);
}

void Toolbar::Draw(sf::RenderWindow& window) {
    window.setView(uiView);

    sf::RectangleShape background({
        static_cast<float>(window.getSize().x),
        height
        });

    background.setFillColor(sf::Color(190, 190, 190));
    background.setPosition({ 0.f, 30.f });
    window.draw(background);

    for (const auto& button : buttons) {
        window.draw(button.shape);
        window.draw(button.text);
    }
}

std::optional<ToolbarAction> Toolbar::HandleClick(
    sf::RenderWindow& window,
    sf::Vector2i pixelPosition
) {
    sf::Vector2f mousePosition =
        window.mapPixelToCoords(pixelPosition, uiView);

    for (const auto& button : buttons) {
        if (button.shape.getGlobalBounds().contains(mousePosition)) {
            return button.action;
        }
    }

    return std::nullopt;
}

void Toolbar::HandleResize(unsigned int width, unsigned int windowHeight) {
    uiView.setSize({
        static_cast<float>(width),
        static_cast<float>(windowHeight)
        });

    uiView.setCenter({
        static_cast<float>(width) / 2.f,
        static_cast<float>(windowHeight) / 2.f
        });
}

float Toolbar::GetHeight() const {
    return height;
}
