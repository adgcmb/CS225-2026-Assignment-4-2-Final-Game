#include <AEEngine.h>
#include <imgui/imgui.h>
#include "Level 1.h"
#include "../Player.hh"
#include "../Enemy.hh"
#include "../EnemySpawner.hh"
#include "../EventManager.hh"
#include "../CollisionEventManager.hh"
#include "../EnemyPool.hh"
#include "../BulletSpawner.hh"
#include <vector>
#include <cstdlib>
#include <algorithm>
#include <memory>

static bool gameOver = false;

static EventManager eventManager;

static std::unique_ptr<CollisionEventManager> collisionManager;
static std::shared_ptr<Player> player;

static std::vector<std::unique_ptr<Enemy>> enemies;
static std::vector<std::unique_ptr<Bullet>> bullets;

static float shootTimer = 0.0f;
static float shootInterval = 0.2f;

static float spawnTimer = 0.0f;
static float spawnInterval = 1.0f;

static int currentLevel = 1;

static float levelTimer = 0.0f;
static float levelDuration = 30.0f;

static bool victory = false;

int mode = 0;

bool ShowFrameworkMenu();


static void StartLevel(int level)
{
	currentLevel = level;

	levelTimer = 0.0f;
	spawnTimer = 0.0f;
	shootTimer = 0.0f;

	bullets.clear();

	// Deactivate all enemies
	std::for_each(enemies.begin(), enemies.end(),
		[](const auto& enemy)
		{
			enemy->deactivate();
		}
	);

	// Level difficulty
	if (currentLevel == 1)
	{
		spawnInterval = 1.0f;

		std::for_each(enemies.begin(), enemies.end(),
			[](const auto& enemy)
			{
				enemy->setSpeed(80.0f);
			}
		);
	}
	else
	{
		spawnInterval = 0.4f;

		std::for_each(enemies.begin(), enemies.end(),
			[](const auto& enemy)
			{
				enemy->setSpeed(130.0f);
			}
		);
	}
}


void Level_1_Load()
{

}

void Level_1_Init()
{
	player = std::make_shared<Player>(0.0f, 0.0f);

	EnemyPool::Init(enemies, player);

	gameOver = false;
	victory = false;

	spawnTimer = 0.0f;
	shootTimer = 0.0f;

	collisionManager = std::make_unique<CollisionEventManager>(&enemies, &bullets, player.get(), &eventManager, &gameOver);
	
	StartLevel(1);
}

void Level_1_Update()
{

	// core keyboard shortcuts and GUI, do not delete this code!
	KeyboardInput();
	bool guiActive = ShowFrameworkMenu();


	// Restart automatically when the player dies
	if (gameOver)
	{
		Level_1_Free();
		Level_1_Init();

		return;
	}

	// Wait until the player presses R after winning
	if (victory)
	{
		ImGui::SetNextWindowPos(ImVec2(20.0f, 20.0f));
		ImGui::Begin("Victory", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoInputs);
		ImGui::Text("YOU WIN!");
		ImGui::Text("Press R to restart");
		ImGui::End();

		if (AEInputKeyTriggered('R'))
		{
			Level_1_Free();
			Level_1_Init();
		}

		return;
	}

	player->Update();

	float dt = ImGui::GetIO().DeltaTime;

	spawnTimer += dt;
	shootTimer += dt;

	if (spawnTimer >= spawnInterval)
	{
		EnemySpawner::SpawnEnemy(enemies);

		spawnTimer = 0.0f;
	}

	shootTimer += dt;

	if (AEInputMouseTriggered(AE_MOUSE_LEFT) && shootTimer >= shootInterval && bullets.size() < 10)
	{
		bullets.push_back(BulletSpawner::Shoot(player));

		shootTimer = 0.0f;
	}

	std::for_each(enemies.begin(), enemies.end(),
		[](const auto& enemy)
		{
			enemy->Update();
		});

	std::for_each(bullets.begin(), bullets.end(),
		[](const auto& bullet)
		{
			bullet->Update();
		});

	// Detect collisions
	collisionManager->update();

	// Execute events
	eventManager.notifyEvents();

	// Remove bullets
	auto it = std::remove_if(bullets.begin(), bullets.end(),
		[](const auto& bullet)
		{
			return !bullet->isActive() || bullet->IsOutside();
		}
	);
	bullets.erase(it, bullets.end());

	levelTimer += dt;

	if (levelTimer >= levelDuration)
	{
		if (currentLevel == 1)
		{
			StartLevel(2);
		}
		else
		{
			victory = true;
		}
	}

	ImGui::SetNextWindowPos(ImVec2(20.0f, 20.0f));
	ImGui::Begin("Survival", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoInputs);
	ImGui::Text("Level: %d", currentLevel);
	ImGui::Text("Time remaining: %.1f", levelDuration - levelTimer);
	ImGui::ProgressBar(levelTimer / levelDuration);
	ImGui::End();

}

void Level_1_Render()
{
	// clear frame buffer, do not delete this code
	AEGfxSetClearColor(AEGfxColor(0, 0, 0));
	AEGfxClearBuffer();

	player->Draw();

	std::for_each(enemies.begin(), enemies.end(),
		[](const auto& enemy)
		{
			enemy->Draw();
		});

	std::for_each(bullets.begin(), bullets.end(),
		[](const auto& bullet)
		{
			bullet->Draw();
		});
}

void Level_1_Free()
{
	// Clean up particle system
	player.reset();
	enemies.clear();
	bullets.clear();

	collisionManager.reset();
}

void Level_1_Unload()
{

}

void KeyboardInput()
{
	if (AEInputKeyTriggered('R'))
		AESetGameStateNext(AE_GS_RESTART);
	if (AEInputKeyTriggered('Q') && AEInputKeyPressed(AE_KEY_CTRL))
		AESetGameStateNext(AE_GS_QUIT);
}

bool ShowFrameworkMenu()
{
	bool isGuiActive = false;
	mode = 0;

	// show File options 
	if (ImGui::BeginMainMenuBar())
	{
		if (ImGui::BeginMenu("Mode")) {

			if (ImGui::MenuItem("Restart", "1"))
				mode = 1;

			ImGui::EndMenu();
		}

		auto mSize = ImGui::GetWindowHeight();
		AEVec2 mouseVP = AEGetMouseData().position + AEVec2((float)AEGetSysWindowWidth() / 2.0f, (float)AEGetSysWindowHeight() / 2.0f);
		auto inMenu = mouseVP.y >= (AEGetSysWindowHeight() - mSize);
		isGuiActive = ImGui::IsAnyItemActive() || ImGui::IsAnyItemHovered() || inMenu;

		ImGui::EndMainMenuBar();
	}

	if (mode == 1) {
		AESetGameStateNext(AE_GS_RESTART);
	}

	return isGuiActive;
}

