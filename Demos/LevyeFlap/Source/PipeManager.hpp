
#pragma once

#include <raylib.h>

#include <Levye/Assets/Assets.hpp>
#include <vector>

#include "Bird.hpp"

struct PipePair {
  float x = 0.0f;
  float gapY = 0.0f;
  bool scored = false;
};

class PipeManager {
 public:
  PipeManager();
  void Update(float deltaTime);
  void Draw() const;
  void Reset();

  bool CheckCollision(const Bird& bird) const;
  int CollectScore(const Bird& bird);
  void SetDifficulty(int score);

 private:
  void SpawnPipe();

  std::vector<PipePair> m_Pipes;
  float m_SpawnTimer = 0.0f;
  float m_CurrentSpeed = PipeSpeed;
  float m_CurrentSpawnInterval = SpawnInterval;

  static constexpr float ScreenWidth = 720.0f;
  static constexpr float GroundY = 1150.0f;
  static constexpr float PipeWidth = 110.0f;
  static constexpr float GapHeight = 310.0f;
  static constexpr float PipeSpeed = 190.0f;
  static constexpr float SpawnInterval = 2.1f;

  Levye::AssetHandle m_PipeTexture;
};
