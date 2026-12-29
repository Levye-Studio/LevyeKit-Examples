
#include "Player.hpp"

#include <Levye/LevyeKit.hpp>

Player::Player() {
  Levye::Input::BindKey("ChopLeft", KEY_A);
  Levye::Input::BindKey("ChopLeft", KEY_LEFT);

  Levye::Input::BindKey("ChopRight", KEY_D);
  Levye::Input::BindKey("ChopRight", KEY_RIGHT);
}

void Player::Reset() {
  m_side = Tree::Side::Left;
  m_chopped = false;
  m_chopAnimation = 0.0f;
}

void Player::Update(float deltaTime) {
  m_chopped = false;

  if (Levye::Input::IsPressed("ChopLeft")) {
    m_side = Tree::Side::Left;
    m_chopped = true;
  } else if (Levye::Input::IsPressed("ChopRight")) {
    m_side = Tree::Side::Right;
    m_chopped = true;
  }

  if (m_chopped) m_chopAnimation = 0.15f;

  if (m_chopAnimation > 0.0f) m_chopAnimation -= deltaTime;
}

Tree::Side Player::GetSide() const { return m_side; }

bool Player::HasChopped() const { return m_chopped; }

void Player::LoadAssets() {
  m_PlayerTexture = Levye::Assets::LoadTexture("Textures/Timber/player.png");
  m_AxeTexture = Levye::Assets::LoadTexture("Textures/Timber/axe.png");
  m_RipTexture = Levye::Assets::LoadTexture("Textures/Timber/rip.png");

  if (!m_PlayerTexture.IsValid() || !m_AxeTexture.IsValid() || !m_RipTexture.IsValid()) {
    Levye::Log::Error("Failed to load TimberMan player textures");
  }
}

void Player::Draw() const {
  constexpr float centerX = 640.0f;
  constexpr float groundY = 645.0f;

  constexpr float playerWidth = 80.0f;
  constexpr float playerHeight = 125.0f;

  const bool onLeft = m_side == Tree::Side::Left;

  const float x = centerX + (onLeft ? -125.0f : 125.0f);

  const Texture2D* player = Levye::Assets::GetTexture(m_PlayerTexture);

  const Texture2D* axe = Levye::Assets::GetTexture(m_AxeTexture);

  if (player) {
    DrawTexturePro(
        *player,
        Rectangle{onLeft ? 0.0f : static_cast<float>(player->width), 0.0f,
                  onLeft ? static_cast<float>(player->width) : -static_cast<float>(player->width),
                  static_cast<float>(player->height)},
        Rectangle{x - playerWidth / 2.0f, groundY - playerHeight, playerWidth, playerHeight},
        Vector2{0.0f, 0.0f}, 0.0f, WHITE);
  }

  if (axe) {
    const float axeX = x + (onLeft ? 25.0f : -25.0f);
    const float axeY = groundY - 85.0f;

    const float rotation =
        m_chopAnimation > 0.0f ? (onLeft ? -35.0f : 35.0f) : (onLeft ? 25.0f : -25.0f);

    DrawTexturePro(
        *axe,
        Rectangle{0.0f, 0.0f, static_cast<float>(axe->width), static_cast<float>(axe->height)},
        Rectangle{axeX, axeY, 65.0f, 65.0f}, Vector2{32.5f, 32.5f}, rotation, WHITE);
  }
}
