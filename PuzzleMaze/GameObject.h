#pragma once
#include <string>

class GameState;

class GameObject {
    static int m_next_id;
protected:
    GameState* m_state;
    std::string m_name;
    int m_id = 0;
    bool m_active = true;

    // Common properties for game objects
    float m_x = 0.0f;
    float m_y = 0.0f;
    float m_collision_radius = 0.0f;

public:
    GameObject(GameState* gs, const std::string& name = "")
        : m_state(gs), m_name(name) {
        m_id = m_next_id++;
    }

    virtual void update(float dt) {}
    virtual void init() {}
    virtual void draw() {}
    virtual ~GameObject() {}

    bool isActive() { return m_active; }
    void setActive(bool a) { m_active = a; }

    // Position getters/setters
    float getX() const { return m_x; }
    float getY() const { return m_y; }
    void setPosition(float x, float y) { m_x = x; m_y = y; }
    float getCollisionRadius() const { return m_collision_radius; }

    // Collision detection
    bool checkCollision(const GameObject& other) const {
        float dx = m_x - other.m_x;
        float dy = m_y - other.m_y;
        float distance = sqrt(dx * dx + dy * dy);
        return distance < (m_collision_radius + other.getCollisionRadius());
    }
};
