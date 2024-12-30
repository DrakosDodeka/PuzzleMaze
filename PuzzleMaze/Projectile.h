#pragma once
#include "GameObject.h"
#include "sgg/graphics.h"

class Bullet : public GameObject {
private:
    float m_speed = 400.0f; // pixels per second
    bool m_is_player_bullet;

public:
    Bullet(GameState* gs, float start_x, float start_y, bool is_player_bullet)
        : GameObject(gs, "bullet"), m_is_player_bullet(is_player_bullet) {
        m_x = start_x;
        m_y = start_y;
        m_collision_radius = 5.0f;
    }

    void update(float dt) override {
        // Player bullets move up, enemy bullets move down
        m_y += m_is_player_bullet ? -m_speed * dt : m_speed * dt;

        // Deactivate bullet if it goes off screen
        if (m_y < -10.0f || m_y > 610.0f) {
            setActive(false);
        }
    }

    void draw() override {
        graphics::Brush br;
        br.outline_opacity = 0.0f;

        // Player bullets are white, enemy bullets are red
        if (m_is_player_bullet) {
            br.fill_color[0] = 1.0f;
            br.fill_color[1] = 1.0f;
            br.fill_color[2] = 1.0f;
        }
        else {
            br.fill_color[0] = 1.0f;
            br.fill_color[1] = 0.2f;
            br.fill_color[2] = 0.2f;
        }

        graphics::drawRect(m_x, m_y, 4, 12, br);
    }

    bool isPlayerBullet() const { return m_is_player_bullet; }
};