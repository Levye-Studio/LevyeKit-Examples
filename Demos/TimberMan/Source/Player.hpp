
#pragma once

#include <Levye/LevyeKit.hpp>

#include "Tree.hpp"

class Player {
 public:
  Player();

  void Reset();
  void Update(float deltaTime);
  void Draw() const;

  [[nodiscard]] Tree::Side GetSide() const;
  [[nodiscard]] bool HasChopped() const;

  void LoadAssets();

 private:
  Tree::Side m_side = Tree::Side::Left;
  bool m_chopped = false;
  float m_chopAnimation = 0.0f;

  Levye::AssetHandle m_PlayerTexture{};
  Levye::AssetHandle m_AxeTexture{};
  Levye::AssetHandle m_RipTexture{};
};
