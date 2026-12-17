#include "ClassBox.h"
#include "DrawingField.h"
#include "Connection.h"
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>


std::optional<std::string> ShowInputDialog(
    sf::Font& font,
    const std::string& title
) {
    sf::RenderWindow dialog(
        sf::VideoMode({ 450u, 160u }),
        "UML Editor - Input"
    );

    dialog.setFramerateLimit(60);

    sf::Text titleText(font, title, 20);
    titleText.setFillColor(sf::Color::Black);
    titleText.setPosition({ 20.f, 15.f });

    sf::RectangleShape inputBox({ 410.f, 40.f });
    inputBox.setPosition({ 20.f, 55.f });
    inputBox.setFillColor(sf::Color::White);
    inputBox.setOutlineColor(sf::Color::Black);
    inputBox.setOutlineThickness(1.f);

    sf::Text inputText(font, "", 18);
    inputText.setFillColor(sf::Color::Black);
    inputText.setPosition({ 28.f, 62.f });

    sf::Text hintText(font, "Enter - OK    Escape - Cancel", 14);
    hintText.setFillColor(sf::Color(100, 100, 100));
    hintText.setPosition({ 20.f, 115.f });

    sf::String input;

    while (dialog.isOpen()) {
        while (const auto event = dialog.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {
                dialog.close();
                return std::nullopt;
            }

            // Ввод текста
            if (const auto* textEntered =
                event->getIf<sf::Event::TextEntered>()) {

                if (textEntered->unicode >= 32) {
                    input += textEntered->unicode;
                    inputText.setString(input);
                }
            }

            // Обработка клавиш
            if (const auto* keyPressed =
                event->getIf<sf::Event::KeyPressed>()) {

                if (keyPressed->code == sf::Keyboard::Key::Backspace) {
                    if (!input.isEmpty()) {
                        input.erase(input.getSize() - 1);
                        inputText.setString(input);
                    }
                }

                if (keyPressed->code == sf::Keyboard::Key::Enter) {
                    std::string result(input.toAnsiString());
                    dialog.close();

                    if (result.empty())
                        return std::nullopt;

                    return result;
                }

                if (keyPressed->code == sf::Keyboard::Key::Escape) {
                    dialog.close();
                    return std::nullopt;
                }
            }
        }

        dialog.clear(sf::Color(230, 230, 230));
        dialog.draw(titleText);
        dialog.draw(inputBox);
        dialog.draw(inputText);
        dialog.draw(hintText);
        dialog.display();
    }

    return std::nullopt;
}

void HandleMouseEvents(
    const sf::Event& event,
    sf::RenderWindow& window,
    DrawingField& field,
    GraphicElement*& selectedElement,
    sf::Vector2f& dragOffset,
    bool& connectionMode,
    GraphicElement*& connectionStart,
    ConnectionType& selectedConnectionType
) {
    // Нажатие мыши
    if (const auto* mousePressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (mousePressed->button == sf::Mouse::Button::Left) {

            sf::Vector2f mousePos =
                window.mapPixelToCoords(mousePressed->position);

            // Если включён режим создания связи
            if (connectionMode) {
                GraphicElement* clickedElement = field.GetElementAt(mousePos);
                auto* clickedClass = dynamic_cast<ClassBox*>(clickedElement);

                if (clickedClass != nullptr) {

                    if (connectionStart == nullptr) {
                        connectionStart = clickedClass;
                        std::cout << "First class selected. Select second class.\n";
                    }
                    else if (connectionStart != clickedClass) {

                        auto connection = std::make_unique<Connection>(
                            connectionStart,
                            clickedClass,
                            selectedConnectionType
                        );

                        field.AddElement(std::move(connection));

                        connectionStart = nullptr;
                        connectionMode = false;

                        std::cout << "Connection created!\n";
                    }
                }

                return;
            }

            // Обычное выделение
            selectedElement = field.GetElementAt(mousePos);
            field.SelectElement(selectedElement);

            if (selectedElement != nullptr) {
                dragOffset = mousePos - selectedElement->GetPosition();
            }
        }
    }

    // Перемещение мыши
    if (const auto* mouseMoved = event.getIf<sf::Event::MouseMoved>()) {
        if (selectedElement != nullptr &&
            !connectionMode &&
            sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {

            sf::Vector2f mousePos =
                window.mapPixelToCoords(mouseMoved->position);

            selectedElement->SetPosition(mousePos - dragOffset);
        }
    }
}


std::optional<ConnectionType> ShowConnectionDialog(sf::Font& font) {
    sf::RenderWindow dialog(
        sf::VideoMode({ 350u, 390u }),
        "Select connection type"
    );

    dialog.setFramerateLimit(60);

    sf::Text title(font, "Choose connection type:", 20);
    title.setFillColor(sf::Color::Black);
    title.setPosition({ 20.f, 15.f });

    std::vector<std::string> names = {
        "Association",
        "Directed Association",
        "Inheritance",
        "Realization",
        "Aggregation",
        "Composition"
    };

    std::vector<sf::Text> options;

    for (size_t i = 0; i < names.size(); ++i) {
        sf::Text option(font, names[i], 18);
        option.setFillColor(sf::Color::Black);
        option.setPosition({ 40.f, 60.f + i * 42.f });
        options.push_back(option);
    }

    sf::Text hint(font, "Click an option. Escape - Cancel", 13);
    hint.setFillColor(sf::Color(100, 100, 100));
    hint.setPosition({ 20.f, 345.f });

    while (dialog.isOpen()) {
        while (const auto event = dialog.pollEvent()) {

            if (event->is<sf::Event::Closed>()) {
                dialog.close();
                return std::nullopt;
            }

            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    dialog.close();
                    return std::nullopt;
                }
            }

            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mouse->button == sf::Mouse::Button::Left) {
                    sf::Vector2f mousePos =
                        dialog.mapPixelToCoords(mouse->position);

                    for (size_t i = 0; i < options.size(); ++i) {
                        if (options[i].getGlobalBounds().contains(mousePos)) {
                            dialog.close();
                            return static_cast<ConnectionType>(i);
                        }
                    }
                }
            }
        }

        dialog.clear(sf::Color(230, 230, 230));

        dialog.draw(title);

        for (const auto& option : options) {
            dialog.draw(option);
        }

        dialog.draw(hint);
        dialog.display();
    }

    return std::nullopt;
}


void HandleKeyboardEvents(
    const sf::Event& event,
    DrawingField& field,
    sf::Font& font,
    int& classCounter,
    GraphicElement*& selectedElement,
    bool& connectionMode,
    GraphicElement*& connectionStart,
    ConnectionType& selectedConnectionType
) {
    if (const auto* keyPressed = event.getIf<sf::Event::KeyPressed>()) {

        // Создание класса
        if (keyPressed->code == sf::Keyboard::Key::N) {
            sf::Vector2f position(
                100.f + classCounter * 30.f,
                100.f + classCounter * 30.f
            );

            auto newClass = std::make_unique<ClassBox>(
                "Class" + std::to_string(classCounter),
                sf::Vector2f(200.f, 150.f),
                position,
                font
            );

            field.AddElement(std::move(newClass));
            classCounter++;
        }

        // Переименование класса
        if (keyPressed->code == sf::Keyboard::Key::F2) {
            if (auto* classBox = dynamic_cast<ClassBox*>(selectedElement)) {
                auto result = ShowInputDialog(font, "Enter class name:");

                if (result.has_value()) {
                    classBox->SetName(*result);
                }
            }
        }

        // Добавление атрибута
        if (keyPressed->code == sf::Keyboard::Key::A) {
            if (auto* classBox = dynamic_cast<ClassBox*>(selectedElement)) {
                auto result = ShowInputDialog(font, "Enter attribute:");

                if (result.has_value()) {
                    classBox->AddAttribute(*result);
                }
            }
        }

        // Добавление метода
        if (keyPressed->code == sf::Keyboard::Key::M) {
            if (auto* classBox = dynamic_cast<ClassBox*>(selectedElement)) {
                auto result = ShowInputDialog(font, "Enter method:");

                if (result.has_value()) {
                    classBox->AddMethod(*result);
                }
            }
        }

        // Создание связи
        if (keyPressed->code == sf::Keyboard::Key::C) {

            auto result = ShowConnectionDialog(font);

            if (result.has_value()) {
                selectedConnectionType = *result;

                connectionMode = true;
                connectionStart = nullptr;

                selectedElement = nullptr;
                field.SelectElement(nullptr);

                std::cout << "Select two classes to connect.\n";
            }
        }

        // Удаление класса
        if (keyPressed->code == sf::Keyboard::Key::Delete) {
            if (selectedElement != nullptr) {
                field.RemoveElement(selectedElement);
                selectedElement = nullptr;
            }
        }
    }
}


int main() {
    sf::Font font;
    GraphicElement* selectedElement = nullptr;
    sf::Vector2f dragOffset;

    bool connectionMode = false;
    GraphicElement* connectionStart = nullptr;
    ConnectionType selectedConnectionType = ConnectionType::Association;


    if (!font.openFromFile("fonts/arial.ttf")) {
        std::cout << "Font loading failed!" << std::endl;
        std::cin.get();
        return -1;
    }

    std::cout << "Font loaded!" << std::endl;

    sf::RenderWindow window(
        sf::VideoMode({ 800u, 600u }),
        "UML Editor"
    );

    if (!window.isOpen()) {
        std::cout << "Window creation failed!" << std::endl;
        std::cin.get();
        return -1;
    }

    std::cout << "Window created!" << std::endl;

    auto player = std::make_unique<ClassBox>("Player",
        sf::Vector2f(200.f, 150.f),
        sf::Vector2f(100.f, 100.f),
        font
    );

    player->AddAttribute("-health: int");
    player->AddAttribute("-speed: float");

    player->AddMethod("+Move()");
    player->AddMethod("+Attack()");

    DrawingField field;

    field.AddElement(std::move(player));


    int classCounter = 1;
    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {

            HandleMouseEvents(
                *event, window, field,
                selectedElement, dragOffset,
                connectionMode, connectionStart,
                selectedConnectionType
            );

            HandleKeyboardEvents(
                *event, field, font,
                classCounter, selectedElement,
                connectionMode, connectionStart, selectedConnectionType
            );

            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
        }

        window.clear(sf::Color(220, 220, 220));
        field.DrawAll(window);
        window.display();
    }

    return 0;
}