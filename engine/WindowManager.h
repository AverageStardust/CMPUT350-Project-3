#pragma once

#include "MathUtil.h"
#include "SFML/Graphics/RenderWindow.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>

namespace ECSEngine {

const unsigned int FRAMES_PER_SECOND = 60;

class WindowManager {
public:
    WindowManager(std::shared_ptr<sf::RenderWindow> window, std::shared_ptr<sf::Font> font);
    ~WindowManager() = default;
    std::shared_ptr<sf::RenderWindow> GetWindow() const;
    Point2D GetWindowSize() const;
    Rect GetWindowBounds() const;

    void SetWorldCenter(const Point2D& worldCenter);
    void SetWorldRect(const Rect& worldCameraRect);
    void SetWorldScale(float worldUnitsPerPixel);
    Point2D GetWorldCenter() const;
    float GetWorldScale() const;

    float WindowToWorld(float x) const;
    float WorldToWindow(float x) const;
    Rect WindowToWorld(const Rect& rect) const;
    Rect WorldToWindow(const Rect& rect) const;
    Point2D WorldToWindow(const Point2D& pt) const;
    Point2D WindowToWorld(const Point2D& pt) const;
    Point2D WorldDistanceToWindow(const Point2D& pt) const;
    Point2D WindowDistanceToWorld(const Point2D& pt) const;

    void DebugDrawRect(const Rect& rect, int red, int green, int blue, int alpha = 255);
    void DebugFrameRect(const Rect& rect, int red, int green, int blue, int alpha = 255);
    void DebugText(const std::string &str, int pixelSize, Point2D p, sf::Color c);

    float runtime = 0;

private:
    std::shared_ptr<sf::Font> mFont;
    std::shared_ptr<sf::RenderWindow> mWindow;
    Point2D mCameraPosition = {};
    float mWorldUnitsPerPixel = 1;
};

}  // namespace ECSEngine
