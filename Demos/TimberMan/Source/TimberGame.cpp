
#include "TimberGame.hpp"

#include <Levye/LevyeKit.hpp>
#include <algorithm>

void TimberGame::Initialize() {
  // Input bindings belong to initialization, not Reset().
  Levye::Input::BindKey("ChopLeft", KEY_A);
  Levye::Input::BindKey("ChopLeft", KEY_LEFT);

  Levye::Input::BindKey("ChopRight", KEY_D);
  Levye::Input::BindKey("ChopRight", KEY_RIGHT);

  Levye::Input::BindKey("ToggleMusic", KEY_M);
  Levye::Input::BindKey("MuteMusic", KEY_N);

  m_Tree.LoadAssets();
  m_Player.LoadAssets();
#ifdef TIMBERMAN_LOCAL_MEDIA
  LoadFonts();
  LoadMusic();
  LoadAudio();
#endif

  Reset();
}

void TimberGame::Reset() {
  m_Tree.Reset();
  m_Player.Reset();

  m_Score = 0;
  m_TimeLeft = MaxTime;
  m_Started = false;
  m_GameOver = false;
}

void TimberGame::Chop(Tree::Side side) {
  if (m_GameOver) {
    Reset();
    return;
  }

  m_Started = true;

  m_Tree.Chop();
  ++m_Score;

  if (m_ChopSound.IsValid()) Levye::Audio::PlaySound(m_ChopSound);

  m_TimeLeft = std::min(MaxTime, m_TimeLeft + 0.22f);

  if (m_Tree.GetBottomBranch() == side) {
    m_GameOver = true;
    if (m_DeathSound.IsValid()) Levye::Audio::PlaySound(m_DeathSound);
  }
}

void TimberGame::LoadFonts() {
  constexpr const char* path = "Fonts/KOMIKAP_.ttf";

  m_ScoreFont = Levye::Assets::LoadFont(path, 40);
  m_TitleFont = Levye::Assets::LoadFont(path, 72);
}

void TimberGame::LoadAudio() {
  m_ChopSound = Levye::Audio::LoadSound("Sounds/chop.wav");
  m_DeathSound = Levye::Audio::LoadSound("Sounds/death.wav");
  m_TimeoutSound = Levye::Audio::LoadSound("Sounds/out_of_time.wav");

  if (m_ChopSound.IsValid()) Levye::Audio::SetSoundVolume(m_ChopSound, 0.5f);
  if (m_DeathSound.IsValid()) Levye::Audio::SetSoundVolume(m_DeathSound, 0.7f);
  if (m_TimeoutSound.IsValid()) Levye::Audio::SetSoundVolume(m_TimeoutSound, 0.7f);
}

void TimberGame::LoadMusic() {
  m_BackgroundMusic = Levye::Audio::LoadMusic("Music/background.ogg");

  if (!m_BackgroundMusic.IsValid()) return;

  Levye::Audio::SetMusicVolume(m_BackgroundMusic, 0.5f);
  Levye::Audio::PlayMusic(m_BackgroundMusic);
}

void TimberGame::UpdateMusic() {
  if (!m_BackgroundMusic.IsValid()) return;

  if (Levye::Input::IsPressed("ToggleMusic")) {
    m_MusicPaused = !m_MusicPaused;

    if (m_MusicPaused) {
      Levye::Audio::PauseMusic(m_BackgroundMusic);
      Levye::Log::Info("Music paused");
    } else {
      Levye::Audio::ResumeMusic(m_BackgroundMusic);
      Levye::Log::Info("Music resumed");
    }
  }

  if (Levye::Input::IsPressed("MuteMusic")) {
    m_MusicMuted = !m_MusicMuted;

    Levye::Audio::SetMusicVolume(m_BackgroundMusic, m_MusicMuted ? 0.0f : 0.5f);

    Levye::Log::Info(m_MusicMuted ? "Music muted" : "Music unmuted");
  }
}

void TimberGame::Update(float deltaTime) {
  UpdateMusic();
  m_Player.Update(deltaTime);

  if (m_Player.HasChopped()) Chop(m_Player.GetSide());

  if (m_Started && !m_GameOver) {
    m_TimeLeft -= deltaTime;

    if (m_TimeLeft <= 0.0f) {
      m_TimeLeft = 0.0f;
      m_GameOver = true;

      if (m_TimeoutSound.IsValid()) Levye::Audio::PlaySound(m_TimeoutSound);
    }
  }

  m_Tree.Update(deltaTime);
}

void TimberGame::Draw() const {
  ClearBackground(Color{12, 18, 24, 255});

  DrawRectangle(0, 645, 1280, 75, Color{24, 44, 42, 255});

  m_Tree.Draw();
  m_Player.Draw();

  DrawText("TIMBER//MAN", 40, 30, 34, RAYWHITE);

  const Font defaultFont = GetFontDefault();
  const Font* scoreFont = m_ScoreFont.IsValid() ? Levye::Assets::GetFont(m_ScoreFont) : nullptr;
  if (!scoreFont) scoreFont = &defaultFont;

  if (scoreFont) {
    DrawTextEx(*scoreFont, TextFormat("SCORE: %i", m_Score), Vector2{30.0f, 80.0f}, 40.0f, 2.0f,
               RED);
  }

  DrawRectangle(40, 140, 360, 18, Color{50, 55, 65, 255});

  DrawRectangle(40, 140, static_cast<int>(360.0f * m_TimeLeft / MaxTime), 18,
                Color{240, 175, 55, 255});

  if (!m_Started && !m_GameOver) {
    DrawText("PRESS A OR D TO CHOP", 420, 280, 28, RAYWHITE);
  }

  if (m_GameOver) {
    const Font* titleFont = m_TitleFont.IsValid() ? Levye::Assets::GetFont(m_TitleFont) : nullptr;
    if (!titleFont) titleFont = &defaultFont;

    if (titleFont) {
      constexpr const char* message = "GAME OVER";

      const Vector2 size = MeasureTextEx(*titleFont, message, 72.0f, 2.0f);

      DrawTextEx(*titleFont, message, Vector2{(1280.0f - size.x) / 2.0f, 250.0f}, 72.0f, 2.0f, RED);
    }
  }

#ifdef LEVYE_WITH_IMGUI
  if (Levye::ImGuiModule::IsAvailable()) {
    // Keep the optional diagnostic panel away from the gameplay HUD.
    ImGui::SetNextWindowPos(ImVec2(420.0f, 20.0f), ImGuiCond_FirstUseEver);
    ImGui::Begin("Debug", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::Text("FPS: %d", GetFPS());
    ImGui::End();
  }
#endif
}
