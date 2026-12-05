#pragma once

#define SCREEN_W 1280
#define SCREEN_H 1000
#define FPS 60
#define CAM_SCROLL_SPEED 60.f

// Enemies config
#define ENEMY_MOVE_SPEED 100.0f

#define TOTAL_ENEMIES 100
#define ENEMIES_PER_WAVE 10
#define ENEMY_SPAWN_INTERVAL 0.5f
#define ENEMY_SPAWN_DELAY 2.0f
#define ENEMY_MAX_HEALTH 30
#define ENEMY_HIT_DURATION 0.15f

// Player config
#define PLAYER_MOVE_SPEED 350.0f
#define PLAYER_MAX_HEALTH 100
#define PLAYER_RADIUS 12.0f
#define PLAYER_ORIPOS SCREEN_W * 0.5f, SCREEN_H * 0.8f
#define PLAYER_ATTACK_SCORE 50
#define PLAYER_HIT_DURATION 0.15f


// Player projectile config
#define PLAYER_FIRE_INTERVAL 0.2f
#define PLAYER_PROJECTILE_SPEED 400.0f

#define PROJECTILE_WIDTH 6.0f
#define PROJECTILE_HEIGHT 20.0f

#define PLAYER_PROJECTILE_DAMAGE 10
#define ENEMY_PROJECTILE_DAMAGE 10

// Enemy collision config
#define ENEMY_RADIUS 32.0f

// Collision damage
#define ENEMY_CONTACT_DAMAGE 20