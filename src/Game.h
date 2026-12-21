#pragma once
#include "raylib.h"
#include "characters/Character.h"
#include "projectiles/projectile.h"
// #include "figures/Clock.h"
#include <memory>
#include <vector>

class Bonus{};

struct GameTextures{
    Texture2D player;

    void Load();
    void UnLoad();
};

class Game{
    private:
        Rectangle game_border = {0.0f, 0.0f, 800.0f, 600.0f};
        Vector2 start_point = {game_border.x + game_border.width / 2, game_border.height * 0.8f};
        //Clock clock;
        Player player;
        //std::vector<Enemy*> enemies;
        std::vector<std::unique_ptr<Projectile>> player_projectiles;
        //std::vector<Bonus> bonuses;
        GameTextures textures;
        int border_gap = 50;
        int lives = 3;
        float minutes = 0;

        void HandleInput(float dt);
        void ClampPlayerPosition();
        void DeleteOutOfBorderProjectiles();
    public:
        Game(Rectangle InitBorder, Vector2 InitStartPoint);
        ~Game();
        void Update(float dt);
        void Draw();
};
