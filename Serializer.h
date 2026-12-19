#pragma once

#include <string>
#include "DrawingField.h"
#include <SFML/Graphics.hpp>

class ProjectSerializer {
public:
    static bool Save(
        const std::string& filename,
        const DrawingField& field,
        std::string& error
    );

    static bool Load(
        const std::string& filename,
        DrawingField& field,
        sf::Font& font,
        std::string& error
    );
};
