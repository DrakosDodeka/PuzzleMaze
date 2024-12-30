#include "GameState.h"
#include "sgg/graphics.h"
#include "gamestate.h"


GameState::GameState() = default;
void GameState::draw() {
    // Ensure all referenced objects (e.g., Enemy) are correctly defined and accessible
    for (const auto& enemy : enemies) {
        enemy.draw(); // Ensure 'draw()' is a valid method in Enemy
    }


    // Draw score
    graphics::Brush br;
    br.fill_color[0] = 1.0f;
    br.fill_color[1] = 1.0f;
    br.fill_color[2] = 1.0f;
    graphics::drawText(10, 20, 20, "Score: " + std::to_string(m_score), br);
}
