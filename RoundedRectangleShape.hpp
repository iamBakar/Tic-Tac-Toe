#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>

// ============================================================
//  RoundedRectangle.hpp
//  SFML 2.5.1 has no built-in rounded-rect primitive, so we
//  build one as a sf::ConvexShape-derived shape. Used for the
//  pill-shaped buttons and soft panels seen throughout the UI.
// ============================================================
class RoundedRectangleShape : public sf::Shape {
public:
    RoundedRectangleShape(const sf::Vector2f& size = {0.f, 0.f},
                           float radius = 0.f,
                           std::size_t cornerPointCount = 12)
        : m_size(size), m_radius(radius), m_cornerPointCount(cornerPointCount) {
        update();
    }

    void setSize(const sf::Vector2f& size) { m_size = size; update(); }
    const sf::Vector2f& getSize() const { return m_size; }

    void setRadius(float radius) { m_radius = radius; update(); }
    float getRadius() const { return m_radius; }

    std::size_t getPointCount() const override {
        return m_cornerPointCount * 4;
    }

    sf::Vector2f getPoint(std::size_t index) const override {
        if (m_cornerPointCount <= 1) return {0.f, 0.f};

        float deltaAngle = 90.f / (m_cornerPointCount - 1);
        sf::Vector2f center;
        unsigned int centerIndex = static_cast<unsigned int>(index) / m_cornerPointCount;
        static const float pi = 3.141592654f;

        switch (centerIndex) {
            case 0: center = { m_size.x - m_radius, m_size.y - m_radius }; break; // bottom-right
            case 1: center = { m_radius,            m_size.y - m_radius }; break; // bottom-left
            case 2: center = { m_radius,            m_radius            }; break; // top-left
            case 3: center = { m_size.x - m_radius, m_radius            }; break; // top-right
            default: center = { 0.f, 0.f }; break;
        }

        float angle = deltaAngle * (index - centerIndex * m_cornerPointCount) * pi / 180.f
                      + centerIndex * (pi / 2.f);

        return { center.x + m_radius * std::cos(angle),
                 center.y - m_radius * std::sin(angle) };
    }

private:
    sf::Vector2f m_size;
    float m_radius;
    std::size_t m_cornerPointCount;
};
