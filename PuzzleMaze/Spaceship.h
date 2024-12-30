#pragma once
#include "GameObject.h"
#include "sgg/graphics.h"

class Player : public GameObject {
private:
    float m_speed = 200.0f; // pixels per second
    float m_shoot_cooldown = 0.0f;
    const float SHOOT_DELAY = 0.5f; // seconds between shots

public:
    Player(GameState* gs) : GameObject(gs, "player") {
        m_collision_radius = 20.0f;
    }

    void init() override {
        m_x = 400.0f; // center of screen horizontally
        m_y = 550.0f; // near bottom of screen
    }

    void update(float dt) override {
        // Handle player movement
        if (graphics::getKeyState(graphics::SCANCODE_LEFT)) {
            m_x -= m_speed * dt;
        }
        if (graphics::getKeyState(graphics::SCANCODE_RIGHT)) {
            m_x += m_speed * dt;
        }

        // Handle shooting
        m_shoot_cooldown -= dt;
        if (graphics::getKeyState(graphics::SCANCODE_SPACE) && m_shoot_cooldown <= 0.0f) {
            shoot();
            m_shoot_cooldown = SHOOT_DELAY;
        }

        // Keep player within screen bounds
        m_x = std::max(20.0f, std::min(m_x, 780.0f));
    }

    void draw() override {
        graphics::Brush br;
        br.outline_opacity = 0.0f;
        br.fill_color[0] = 1.0f;
        br.fill_color[1] = 1.0f;
        br.fill_color[2] = 1.0f;
        graphics::drawRect(m_x, m_y, 40, 40, br);
    }

private:
    void shoot() {
        auto bullet = std::make_unique<Bullet>(m_state, m_x, m_y - 20.0f, true);
        m_state->addObject(std::move(bullet));
    }
};

