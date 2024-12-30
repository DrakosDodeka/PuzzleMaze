#include "Projectile.h"
#include "state.h"
#include "enemy.h"



void Projectile::update(float dt) {
    y -= speed * dt; // Move upward

    // Check for collision with enemies
    for (auto obj : state->getObjects()) {
        Enemy* enemy = dynamic_cast<Enemy*>(obj);
        if (enemy && enemy->isActive() &&
            x > enemy->getX() && x < enemy->getX() + enemy->getWidth() &&
            y > enemy->getY() && y < enemy->getY() + enemy->getHeight()) {
            setActive(false);
            enemy->setActive(false);
            state->addScore(10); // Increment score
        }
    }

    if (y < 0) setActive(false); // Deactivate if off-screen
}
