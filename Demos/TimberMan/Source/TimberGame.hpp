
#pragma once

#include "Player.hpp"
#include "Tree.hpp"

class TimberGame {
 public:
  void Initialize();
  void Reset();
  void Update(float deltaTime);
  void Draw() const;

 private:
  void Chop(Tree::Side side);
  void LoadAudio();
  void LoadMusic();
  void UpdateMusic();
  void LoadFonts();

  Levye::AssetHandle m_ChopSound{};
  Levye::AssetHandle m_DeathSound{};
  Levye::AssetHandle m_TimeoutSound{};
  Levye::AssetHandle m_BackgroundMusic{};

  Levye::AssetHandle m_ScoreFont{};
  Levye::AssetHandle m_TitleFont{};

  Tree m_Tree;
  Player m_Player;

  int m_Score = 0;
  float m_TimeLeft = 8.0f;

  bool m_Started = false;
  bool m_GameOver = false;
  bool m_MusicPaused = false;
  bool m_MusicMuted = false;

  static constexpr float MaxTime = 8.0f;
};
