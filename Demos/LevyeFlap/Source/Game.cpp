#include <Levye/LevyeKit.hpp>
#include <new>

#include "Bird.hpp"
#include "PipeManager.hpp"

namespace {

enum class GamePhase { Ready, Playing, GameOver };

/**
 * @brief Persistent state owned by the generated game.
 *
 * The host owns the raw memory containing this structure, allowing the state
 * to survive compatible game-code hot reloads.
 *
 * Changing the layout of this structure while the game is running requires
 * restarting the game.
 */
struct GameState {
  Bird bird{220.0f, 500.0f};
  PipeManager pipes;

  GamePhase phase = GamePhase::Ready;
  bool wasTouching = false;
  int score = 0;

  Levye::AssetHandle background{};
  Levye::AssetHandle flapSound{};
};

/**
 * @brief Converts host-owned state memory to the game's concrete state type.
 *
 * @param state Pointer to the persistent state memory provided by LevyeKit.
 * @return Pointer to the game's persistent state.
 */
GameState* GetState(void* state) { return static_cast<GameState*>(state); }

/**
 * @brief Binds the LevyeKit host services to the game module.
 *
 * The host calls this function whenever the game module is loaded or
 * reloaded. Passing nullptr detaches the module from the host services.
 *
 * @param services Host services provided by LevyeKit, or nullptr when
 * detaching the game module.
 */
void BindServices(const Levye::HostServices* services) {
  if (services) {
    Levye::Services::Bind(services);
  } else {
    Levye::Services::Unbind();
  }
}

/**
 * @brief Constructs the game's persistent state.
 *
 * Called once when the game starts. This is not called during normal
 * hot reloads.
 *
 * @param state Host-owned memory where GameState will be constructed.
 */
void InitializeState(void* state) { new (state) GameState{}; }

/**
 * @brief Destroys the game's persistent state.
 *
 * The host releases the underlying memory after this callback returns.
 *
 * @param state Persistent game state.
 */
void DestroyState(void* state) { GetState(state)->~GameState(); }

/**
 * @brief Called once after the game module has started.
 */
void OnLoad(void* state) {
  auto* game = GetState(state);

  game->background = Levye::Assets::LoadTexture("Textures/background.png");
  game->flapSound = Levye::Audio::LoadSound("Audio/flap.wav");

  Levye::Log::Info("LevyeFlap started.");
}

/**
 * @brief Called before the current game module is replaced during hot reload.
 */
void OnBeforeReload(void* state) {
  (void)state;

  Levye::Log::Info("LevyeFlap preparing for code reload.");
}

/**
 * @brief Called after new game code has been successfully hot reloaded.
 */
void OnAfterReload(void* state) {
  (void)state;

  Levye::Log::Info("LevyeFlap code reloaded.");
}

/**
 * @brief Updates frame-based game logic.
 *
 * @param state Persistent game state.
 * @param deltaTime Scaled time elapsed since the previous frame.
 */
void OnUpdate(void* state, float deltaTime) {
  auto* game = GetState(state);

  const bool touching = Levye::Input::GetTouchCount() > 0;

  const bool tapped = touching && !game->wasTouching;
  game->wasTouching = touching;

  if (game->phase == GamePhase::Ready) {
    if (tapped) {
      game->phase = GamePhase::Playing;
      game->bird.Flap();
      Levye::Audio::PlaySound(game->flapSound);
    }
    return;
  }

  if (game->phase == GamePhase::GameOver) {
    if (tapped) {
      game->bird.Reset();
      game->pipes.Reset();
      game->score = 0;
      game->phase = GamePhase::Ready;
    }
    return;
  }

  if (tapped) {
    game->bird.Flap();

    Levye::Audio::PlaySound(game->flapSound);
  }

  game->bird.Update(deltaTime);
  game->pipes.SetDifficulty(game->score);
  game->pipes.Update(deltaTime);

  if (game->pipes.CheckCollision(game->bird) ||
      game->bird.GetPosition().y + game->bird.GetRadius() >= 1150.0f) {
    game->phase = GamePhase::GameOver;
    return;
  }

  game->score += game->pipes.CollectScore(game->bird);
}

/**
 * @brief Updates fixed-timestep simulation logic.
 *
 * @param state Persistent game state.
 * @param fixedDeltaTime Duration of the current fixed simulation step.
 */
void OnFixedUpdate(void* state, float fixedDeltaTime) {
  (void)state;
  (void)fixedDeltaTime;
}

/**
 * @brief Draws the current game frame.
 */
void OnDraw(void* state) {
  auto* game = GetState(state);

  const Color backgroundColor = {12, 17, 28, 255};
  const Color ground = {35, 48, 62, 255};
  const Color accent = {0, 220, 230, 255};

  ClearBackground(backgroundColor);

  const Texture2D* background = Levye::Assets::GetTexture(game->background);

  if (background && background->id != 0) {
    DrawTexturePro(
        *background,
        {0.0f, 0.0f, static_cast<float>(background->width), static_cast<float>(background->height)},
        {0.0f, 0.0f, 720.0f, 1280.0f}, {0.0f, 0.0f}, 0.0f, WHITE);
  }

  game->pipes.Draw();

  DrawRectangle(0, 1150, 720, 130, ground);
  DrawRectangle(0, 1150, 720, 5, accent);

  game->bird.Draw();

  DrawText(TextFormat("%d", game->score), 340, 80, 64, RAYWHITE);
  if (game->phase == GamePhase::Ready) {
    DrawText("TAP TO START", 215, 600, 34, RAYWHITE);
  }

  if (game->phase == GamePhase::GameOver) {
    DrawRectangle(0, 0, 720, 1280, Fade(BLACK, 0.65f));
    DrawText("GAME OVER", 180, 480, 52, RAYWHITE);
    DrawText("TAP TO RESTART", 205, 560, 28, SKYBLUE);
  }

  DrawText("LEVYE//FLAP", 32, 40, 36, RAYWHITE);
  DrawText("TAP TO FLAP", 32, 92, 22, GRAY);
}

/**
 * @brief Called once before the application shuts down.
 */
void OnShutdown(void* state) {
  (void)state;

  Levye::Log::Info("LevyeFlap shutting down.");
}

}  // namespace

LEVYE_GAME_EXPORT
const Levye::GameAPI* GetGameAPI() {
  static const Levye::GameAPI api = {.version = Levye::GAME_API_VERSION,

                                     .BindServices = BindServices,

                                     .OnLoad = OnLoad,

                                     .OnBeforeReload = OnBeforeReload,
                                     .OnAfterReload = OnAfterReload,

                                     .OnUpdate = OnUpdate,
                                     .OnFixedUpdate = OnFixedUpdate,
                                     .OnDraw = OnDraw,
                                     .OnShutdown = OnShutdown,

                                     .InitializeState = InitializeState,
                                     .DestroyState = DestroyState,

                                     .stateSize = sizeof(GameState)};

  return &api;
}
