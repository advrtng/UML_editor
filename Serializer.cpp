#include "Serializer.h"

#include "ClassBox.h"
#include "Connection.h"

#include <nlohmann/json.hpp>

#include <fstream>
#include <unordered_map>
#include <vector>
#include <memory>

using json = nlohmann::json;

namespace {

    std::string ConnectionTypeToString(ConnectionType type) {
        switch (type) {
        case ConnectionType::Association:
            return "Association";
        case ConnectionType::DirectedAssociation:
            return "DirectedAssociation";
        case ConnectionType::Inheritance:
            return "Inheritance";
        case ConnectionType::Realization:
            return "Realization";
        case ConnectionType::Aggregation:
            return "Aggregation";
        case ConnectionType::Composition:
            return "Composition";
        }

        throw std::runtime_error("Unknown connection type");
    }

    ConnectionType StringToConnectionType(const std::string& type) {
        if (type == "Association") return ConnectionType::Association;
        if (type == "DirectedAssociation") return ConnectionType::DirectedAssociation;
        if (type == "Inheritance") return ConnectionType::Inheritance;
        if (type == "Realization") return ConnectionType::Realization;
        if (type == "Aggregation") return ConnectionType::Aggregation;
        if (type == "Composition") return ConnectionType::Composition;

        throw std::runtime_error("Unknown connection type: " + type);
    }

}

bool ProjectSerializer::Save(
    const std::string& filename,
    const DrawingField& field,
    std::string& error
) {
    try {
        json project;

        project["classes"] = json::array();
        project["connections"] = json::array();

        std::unordered_map<GraphicElement*, int> classIndices;

        int index = 0;

        // Сохраняем классы
        for (const auto& element : field.GetElements()) {
            ClassBox* classBox =
                dynamic_cast<ClassBox*>(element.get());

            if (!classBox)
                continue;

            sf::Vector2f position = classBox->GetPosition();
            sf::Vector2f size = classBox->GetSize();

            json classData;

            classData["id"] = index;
            classData["name"] = classBox->GetName();

            classData["position"] = {
                { "x", position.x },
                { "y", position.y }
            };

            classData["size"] = {
                { "x", size.x },
                { "y", size.y }
            };

            classData["attributes"] = classBox->GetAttributes();
            classData["methods"] = classBox->GetMethods();

            project["classes"].push_back(classData);

            classIndices[element.get()] = index;
            index++;
        }

        // Сохраняем связи
        for (const auto& element : field.GetElements()) {
            Connection* connection =
                dynamic_cast<Connection*>(element.get());

            if (!connection)
                continue;

            GraphicElement* start =
                connection->GetStartElement();

            GraphicElement* end =
                connection->GetEndElement();

            // Проверяем, что оба конца связи существуют
            if (!classIndices.count(start) ||
                !classIndices.count(end)) {
                continue;
            }

            json connectionData;

            connectionData["start"] = classIndices[start];
            connectionData["end"] = classIndices[end];

            connectionData["type"] =
                ConnectionTypeToString(
                    connection->GetConnectionType()
                );

            project["connections"].push_back(connectionData);
        }

        std::ofstream file(filename);

        if (!file.is_open()) {
            error = "Could not open file for saving.";
            return false;
        }

        file << project.dump(4);

        if (!file.good()) {
            error = "Error while writing project file.";
            return false;
        }

        error.clear();
        return true;
    }
    catch (const std::exception& e) {
        error = e.what();
        return false;
    }
}


bool ProjectSerializer::Load(
    const std::string& filename,
    DrawingField& field,
    sf::Font& font,
    std::string& error
) {
    try {
        std::ifstream file(filename);

        if (!file.is_open()) {
            error = "Could not open project file.";
            return false;
        }

        json project;
        file >> project;

        // Проверяем структуру файла
        if (!project.contains("classes") ||
            !project.contains("connections") ||
            !project["classes"].is_array() ||
            !project["connections"].is_array()) {
            error = "Invalid project file structure.";
            return false;
        }

        const auto& classes = project["classes"];
        const auto& connections = project["connections"];

        // Проверяем данные классов и связей до очистки поля
        for (const auto& classData : classes) {
            if (!classData.contains("name") ||
                !classData.contains("position") ||
                !classData.contains("size") ||
                !classData.contains("attributes") ||
                !classData.contains("methods")) {
                error = "Invalid class data.";
                return false;
            }
        }

        for (const auto& connectionData : connections) {
            if (!connectionData.contains("start") ||
                !connectionData.contains("end") ||
                !connectionData.contains("type")) {
                error = "Invalid connection data.";
                return false;
            }

            int start = connectionData["start"];
            int end = connectionData["end"];

            if (start < 0 || end < 0 ||
                start >= static_cast<int>(classes.size()) ||
                end >= static_cast<int>(classes.size())) {
                error = "Invalid connection references.";
                return false;
            }

            StringToConnectionType(connectionData["type"]);
        }

        // Сначала создаём все классы
        field.Clear();

        std::vector<ClassBox*> loadedClasses;

        for (const auto& classData : classes) {
            std::string name = classData["name"];

            sf::Vector2f position(
                classData["position"]["x"],
                classData["position"]["y"]
            );

            sf::Vector2f size(
                classData["size"]["x"],
                classData["size"]["y"]
            );

            auto classBox = std::make_unique<ClassBox>(
                name,
                size,
                position,
                font
            );

            // Восстанавливаем атрибуты
            for (const auto& attribute : classData["attributes"]) {
                classBox->AddAttribute(attribute.get<std::string>());
            }

            // Восстанавливаем методы
            for (const auto& method : classData["methods"]) {
                classBox->AddMethod(method.get<std::string>());
            }

            loadedClasses.push_back(classBox.get());

            field.AddElement(std::move(classBox));
        }

        // Теперь создаём связи между восстановленными классами
        for (const auto& connectionData : connections) {
            int start = connectionData["start"];
            int end = connectionData["end"];

            ConnectionType type =
                StringToConnectionType(connectionData["type"]);

            auto connection = std::make_unique<Connection>(
                loadedClasses[start],
                loadedClasses[end],
                type
            );

            field.AddElement(std::move(connection));
        }

        error.clear();
        return true;
    }
    catch (const std::exception& e) {
        error = e.what();
        return false;
    }
}
