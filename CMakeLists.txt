cmake_minimum_required(VERSION 3.28)

project(UML_Editor LANGUAGES CXX)

include(FetchContent)

set(SFML_BUILD_AUDIO OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_GRAPHICS ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SFML)

FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
)

FetchContent_MakeAvailable(json)

add_executable(UML_Editor main.cpp "GraphicElement.h" "GraphicElement.cpp" "ClassBox.h" "ClassBox.cpp"    "DrawingField.h" "DrawingField.cpp" "Connection.cpp" "Connection.h" "EditorView.h" "EditorView.cpp" "Toolbar.cpp" "MenuBar.cpp" "MenuBar.h" "Serializer.h" "Serializer.cpp")

target_compile_features(UML_Editor PRIVATE cxx_std_17)

target_link_libraries(UML_Editor PRIVATE
    SFML::Graphics
    nlohmann_json::nlohmann_json
)

add_custom_command(TARGET UML_Editor POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/fonts"
    "$<TARGET_FILE_DIR:UML_Editor>/fonts"
)