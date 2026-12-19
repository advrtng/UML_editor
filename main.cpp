#ifdef _WIN32
#include <windows.h>
#endif

#ifdef _WIN32
#include <commdlg.h>
#pragma comment(lib, "Comdlg32.lib")
#endif

#include <filesystem>
#include "ClassBox.h"
#include "DrawingField.h"
#include "Connection.h"
#include "EditorView.h"
#include "Toolbar.h"
#include "MenuBar.h"
#include "Serializer.h"
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>


EditorView editorView(800, 600);

// Получаем папку, в которой находится .exe
std::filesystem::path GetExecutableDirectory() {
#ifdef _WIN32
    std::vector<wchar_t> buffer(32768);

    DWORD size = GetModuleFileNameW(
        nullptr,
        buffer.data(),
        static_cast<DWORD>(buffer.size())
    );

    if (size == 0 || size >= buffer.size()) {
        throw std::runtime_error("Could not determine executable directory.");
    }

    return std::filesystem::path(buffer.data()).parent_path();
#else
    return std::filesystem::current_path();
#endif
}

// Открываем проводник для выбора JSON-файла
std::optional<std::string> OpenProjectDialog() {
#ifdef _WIN32
    wchar_t filename[MAX_PATH] = L"";

    OPENFILENAMEW dialog{};
    dialog.lStructSize = sizeof(dialog);
    dialog.lpstrFile = filename;
    dialog.nMaxFile = MAX_PATH;

    dialog.lpstrFilter =
        L"JSON files (*.json)\0*.json\0All files (*.*)\0*.*\0";

    dialog.nFilterIndex = 1;
    dialog.Flags =
        OFN_FILEMUSTEXIST |
        OFN_PATHMUSTEXIST |
        OFN_NOCHANGEDIR;

    dialog.lpstrTitle = L"Open UML project";

    if (GetOpenFileNameW(&dialog)) {
        return std::filesystem::path(filename).string();
    }
#endif

    return std::nullopt;
}

// Сохраняем изображение окна в PNG
bool SaveWindowPNG(
    sf::RenderWindow& window,
    const std::filesystem::path& filename
) {
    sf::Texture texture(window.getSize());

    texture.update(window);

    sf::Image image = texture.copyToImage();

    return image.saveToFile(filename.string());
}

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
                editorView.MapPixeltoCoords(
                    window,
                    sf::Mouse::getPosition(window)
                );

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

            sf::Vector2f mousePos = editorView.MapPixeltoCoords(
                window,
                sf::Mouse::getPosition(window)
            );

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

void HandleToolbarAction(
    ToolbarAction action,
    DrawingField& field,
    sf::Font& font,
    int& classCounter,
    GraphicElement*& selectedElement,
    bool& connectionMode,
    GraphicElement*& connectionStart,
    ConnectionType& selectedConnectionType
) {
    switch (action) {

    case ToolbarAction::CreateClass: {
        auto newClass = std::make_unique<ClassBox>(
            "Class" + std::to_string(classCounter),
            sf::Vector2f(200.f, 150.f),
            sf::Vector2f(
                100.f + classCounter * 30.f,
                100.f + classCounter * 30.f
            ),
            font
        );

        field.AddElement(std::move(newClass));
        classCounter++;
        break;
    }

    case ToolbarAction::RenameClass: {
        auto* classBox = dynamic_cast<ClassBox*>(selectedElement);

        if (classBox) {
            auto name = ShowInputDialog(font, "Enter class name:");

            if (name.has_value()) {
                classBox->SetName(*name);
            }
        }
        break;
    }

    case ToolbarAction::AddAttribute: {
        auto* classBox = dynamic_cast<ClassBox*>(selectedElement);

        if (classBox) {
            auto attribute = ShowInputDialog(font, "Enter attribute:");

            if (attribute.has_value()) {
                classBox->AddAttribute(*attribute);
            }
        }
        break;
    }

    case ToolbarAction::AddMethod: {
        auto* classBox = dynamic_cast<ClassBox*>(selectedElement);

        if (classBox) {
            auto method = ShowInputDialog(font, "Enter method:");

            if (method.has_value()) {
                classBox->AddMethod(*method);
            }
        }
        break;
    }

    case ToolbarAction::CreateConnection: {
        auto type = ShowConnectionDialog(font);

        if (type.has_value()) {
            selectedConnectionType = *type;
            connectionMode = true;
            connectionStart = nullptr;
            selectedElement = nullptr;
            field.SelectElement(nullptr);
        }
        break;
    }

    case ToolbarAction::DeleteElement: {
        if (selectedElement) {
            field.RemoveElement(selectedElement);
            selectedElement = nullptr;
            field.SelectElement(nullptr);
        }
        break;
    }

    default:
        break;
    }
}


void ShowInfoWindow(
    sf::Font& font,
    const std::string& title,
    const std::string& information
) {
    sf::RenderWindow infoWindow(
        sf::VideoMode({ 500u, 250u }),
        title
    );

    sf::Text text(font, information, 18);
    text.setFillColor(sf::Color::Black);
    text.setPosition({ 20.f, 25.f });

    while (infoWindow.isOpen()) {
        while (const auto event = infoWindow.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                infoWindow.close();
            }

            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    infoWindow.close();
                }
            }
        }

        infoWindow.clear(sf::Color(245, 245, 245));
        infoWindow.draw(text);
        infoWindow.display();
    }
}


int main() {
    #ifdef _WIN32
    SetProcessDPIAware();
    #endif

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

    Toolbar toolbar(font, window.getSize().x, window.getSize().y);
    MenuBar menuBar(font, window.getSize().x, window.getSize().y);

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
    std::optional<std::filesystem::path> pendingPngPath;
    while (window.isOpen()) {
        while (const auto event = window.pollEvent()) {

            if (const auto* wheel =
                event->getIf<sf::Event::MouseWheelScrolled>()) {

                if (wheel->wheel == sf::Mouse::Wheel::Vertical) {
                    editorView.HandleZoom(
                        window,
                        sf::Mouse::getPosition(window),
                        wheel->delta
                    );
                }
            }

            if (const auto* resized = event->getIf<sf::Event::Resized>()) {
                editorView.HandleResize(
                    resized->size.x,
                    resized->size.y
                );

                toolbar.HandleResize(
                    resized->size.x,
                    resized->size.y
                );

                menuBar.HandleResize(
                    resized->size.x,
                    resized->size.y
                );
            }

            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>()) {

                if (mouse->button == sf::Mouse::Button::Left) {

                    if (!menuBar.IsFileMenuOpen()) {
                        auto action = toolbar.HandleClick(
                            window,
                            sf::Mouse::getPosition(window)
                        );

                        if (action.has_value()) {
                            HandleToolbarAction(
                                *action,
                                field,
                                font,
                                classCounter,
                                selectedElement,
                                connectionMode,
                                connectionStart,
                                selectedConnectionType
                            );

                            continue;
                        }
                    }
                }

                auto menuAction = menuBar.HandleClick(
                    window,
                    sf::Mouse::getPosition(window)
                );

                if (menuAction.has_value()) {

                    if (*menuAction == MenuAction::Help) {
                        ShowInfoWindow(
                            font,
                            "Help",
                            "UML Editor - Controls\n\n"
                            "N - Create class\n"
                            "F2 - Rename class\n"
                            "A - Add attribute\n"
                            "M - Add method\n"
                            "C - Create connection\n"
                            "Delete - Remove element\n"
                            "Mouse - Select and move classes"
                        );
                    }

                    if (*menuAction == MenuAction::About) {
                        ShowInfoWindow(
                            font,
                            "About",
                            "UML Editor, Developer Uymanov Alexey\n\n"
                            "A simple UML Class Editor developed for Individual Homework-1\n"
                            "Developed using C++ and SFML 3.1.0."
                        );
                    }

                    if (*menuAction == MenuAction::SaveProject) {
                        try {
                            std::filesystem::path saveDirectory =
                                GetExecutableDirectory() / "MyDiagram";

                            std::filesystem::create_directories(saveDirectory);

                            std::filesystem::path jsonPath =
                                saveDirectory / "MyDiagram.json";

                            std::filesystem::path pngPath =
                                saveDirectory / "MyDiagram.png";

                            std::string error;

                            if (ProjectSerializer::Save(
                                jsonPath.string(),
                                field,
                                error
                            )) {
                                pendingPngPath = pngPath;

                                ShowInfoWindow(
                                    font,
                                    "Save",
                                    "Project data saved!\nPNG image will be saved."
                                );
                            }
                            else {
                                ShowInfoWindow(font, "Save Error", error);
                            }
                        }
                        catch (const std::exception& e) {
                            ShowInfoWindow(font, "Save Error", e.what());
                        }
                    }

                    if (*menuAction == MenuAction::LoadProject) {
                        auto filename = OpenProjectDialog();

                        if (filename.has_value()) {
                            std::string error;

                            if (ProjectSerializer::Load(
                                *filename,
                                field,
                                font,
                                error
                            )) {
                                selectedElement = nullptr;
                                connectionStart = nullptr;
                                connectionMode = false;

                                field.SelectElement(nullptr);

                                ShowInfoWindow(
                                    font,
                                    "Load",
                                    "Project loaded successfully!"
                                );
                            }
                            else {
                                ShowInfoWindow(font, "Load Error", error);
                            }
                        }
                    }

                    continue;
                }
            }

            HandleMouseEvents(
                *event, window, field,
                selectedElement, dragOffset,
                connectionMode, connectionStart, selectedConnectionType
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
        editorView.Aplly(window);
        field.DrawAll(window);

        toolbar.Draw(window);
        menuBar.Draw(window);

        window.display();

        if (pendingPngPath.has_value()) {
            if (SaveWindowPNG(window, *pendingPngPath)) {
                std::cout << "PNG saved successfully!\n";
            }
            else {
                std::cout << "PNG save failed!\n";
            }

            pendingPngPath.reset();
        }
    }

    return 0;
}