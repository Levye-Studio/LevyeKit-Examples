#pragma once

#include <raylib.h>

#include <Levye/Assets/AssetHandle.hpp>

class Bird {
 public:
  Bird(float x, float y);

  void Update(float dt);
  void Draw() const;

  void Flap();
  void Reset();

  Vector2 GetPosition() const;
  float GetRadius() const;
  float GetRotation() const;
  float GetVelocityY() const;

 private:
  Vector2 m_StartPosition{};
  Vector2 m_Position{};

  float m_VelocityY = 0.0f;
  float m_Radius = 24.0f;
  float m_Rotation = 0.0f;

  static constexpr float Gravity = 1500.0f;
  static constexpr float FlapStrength = -480.0f;
  static constexpr float GroundY = 1150.0f;

  Levye::AssetHandle m_Sprite;
};
