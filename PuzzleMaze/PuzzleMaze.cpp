#include "sgg/graphics.h"
#include "GameState.h"
#include "Spaceship.h"
#include <memory>

void update(float ms) {
    static GameState gameState;
    static bool initialized = false;

    if (!initialized) {
        // Create and add player
        auto player = std::make_unique<Player>(&gameState);
        gameState.addObject(std::move(player));

        gameState.init();
        initialized = true;
    }

    gameState.update(ms / 1000.0f); // Convert milliseconds to seconds
}

void draw() {
    graphics::Brush br;
    br.fill_color[0] = 0.0f;
    br.fill_color[1] = 0.0f;
    br.fill_color[2] = 0.2f;
    graphics::drawRect(400, 300, 800, 600, br); // Draw background
}

int main() {
    graphics::createWindow(800, 600, "Galaga");

    graphics::setDrawFunction(draw);
    graphics::setUpdateFunction(update);

    graphics::setCanvasSize(800, 600);
    graphics::setCanvasScaleMode(graphics::CANVAS_SCALE_FIT);

    graphics::startMessageLoop();

    return 0;
}






