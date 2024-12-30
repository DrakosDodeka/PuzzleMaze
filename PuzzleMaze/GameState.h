#pragma once
#include <vector>
#include <memory>
#include "GameObject.h"
#include "Spaceship.h"
#include "Enemy.h"
#include "Projectile.h"

class GameState {
private:
    std::vector<std::unique_ptr<GameObject>> m_objects;
    bool m_game_over = false;
    int m_score = 0;
    int m_level = 1;
    Player* m_player = nullptr;  // Raw pointer for quick access
    float m_enemy_spawn_timer = 0.0f;
    const float ENEMY_SPAWN_DELAY = 3.0f;  // Time between enemy formation spawns

public:
    GameState() = default;

    void update(float dt) {
        if (m_game_over) return;

        // Update all active objects
        for (auto& obj : m_objects) {
            if (obj->isActive()) {
                obj->update(dt);
            }
        }

        // Check collisions
        checkCollisions();

        // Remove inactive objects
        removeInactiveObjects();

        // Handle enemy spawning
        updateEnemySpawning(dt);
    }

    void draw() {
        for (auto& obj : m_objects) {
            if (obj->isActive()) {
                obj->draw();
            }
        }
    }

    void init() {
        // Reset game state
        m_game_over = false;
        m_score = 0;
        m_level = 1;
        m_objects.clear();
        m_player = nullptr;

        // Create initial game objects
        createPlayer();
    }

    void addObject(std::unique_ptr<GameObject> obj) {
        // If adding a player, store the pointer
        if (auto player = dynamic_cast<Player*>(obj.get())) {
            m_player = player;
        }
        m_objects.push_back(std::move(obj));
    }

    // State accessors
    bool isGameOver() const { return m_game_over; }
    void setGameOver(bool value) { m_game_over = value; }
    int getScore() const { return m_score; }
    void addScore(int points) { m_score += points; }
    int getLevel() const { return m_level; }
    void nextLevel() {
        m_level++;
        ENEMY_SPAWN_DELAY = std::max(1.0f, ENEMY_SPAWN_DELAY - 0.2f);  // Speed up spawning
    }
    Player* getPlayer() const { return m_player; }

private:
    void checkCollisions() {
        for (auto& obj1 : m_objects) {
            if (!obj1->isActive()) continue;

            for (auto& obj2 : m_objects) {
                if (!obj2->isActive() || obj1 == obj2) continue;

                if (obj1->checkCollision(*obj2)) {
                    handleCollision(obj1.get(), obj2.get());
                }
            }
        }
    }

    void handleCollision(GameObject* obj1, GameObject* obj2) {
        // Handle bullet hits
        auto bullet = dynamic_cast<Bullet*>(obj1);
        auto enemy = dynamic_cast<Enemy*>(obj2);

        if (bullet && enemy && bullet->isPlayerBullet()) {
            // Player bullet hit enemy
            bullet->setActive(false);
            enemy->setActive(false);
            addScore(100);

            // Check if level is complete
            checkLevelComplete();
        }
        else if (bullet && !bullet->isPlayerBullet() &&
            dynamic_cast<Player*>(obj2)) {
            // Enemy bullet hit player
            bullet->setActive(false);
            setGameOver(true);
        }

        // Check the reverse order too (in case bullet was obj2)
        bullet = dynamic_cast<Bullet*>(obj2);
        enemy = dynamic_cast<Enemy*>(obj1);

        if (bullet && enemy && bullet->isPlayerBullet()) {
            bullet->setActive(false);
            enemy->setActive(false);
            addScore(100);
            checkLevelComplete();
        }
    }

    void removeInactiveObjects() {
        m_objects.erase(
            std::remove_if(m_objects.begin(), m_objects.end(),
                [](const auto& obj) { return !obj->isActive(); }),
            m_objects.end());
    }

    void createPlayer() {
        auto player = std::make_unique<Player>(this);
        m_player = player.get();
        addObject(std::move(player));
    }

    void updateEnemySpawning(float dt) {
        m_enemy_spawn_timer -= dt;

        if (m_enemy_spawn_timer <= 0.0f) {
            spawnEnemyFormation();
            m_enemy_spawn_timer = ENEMY_SPAWN_DELAY;
        }
    }

    void spawnEnemyFormation() {
        // Spawn a row of enemies
        const int NUM_ENEMIES = 5;
        const float SPACING = 60.0f;
        const float START_X = 400.0f - (NUM_ENEMIES - 1) * SPACING / 2;
        const float Y = 100.0f;

        for (int i = 0; i < NUM_ENEMIES; i++) {
            auto enemy = std::make_unique<Enemy>(this,
                START_X + i * SPACING,  // Starting X position
                -50.0f);               // Start above screen

            // Set the position where this enemy should go in formation
            enemy->setFormationPosition(START_X + i * SPACING, Y);
            addObject(std::move(enemy));
        }
    }

    void checkLevelComplete() {
        // Count remaining enemies
        int enemyCount = 0;
        for (const auto& obj : m_objects) {
            if (dynamic_cast<Enemy*>(obj.get()) && obj->isActive()) {
                enemyCount++;
            }
        }

        // If no enemies remain, advance to next level
        if (enemyCount == 0) {
            nextLevel();
            m_enemy_spawn_timer = 0.0f;  // Spawn new enemies immediately
        }
    }
};