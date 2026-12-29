
#include "Tree.hpp"

#include <raylib.h>

Tree::Tree() { Reset(); }

void Tree::Reset() {
  m_Branches.fill(Side::None);

  for (int i = 3; i < SegmentCount; ++i) {
    m_Branches[i] = GenerateBranch(m_Branches[i - 1]);
  }
}

std::uint32_t Tree::NextRandom() {
  m_Seed = m_Seed * 1664525u + 1013904223u;
  return m_Seed;
}

Tree::Side Tree::GenerateBranch(Side previous) {
  const auto value = NextRandom() % 100;

  // A branch cannot immediately switch to the opposite side.
  if (previous == Side::Left) return value < 55 ? Side::Left : Side::None;

  if (previous == Side::Right) return value < 55 ? Side::Right : Side::None;

  if (value < 30) return Side::Left;

  if (value < 60) return Side::Right;

  return Side::None;
}

void Tree::Chop() {
  for (int i = 0; i < SegmentCount - 1; ++i) {
    m_Branches[i] = m_Branches[i + 1];
  }

  m_Branches[SegmentCount - 1] = GenerateBranch(m_Branches[SegmentCount - 2]);
}

Tree::Side Tree::GetBottomBranch() const { return m_Branches[0]; }

Tree::Side Tree::GetBranch(int index) const {
  if (index < 0 || index >= SegmentCount) return Side::None;

  return m_Branches[index];
}

void Tree::LoadAssets() {
  m_TreeTexture = Levye::Assets::LoadTexture("Textures/Timber/tree.png");
  m_TrunkTexture = Levye::Assets::LoadTexture("Textures/Timber/log.png");
  m_BranchTexture = Levye::Assets::LoadTexture("Textures/Timber/branch.png");

  if (!m_TreeTexture.IsValid() || !m_TrunkTexture.IsValid() || !m_BranchTexture.IsValid()) {
    Levye::Log::Error("Failed to load TimberMan tree textures");
  }

  m_Shader = Levye::Assets::LoadShader(nullptr, "Shaders/tree.fs");

  if (!m_Shader.IsValid()) {
    Levye::Log::Error("Shader loading failed");
  }
}

void Tree::Draw() const {
  constexpr float centerX = 640.0f;
  constexpr float segmentHeight = 80.0f;
  constexpr float bottomY = 610.0f;
  constexpr float trunkWidth = 110.0f;
  constexpr float branchWidth = 145.0f;
  constexpr float branchHeight = 45.0f;

  const Texture2D* trunk = Levye::Assets::GetTexture(m_TrunkTexture);

  const Texture2D* branch = Levye::Assets::GetTexture(m_BranchTexture);

  const Shader* shader = Levye::Assets::GetShader(m_Shader);

  if (shader) {
    const int location = GetShaderLocation(*shader, "time");

    SetShaderValue(*shader, location, &m_ShaderTime, SHADER_UNIFORM_FLOAT);

    BeginShaderMode(*shader);
  }

  for (int i = 0; i < SegmentCount; ++i) {
    const float y = bottomY - i * segmentHeight;

    // Draw trunk segment.
    if (trunk) {
      DrawTexturePro(
          *trunk,
          Rectangle{0.0f, 0.0f, static_cast<float>(trunk->width),
                    static_cast<float>(trunk->height)},
          Rectangle{centerX - trunkWidth / 2.0f, y - segmentHeight, trunkWidth, segmentHeight},
          Vector2{0.0f, 0.0f}, 0.0f, WHITE);
    }

    if (!branch) continue;

    const Rectangle source{0.0f, 0.0f, -static_cast<float>(branch->width),
                           static_cast<float>(branch->height)};

    switch (m_Branches[i]) {
      case Side::Left:
        DrawTexturePro(*branch, source,
                       Rectangle{centerX - trunkWidth / 2.0f - branchWidth, y - 60.0f, branchWidth,
                                 branchHeight},
                       Vector2{0.0f, 0.0f}, 0.0f, WHITE);
        break;

      case Side::Right:
        DrawTexturePro(
            *branch,
            Rectangle{static_cast<float>(branch->width), 0.0f, static_cast<float>(branch->width),
                      static_cast<float>(branch->height)},
            Rectangle{centerX + trunkWidth / 2.0f, y - 60.0f, branchWidth, branchHeight},
            Vector2{0.0f, 0.0f}, 0.0f, WHITE);
        break;

      case Side::None:
        break;
    }
  }

  if (shader) {
    EndShaderMode();
  }
}

void Tree::Update(float deltaTime) { m_ShaderTime += deltaTime; }
