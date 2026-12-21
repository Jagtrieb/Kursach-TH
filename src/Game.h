#pragma once
#include "raylib.h"
#include "characters/Character.h"
#include "projectiles/projectile.h"
#include "FallingObject.h"
#include "figures/Clock.h"
#include <memory>
#include <vector>

struct GameTextures{
    Texture2D player{};
    Texture2D basic_enemy{};
    Texture2D shooter_enemy{};
    Texture2D background{};

    void Load();
    void UnLoad();
};

class Game{
    private:
        Rectangle game_border;
        Vector2 start_point;
        PlayerStats stats;
        Player player;
        Clock clock;
        static constexpr double stage_duration = 30.0;
        static constexpr double game_duration = 3 * stage_duration;
        double elapsed = 0.0;
        std::vector<std::unique_ptr<Enemy>> enemies;
        std::vector<std::unique_ptr<Projectile>> player_projectiles;
        std::vector<std::unique_ptr<Projectile>> enemy_projectiles;
        std::vector<std::unique_ptr<FallingObject>> bonuses;
        GameTextures textures;
        float border_gap = 50.0f;
        float spawn_counter = 0.0f;
        int spawn_number = 0;
        static constexpr int hit_penalty = 100;

        void HandleInput(float dt);
        void PlayerShoot();
        void ClampPlayerPosition();
        int GetStage() const;
        void SpawnEnemy();
        void UpdateEnemies(float dt);
        void HandleCollisions();
        bool OutOfBorder(Vector2 pos) const;
        void DropBonus(Vector2 pos);
        void DrawBackground() const;
        void DrawPanel();
        void Restart();
    public:
        Game(Rectangle InitBorder, Vector2 InitStartPoint);
        ~Game();
        void Update(float dt);
        void Draw();
};
