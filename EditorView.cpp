
#include "EditorView.h"

EditorView::EditorView(unsigned int width, unsigned int height)
    : view(sf::FloatRect({ 0.f, 0.f },
        { static_cast<float>(width),
          static_cast<float>(height) }))
{
}

void EditorView::HandleResize(unsigned int width, unsigned int height) {
    view.setSize({
        static_cast<float>(width),
        static_cast<float>(height)
        });

    view.setCenter({
        static_cast<float>(width) / 2.f,
        static_cast<float>(height) / 2.f
        });
}

void EditorView::Aplly(sf::RenderWindow& window) {
    window.setView(view);
}

sf::Vector2f EditorView::MapPixeltoCoords(
    sf::RenderWindow& window,
    sf::Vector2i pixel
) const {
    return window.mapPixelToCoords(pixel, view);
}

void EditorView::HandleZoom(
    sf::RenderWindow& window,
    sf::Vector2i mousePos,
    float delta
) 
{
    // Координаты курсора до масштабирования
    sf::Vector2f beforeZoom =
        window.mapPixelToCoords(mousePos, view);

    // Определяем коэффициент масштабирования
    float zoomFactor = (delta > 0) ? 0.9f : 1.1f;

    // Проверяем ограничения масштаба
    float newZoom = view.getSize().x * zoomFactor;

    if (newZoom < 800.f * minZoom ||
        newZoom > 800.f * maxZoom) {
        return;
    }

    view.zoom(zoomFactor);

    // Координаты курсора после масштабирования
    sf::Vector2f afterZoom =
        window.mapPixelToCoords(mousePos, view);

    // Корректируем центр, чтобы курсор оставался над той же точкой
    sf::Vector2f offset = beforeZoom - afterZoom;
    view.move(offset);

}
