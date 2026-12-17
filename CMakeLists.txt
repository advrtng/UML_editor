cmake_minimum_required(VERSION 3.28)

project(UML_Editor LANGUAGES CXX)

include(FetchContent)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SFML)


add_executable(UML_Editor main.cpp "GraphicElement.h" "GraphicElement.cpp" "ClassBox.h" "ClassBox.cpp"    "DrawingField.h" "DrawingField.cpp" "Connection.cpp" "Connection.h")

target_compile_features(UML_Editor PRIVATE cxx_std_17)

target_link_libraries(UML_Editor PRIVATE SFML::Graphics)

add_custom_command(TARGET UML_Editor POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/fonts"
    "$<TARGET_FILE_DIR:UML_Editor>/fonts"
)