
#include "PipeManager.hpp"

#include <algorithm>
#include <random>

namespace {
float RandomGapY() {
  static std::mt19937 rng{std::random_device{}()};
  static std::uniform_real_distribution<float> distribution(310.0f, 800.0f);
  return distribution(rng);
}

bool CircleRectCollision(Vector2 center, float radius, Rectangle rect) {
  const float closestX = std::clamp(center.x, rect.x, rect.x + rect.width);
  const float closestY = std::clamp(center.y, rect.y, rect.y + rect.height);

  const float dx = center.x - closestX;
  const float dy = center.y - closestY;

  return dx * dx + dy * dy <= radius * radius;
}
}  // namespace

PipeManager::PipeManager() { m_PipeTexture = Levye::Assets::LoadTexture("Textures/pipe.png"); }

void PipeManager::SpawnPipe() { m_Pipes.push_back({ScreenWidth, RandomGapY(), false}); }

void PipeManager::Update(float deltaTime) {
  deltaTime = std::clamp(deltaTime, 0.0f, 0.05f);

  m_SpawnTimer += deltaTime;

  while (m_SpawnTimer >= SpawnInterval) {
    m_SpawnTimer -= SpawnInterval;
    SpawnPipe();
  }

  for (auto& pipe : m_Pipes) {
    pipe.x -= PipeSpeed * deltaTime;
  }

  std::erase_if(m_Pipes, [](const PipePair& pipe) { return pipe.x + PipeWidth < 0.0f; });
}

void PipeManager::Draw() const {
  const Texture2D* texture = Levye::Assets::GetTexture(m_PipeTexture);

  if (!texture || texture->id == 0) return;

  for (const auto& pipe : m_Pipes) {
    const float topHeight = pipe.gapY - GapHeight * 0.5f;
    const float bottomY = pipe.gapY + GapHeight * 0.5f;

    // Repeat the texture vertically rather than stretch it.
    const Rectangle topDestination = {pipe.x, 0.0f, PipeWidth, topHeight};

    const Rectangle bottomDestination = {pipe.x, bottomY, PipeWidth, GroundY - bottomY};

    // Draw the top pipe upside down.
    DrawTexturePro(
        *texture,
        {0.0f, 0.0f, static_cast<float>(texture->width), -static_cast<float>(texture->height)},
        topDestination, {0.0f, 0.0f}, 0.0f, WHITE);

    DrawTexturePro(
        *texture,
        {0.0f, 0.0f, static_cast<float>(texture->width), static_cast<float>(texture->height)},
        bottomDestination, {0.0f, 0.0f}, 0.0f, WHITE);
  }
}

bool PipeManager::CheckCollision(const Bird& bird) const {
  const Vector2 position = bird.GetPosition();
  const float radius = bird.GetRadius();

  for (const auto& pipe : m_Pipes) {
    const float topHeight = pipe.gapY - GapHeight * 0.5f;
    const float bottomY = pipe.gapY + GapHeight * 0.5f;

    const Rectangle top = {pipe.x, 0.0f, PipeWidth, topHeight};
    const Rectangle bottom = {pipe.x, bottomY, PipeWidth, GroundY - bottomY};

    if (CircleRectCollision(position, radius, top) ||
        CircleRectCollision(position, radius, bottom)) {
      return true;
    }
  }

  return false;
}

int PipeManager::CollectScore(const Bird& bird) {
  int points = 0;

  for (auto& pipe : m_Pipes) {
    if (!pipe.scored && pipe.x + PipeWidth < bird.GetPosition().x) {
      pipe.scored = true;
      ++points;
    }
  }

  return points;
}

void PipeManager::SetDifficulty(int score) {
  const int level = std::max(0, score / 5);

  m_CurrentSpeed = std::min(190.0f + level * 18.0f, 310.0f);

  m_CurrentSpawnInterval = std::max(2.1f - level * 0.08f, 1.6f);
}

void PipeManager::Reset() {
  m_Pipes.clear();
  m_SpawnTimer = 0.0f;
  m_CurrentSpeed = PipeSpeed;
  m_CurrentSpawnInterval = SpawnInterval;
}
