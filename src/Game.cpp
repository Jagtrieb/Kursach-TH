#include "Game.h"
#include "characters/Character.h"
#include "projectiles/projectile.h"
#include "raylib.h"
#include <algorithm>
#include <cmath>
#include <memory>

constexpr float angle_table[3][3]= {
    {135.0f, 90.0f, 45.0f},
    {180.0f, -1.0f, 0.0f},
    {225.0f, 270.0f, 315.0f}
};


static Texture2D LoadGameTexture(const char* path){
    if (!FileExists(path)) path = TextFormat("%s../%s", GetApplicationDirectory(), path);
    if (!FileExists(path)) return {};
    return LoadTexture(path);
}

void GameTextures::Load(){
    player = LoadGameTexture("assets/textures/player-72.png");
    basic_enemy = LoadGameTexture("assets/textures/basic-enemy.png");
    shooter_enemy = LoadGameTexture("assets/textures/shooter-enemy.png");
    background = LoadGameTexture("assets/textures/background.png");
    if (IsTextureValid(background)) SetTextureFilter(background, TEXTURE_FILTER_BILINEAR);
}

void GameTextures::UnLoad(){
    if (IsTextureValid(player)) UnloadTexture(player);
    if (IsTextureValid(basic_enemy)) UnloadTexture(basic_enemy);
    if (IsTextureValid(shooter_enemy)) UnloadTexture(shooter_enemy);
    if (IsTextureValid(background)) UnloadTexture(background);
}

//################################ GAME ################################

Game::Game(Rectangle InitBorder, Vector2 InitStartPoint):
    game_border(InitBorder), start_point(InitStartPoint), player(start_point, stats),
    clock({game_border.x + game_border.width + game_border.x / 2, 128}, 76, 0,
          {.color = {135, 75, 38, 255}}){
    textures.Load();
    player.SetSprite(textures.player);
}

Game::~Game(){
    textures.UnLoad();
}

void Game::HandleInput(float dt){
    //Focus
    if (IsKeyDown(KEY_X)) player.Focus();
    else player.UnFocus();

    //Движение
    int horizontal_direction = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT) + 1;
    int vertical_direction = IsKeyDown(KEY_DOWN) - IsKeyDown(KEY_UP) + 1;
    float direction = angle_table[vertical_direction][horizontal_direction];
    if (direction != -1.0f){
        player.Move(direction, dt);
        ClampPlayerPosition();
    }

    // Стрельба
    if (IsKeyDown(KEY_Z) && player.TryShoot()) PlayerShoot();
}

void Game::PlayerShoot(){
    Vector2 pos = player.GetPosition();
    Style style = {.color = SKYBLUE, .fill = true};
    int count = player.GetShotCount();

    if (count == 2){
        Vector2 left = {pos.x - 10, pos.y};
        Vector2 right = {pos.x + 10, pos.y};
        player_projectiles.push_back(std::make_unique<RoundBullet>(left, 90.0f, style));
        player_projectiles.push_back(std::make_unique<RoundBullet>(right, 90.0f, style));
        return;
    }

    player_projectiles.push_back(std::make_unique<RoundBullet>(pos, 90.0f, style));
    if (count == 3){
        player_projectiles.push_back(std::make_unique<RoundBullet>(pos, 80.0f, style));
        player_projectiles.push_back(std::make_unique<RoundBullet>(pos, 100.0f, style));
    }
}

void Game::ClampPlayerPosition(){
    Vector2 player_pos = player.GetPosition();
    player_pos.x = std::clamp(player_pos.x, game_border.x, game_border.x + game_border.width);
    player_pos.y = std::clamp(player_pos.y, game_border.y, game_border.y + game_border.height);
    player.SetPosition(player_pos);
}

//##################### ENEMIES ##########################
int Game::GetStage() const{
    return std::min(3, 1 + (int)(elapsed / stage_duration));
}

void Game::SpawnEnemy(){
    int stage = GetStage();
    bool spawn_shooter = (stage == 2 && spawn_number % 3 == 0)
                      || (stage == 3 && spawn_number % 3 != 2);
    spawn_number++;
    float top = game_border.y - 20.0f;
    if (spawn_shooter){
        // На третьей стадии между прежними позициями открываются ещё четыре.
        int lanes = stage == 2 ? 3 : 7;
        for (int i = 0; i < lanes; i++){
            int lane = ((spawn_number - 1) / 3 + i) % lanes + 1;
            Vector2 pos = {game_border.x + game_border.width * lane / (lanes + 1), top};
            bool occupied = false;
            for (const auto& enemy : enemies){
                if (enemy->GetPosition().x == pos.x) occupied = true;
            }
            if (!occupied){
                enemies.push_back(std::make_unique<ShooterEnemy>(pos));
                enemies.back()->SetSprite(textures.shooter_enemy);
                return;
            }
        }
    }

    // Оставляем по краям место для зигзага.
    float x = game_border.x + game_border.width / 2;
    if (spawn_number > 1 && game_border.width > 128){
        x = game_border.x + GetRandomValue(64, (int)game_border.width - 64);
    }
    enemies.push_back(std::make_unique<BasicEnemy>(Vector2{x, top}));
    enemies.back()->SetSprite(textures.basic_enemy);
}

void Game::UpdateEnemies(float dt){
    spawn_counter -= dt;
    if (spawn_counter <= 0.0f){
        SpawnEnemy();
        spawn_counter = 1.5f;
    }
    for (const auto& enemy : enemies){
        enemy->Update(dt);
        if (enemy->HasShot()){
            Vector2 pos = enemy->GetPosition();
            float direction = 270.0f;
            if (GetStage() == 3){
                Vector2 target = player.GetPosition();
                // Экранная ось Y направлена вниз, а угол пули отсчитывается против часовой.
                direction = std::atan2(pos.y - target.y, target.x - pos.x) * RAD2DEG;
            }
            Style style = {.color = ORANGE, .fill = true};
            auto bullet = std::make_unique<RoundBullet>(pos, direction, style);
            bullet->SetHitValue(hit_penalty);
            bullet->SetSpeed(160.0f);
            bullet->SetSize(7);
            enemy_projectiles.push_back(std::move(bullet));
        }
    }
}

//##################### COLLISIONS ##########################
bool Game::OutOfBorder(Vector2 pos) const{
    return pos.x < game_border.x - border_gap || pos.x > game_border.x + game_border.width + border_gap
        || pos.y < game_border.y - border_gap || pos.y > game_border.y + game_border.height + border_gap;
}

void Game::DropBonus(Vector2 pos){
    if (GetRandomValue(0, 1) == 0) bonuses.push_back(std::make_unique<ScorePickup>(pos));
    else bonuses.push_back(std::make_unique<PowerPickup>(pos));
}

void Game::HandleCollisions(){
    // Одна пуля поражает только одного живого противника.
    std::erase_if(player_projectiles, [this](const auto& proj){
        for (const auto& enemy : enemies){
            if (!enemy->IsAlive()) continue;
            if (proj->Hits(enemy->GetPosition(), enemy->GetHitboxR())){
                proj->onHit(*enemy);
                return true;
            }
        }
        return OutOfBorder(proj->GetPosition());
    });

    std::erase_if(enemies, [this](const auto& enemy){
        if (!enemy->IsAlive()){
            DropBonus(enemy->GetPosition());
            return true;
        }
        if (CheckCollisionCircles(player.GetPosition(), player.GetHitboxR(),
                                  enemy->GetPosition(), enemy->GetHitboxR())){
            player.BeingHit(hit_penalty);
        }
        return OutOfBorder(enemy->GetPosition());
    });

    std::erase_if(enemy_projectiles, [this](const auto& proj){
        if (proj->Hits(player.GetPosition(), player.GetHitboxR())){
            proj->onHit(player);
            return true;
        }
        return OutOfBorder(proj->GetPosition());
    });

    std::erase_if(bonuses, [this](const auto& bonus){
        Rectangle bounds = bonus->GetBounds();
        if (CheckCollisionCircleRec(player.GetPosition(), player.GetHitboxR(), bounds)){
            bonus->OnCollision(player);
            return true;
        }
        return bounds.y > game_border.y + game_border.height;
    });
}

//##################### GAME LOOP ##########################
void Game::Restart(){
    enemies.clear();
    player_projectiles.clear();
    enemy_projectiles.clear();
    bonuses.clear();
    elapsed = 0.0;
    clock.UpdateHands(0.0f);
    spawn_counter = 0.0f;
    spawn_number = 0;
    player.Reset(start_point);
}

void Game::Update(float dt){
    if (stats.lives == 0 || elapsed >= game_duration){
        if (IsKeyPressed(KEY_R)) Restart();
        return;
    }
    int previous_stage = GetStage();
    elapsed = std::min(game_duration, elapsed + dt);
    clock.UpdateHands((float)(60.0 * elapsed / game_duration));
    if (elapsed >= game_duration) return;
    if (GetStage() != previous_stage){
        spawn_number = 0;
        spawn_counter = 0.0f;
    }

    player.Update(dt);
    HandleInput(dt);
    UpdateEnemies(dt);
    for (const auto& proj : player_projectiles) proj->Update(dt);
    for (const auto& proj : enemy_projectiles) proj->Update(dt);
    for (const auto& bonus : bonuses) bonus->Update(dt);
    HandleCollisions();
}

void Game::DrawBackground() const{
    Texture2D bg = textures.background;
    if (!IsTextureValid(bg)) return;
    // Вписываем в текстуру прямоугольник с пропорциями поля и берём его из центра.
    float scale = std::max(game_border.width / bg.width, game_border.height / bg.height);
    float w = game_border.width / scale;
    float h = game_border.height / scale;
    Rectangle src = {(bg.width - w) / 2, (bg.height - h) / 2, w, h};
    DrawTexturePro(bg, src, game_border, {0, 0}, 0, WHITE);
}

void Game::Draw(){
    BeginScissorMode((int)game_border.x, (int)game_border.y, (int)game_border.width, (int)game_border.height);
    DrawBackground();
    for (const auto& proj : player_projectiles) proj->Draw();
    for (const auto& enemy : enemies) enemy->Draw();
    player.Draw();
    for (const auto& bonus : bonuses) bonus->Draw();
    for (const auto& proj : enemy_projectiles) proj->Draw();
    if (stats.lives == 0 || elapsed >= game_duration){
        DrawRectangleRec(game_border, Fade(BLACK, 0.8f));
        int x = (int)(game_border.x + game_border.width / 2);
        int y = (int)(game_border.y + game_border.height / 2);
        const char* result = stats.lives == 0 ? "GAME OVER" : "VICTORY";
        DrawText(result, x - MeasureText(result, 36) / 2, y - 32, 36, WHITE);
        DrawText("R - Restart", x - MeasureText("R - Restart", 18) / 2, y + 20, 18, WHITE);
    }
    EndScissorMode();
    DrawPanel();
}

void Game::DrawPanel(){
    int left = (int)game_border.x;
    int right = (int)(game_border.x + game_border.width);
    int center = right + left / 2;
    DrawLine(left - 1, 0, left - 1, GetScreenHeight(), GRAY);
    DrawLine(right, 0, right, GetScreenHeight(), GRAY);

    DrawText("Score", 24, 58, 24, LIGHTGRAY);
    DrawText(TextFormat("%06d", stats.score), 24, 94, 36, WHITE);
    DrawText("Lives", 24, 188, 20, LIGHTGRAY);
    DrawText(TextFormat("%d", stats.lives), 116, 188, 20, WHITE);
    DrawText("Power", 24, 226, 20, LIGHTGRAY);
    DrawText(TextFormat("%d", player.GetPower()), 116, 226, 20, WHITE);
    DrawText("Shot", 24, 264, 20, LIGHTGRAY);
    const char* modes[] = {"Single", "Double", "Fan"};
    DrawText(modes[player.GetShotCount() - 1], 116, 264, 20, WHITE);

    DrawRectangle(24, 472, 18, 18, BLUE);
    DrawText(TextFormat("+%d score", ScorePickup::value), 54, 472, 20, WHITE);
    DrawRectangle(24, 508, 18, 18, RED);
    DrawText("+1 power", 54, 508, 20, WHITE);

    clock.Draw();
    int stage = GetStage();
    int remaining = (int)std::ceil(stage * stage_duration - elapsed);
    const char* title = TextFormat("Stage %d", stage);
    DrawText(title, center - MeasureText(title, 24) / 2, 234, 24, WHITE);
    const char* timer = TextFormat("%s %02d:%02d", stage == 3 ? "Win in" : "Next in",
                                   remaining / 60, remaining % 60);
    DrawText(timer, center - MeasureText(timer, 18) / 2, 272, 18, LIGHTGRAY);

    DrawText("Arrows", right + 36, 436, 20, WHITE);
    DrawText("Move", right + 124, 436, 20, WHITE);
    DrawText("Z", right + 36, 472, 20, WHITE);
    DrawText("Shoot", right + 124, 472, 20, WHITE);
    DrawText("X", right + 36, 508, 20, WHITE);
    DrawText("Focus", right + 124, 508, 20, WHITE);
}
