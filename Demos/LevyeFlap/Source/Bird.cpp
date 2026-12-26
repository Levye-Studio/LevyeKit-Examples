#include "Bird.hpp"

#include <Levye/Assets/Assets.hpp>
#include <algorithm>

Bird::Bird(float x, float y) : m_StartPosition{x, y}, m_Position{x, y} {
  m_Sprite = Levye::Assets::LoadTexture("Textures/bird.png");
}

void Bird::Update(float dt) {
  // Prevent huge movement jumps after Android resumes.
  dt = std::clamp(dt, 0.0f, 0.05f);

  m_VelocityY += Gravity * dt;
  m_Position.y += m_VelocityY * dt;

  // Nose up when rising, nose down when falling.
  const float targetRotation = std::clamp(m_VelocityY * 0.10f, -35.0f, 85.0f);

  m_Rotation += (targetRotation - m_Rotation) * std::min(1.0f, dt * 9.0f);

  // Ceilling
  if (m_Position.y < m_Radius) {
    m_Position.y = m_Radius;
    m_VelocityY = 0.0f;
  }

  // Ground
  if (m_Position.y > GroundY - m_Radius) {
    m_Position.y = GroundY - m_Radius;
    m_VelocityY = 0.0f;
  }
}

void Bird::Flap() { m_VelocityY = FlapStrength; }

void Bird::Draw() const {
  const Texture2D* texture = Levye::Assets::GetTexture(m_Sprite);

  if (!texture || texture->id == 0) return;

  // First frame of the sprite sheet.
  const Rectangle source = {0.0f, 0.0f, 96.0f, 32.0f};

  // Center the sprite around the bird's physics position.
  const Rectangle destination = {m_Position.x, m_Position.y, 96.0f, 32.0f};
  // const Rectangle destination = {m_Position.x, m_Position.y, 48.0f, 48.0f};

  const Vector2 origin = {48.0f, 16.0f};

  DrawTexturePro(*texture, source, destination, origin, m_Rotation, WHITE);
}

void Bird::Reset() {
  m_Position = m_StartPosition;
  m_VelocityY = 0.0f;
  m_Rotation = 0.0f;
}

Vector2 Bird::GetPosition() const { return m_Position; }

float Bird::GetRadius() const { return m_Radius; }

float Bird::GetRotation() const { return m_Rotation; }

float Bird::GetVelocityY() const { return m_VelocityY; }
