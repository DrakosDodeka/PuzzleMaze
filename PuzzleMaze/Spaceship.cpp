#include "Spaceship.h"
#include "Projectile.h" // Include full definition of Projectile
#include <iostream>

Spaceship::Spaceship(GameState* gs, float x, float y, std::vector<Projectile*>* projectiles)
    : GameObject(gs), width(40), height(20), speed(200), projectiles(projectiles), canFire(true), fireCooldown(0) {
    this->x = x;
    this->y = y;
}

void Spaceship::update(float dt) {
    if (graphics::getKeyState(graphics::SCANCODE_A)) x -= speed * dt;
    if (graphics::getKeyState(graphics::SCANCODE_D)) x += speed * dt;

    // Clamp position
    if (x < 0) x = 0;
    if (x > 800 - width) x = 800 - width;

    // Shoot projectile
    if (graphics::getKeyState(graphics::SCANCODE_SPACE) && canFire) {
        projectiles->push_back(new Projectile(state, x + width / 2, y - height / 2));
        canFire = false;
        fireCooldown = FIRE_RATE;
    }

    // Update fire cooldown
    if (!canFire) {
        fireCooldown -= dt;
        if (fireCooldown <= 0) canFire = true;
    }
}

void Spaceship::draw() const {
    graphics::Brush br;
    br.fill_color[0] = 0.0f; // Blue
    br.fill_color[1] = 0.0f;
    br.fill_color[2] = 1.0f;
    graphics::drawRect(x, y, width, height, br);
}
