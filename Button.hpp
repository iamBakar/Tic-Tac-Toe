#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "RoundedRectangleShape.hpp"
#include "Theme.hpp"

class Button {
public:
    Button(const sf::Font& font, const std::string& label,
        sf::Vector2f position, sf::Vector2f size,
        unsigned int fontSize = 36)
        : m_size(size)
    {
        float radius = size.y / 2.f;

        m_shadow.setSize(size);
        m_shadow.setRadius(radius);
        m_shadow.setFillColor(sf::Color(0, 0, 0, 55));
        m_shadow.setPosition(position.x, position.y + 18.f);

        m_outer.setSize(size);
        m_outer.setRadius(radius);
        m_outer.setFillColor(Theme::White);
        m_outer.setPosition(position);

        m_inner.setSize({ size.x - 28.f, size.y - 22.f });
        m_inner.setRadius(radius - 10.f);
        m_inner.setFillColor(Theme::PrimaryPink);
        m_inner.setPosition(position.x + 14.f, position.y + 11.f);

        m_highlight.setSize({ size.x - 40.f, size.y / 2.8f });
        m_highlight.setRadius(radius - 14.f);
        m_highlight.setFillColor(sf::Color(255, 255, 255, 60));
        m_highlight.setPosition(position.x + 20.f, position.y + 14.f);

        m_text.setFont(font);
        m_text.setString(label);
        m_text.setCharacterSize(fontSize);
        m_text.setFillColor(Theme::TextOnPink);
        m_text.setStyle(sf::Text::Bold);

        centerText();
    }

    void setPosition(sf::Vector2f position) {
        float radius = m_size.y / 2.f;

        m_outer.setPosition(position);
        m_shadow.setPosition(position.x, position.y + 18.f);

        m_inner.setPosition(position.x + 14.f, position.y + 11.f);
        m_highlight.setPosition(position.x + 20.f, position.y + 14.f);

        centerText();
    }

    sf::Vector2f getPosition() const { return m_outer.getPosition(); }
    sf::Vector2f getSize() const { return m_size; }

    void update(sf::Vector2i mousePos) {
        sf::FloatRect bounds(m_outer.getPosition(), m_size);
        bool hovering = bounds.contains((sf::Vector2f)mousePos);

        if (hovering) {
            // Hover effect (soft scale + darker pink)
            m_inner.setFillColor(Theme::PrimaryPinkDark);
            m_inner.setScale(1.05f, 1.05f);
            m_highlight.setScale(1.05f, 1.05f);
        }
        else {
            m_inner.setFillColor(Theme::PrimaryPink);
            m_inner.setScale(1.f, 1.f);
            m_highlight.setScale(1.f, 1.f);
        }

        m_isHovered = hovering;
    }

    bool isHovered() const { return m_isHovered; }

    bool isClicked(sf::Vector2i mousePos) const {
        sf::FloatRect bounds(m_outer.getPosition(), m_size);
        return bounds.contains((sf::Vector2f)mousePos);
    }

    void draw(sf::RenderWindow& window) const {
        if (!m_visualsEnabled) return;

        window.draw(m_shadow);
        window.draw(m_outer);
        window.draw(m_inner);
        window.draw(m_highlight); 
        window.draw(m_text);
    }

    void setVisualsEnabled(bool enabled) { m_visualsEnabled = enabled; }

private:
    void centerText() {
        sf::FloatRect tb = m_text.getLocalBounds();

        m_text.setOrigin(
            tb.left + tb.width / 2.f,
            tb.top + tb.height / 2.f
        );

        m_text.setPosition(
            m_outer.getPosition().x + m_size.x / 2.f,
            m_outer.getPosition().y + m_size.y / 2.f - 3.f
        );
    }

    RoundedRectangleShape m_shadow{ {0,0}, 0 };
    RoundedRectangleShape m_outer{ {0,0}, 0 };
    RoundedRectangleShape m_inner{ {0,0}, 0 };
    RoundedRectangleShape m_highlight{ {0,0}, 0 };

    sf::Text m_text;
    sf::Vector2f m_size;

    bool m_isHovered = false;
    bool m_visualsEnabled = true;
};
