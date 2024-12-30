#pragma once
#include "GameObject.h"
#include "sgg/graphics.h"
#include <cmath>

class Enemy : public GameObject {
private:
    float m_speed = 100.0f;
    float m_shoot_cooldown = 0.0f;
    const float SHOOT_DELAY = 2.0f; // seconds between shots

    // Movement pattern variables
    float m_time = 0.0f;
    float m_center_x = 0.0f;
    float m_center_y = 0.0f;
    bool m_in_formation = false;
    float m_formation_x = 0.0f;
    float m_formation_y = 0.0f;

public:
    Enemy(GameState* gs, float x, float y)
        : GameObject(gs, "enemy") {
        m_x = x;
        m_y = y;
        m_center_x = x;
        m_center_y = y;
        m_collision_radius = 15.0f;
        m_formation_x = x;
        m_formation_y = y;
    }

    void update(float dt) override {
        m_time += dt;

        if (!m_in_formation) {
            // Move towards formation position
            float dx = m_formation_x - m_x;
            float dy = m_formation_y - m_y;
            float distance = sqrt(dx * dx + dy * dy);

            if (distance < 5.0f) {
                m_in_formation = true;
            }
            else {
                m_x += (dx / distance) * m_speed * dt;
                m_y += (dy / distance) * m_speed * dt;
            }
        }
        else {
            // Formation movement pattern
            m_x = m_center_x + sin(m_time) * 50.0f;

            // Random shooting
            m_shoot_cooldown -= dt;
            if (m_shoot_cooldown <= 0.0f) {
                shoot();
                m_shoot_cooldown = SHOOT_DELAY + (rand() % 1000) / 1000.0f * 2.0f; // Add some randomness
            }
        }
    }

    void draw() override {
        graphics::Brush br;
        br.outline_opacity = 0.0f;
        br.fill_color[0] = 0.8f;
        br.fill_color[1] = 0.3f;
        br.fill_color[2] = 0.3f;
        graphics::drawRect(m_x, m_y, 30, 30, br);
    }

    void setFormationPosition(float x, float y) {
        m_formation_x = x;
        m_formation_y = y;
    }

private:
    void shoot() {
        // TODO: Create enemy bullet
        // Will be implemented when we update GameState to handle bullet creation
    }
};

