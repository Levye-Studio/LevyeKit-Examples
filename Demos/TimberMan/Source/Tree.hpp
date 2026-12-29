#pragma once

#include <Levye/LevyeKit.hpp>
#include <array>
#include <cstdint>

class Tree {
 public:
  enum class Side : std::int8_t { None = 0, Left = -1, Right = 1 };

  static constexpr int SegmentCount = 9;

  Tree();

  void Reset();
  void Chop();
  void Draw() const;
  void Update(float deltaTime);

  void LoadAssets();

  [[nodiscard]] Side GetBottomBranch() const;
  [[nodiscard]] Side GetBranch(int index) const;

 private:
  [[nodiscard]] Side GenerateBranch(Side previous);
  [[nodiscard]] std::uint32_t NextRandom();

  std::array<Side, SegmentCount> m_Branches{};
  std::uint32_t m_Seed = 12345;
  float m_ShaderTime = 0.0f;

  Levye::AssetHandle m_TreeTexture{};
  Levye::AssetHandle m_TrunkTexture{};
  Levye::AssetHandle m_BranchTexture{};
  Levye::AssetHandle m_Shader{};
};
