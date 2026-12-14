#include "game/game_manager.h"

#include <cassert>
#include <filesystem>
#include <fstream>

#include "render/RenderAPI.h"
#include "game/game.h"
#include "game/game_scene.h"
#include "game/inventory_scene.h"
#include "game/potions_scene.h"

// ------------------------

CGameManager::CGameManager()
{
  // POTION_0
  m_vctPotionsRecipes[(uint8)EPotion::POTION_0].push_back(1); // Red    triangle
  m_vctPotionsRecipes[(uint8)EPotion::POTION_0].push_back(1); // Red    triangle
  m_vctPotionsRecipes[(uint8)EPotion::POTION_0].push_back(1); // Red    triangle
  m_vctPotionsRecipes[(uint8)EPotion::POTION_0].push_back(5); // Green  triangle
  m_vctPotionsRecipes[(uint8)EPotion::POTION_0].push_back(6); // Green  square

  // POTION_1
  m_vctPotionsRecipes[(uint8)EPotion::POTION_1].push_back(1);   // Red    triangle
  m_vctPotionsRecipes[(uint8)EPotion::POTION_1].push_back(5);   // Green  triangle
  m_vctPotionsRecipes[(uint8)EPotion::POTION_1].push_back(9);   // Blue   triangle
  m_vctPotionsRecipes[(uint8)EPotion::POTION_1].push_back(2);   // Red    square
  m_vctPotionsRecipes[(uint8)EPotion::POTION_1].push_back(10);  // Blue   square
}

// ------------------------

CGameManager::~CGameManager()
{
  
}

// ------------------------

void CGameManager::Init()
{
#ifdef ALCHEMISTRA_HEADLESS
  render::Initialize({ (int)sm_uVirtualWindowWidth, (int)sm_uVirtualWindowHeight, "alchemistra" }, render::Backend::Headless);
#else
  render::Initialize({ (int)sm_uVirtualWindowWidth, (int)sm_uVirtualWindowHeight, "alchemistra" }, render::Backend::Vulkan);
#endif
  render::SetTargetFPS(60);

  m_spTriangle  = std::make_shared<render::Texture>(render::LoadTexture("assets/triangle.png"));
  m_spSquare    = std::make_shared<render::Texture>(render::LoadTexture("assets/square.png"));
  m_spPentagon  = std::make_shared<render::Texture>(render::LoadTexture("assets/pentagon.png"));
  m_spCircle    = std::make_shared<render::Texture>(render::LoadTexture("assets/circle.png"));
  m_spPotion    = std::make_shared<render::Texture>(render::LoadTexture("assets/potion.png"));

  m_aoScenes[0] = new CGameScene();
  m_aoScenes[0]->Init("Game");

  m_aoScenes[1] = new CInventoryScene();
  m_aoScenes[1]->Init("Inventory");

  m_aoScenes[2] = new CPotionsScene();
  m_aoScenes[2]->Init("Potions");

  m_uCurrentScene = 0;

  m_auInventory[0]  = 10;
  m_auInventory[1]  = 5;
  m_auInventory[2]  = 3;
  m_auInventory[3]  = 0;
  m_auInventory[4]  = 8;
  m_auInventory[5]  = 5;
  m_auInventory[6]  = 7;
  m_auInventory[7]  = 1;
  m_auInventory[8]  = 9;
  m_auInventory[9]  = 3;
  m_auInventory[10] = 3;
  m_auInventory[11] = 1;
}

// ------------------------

void CGameManager::Destroy()
{
  // TODO: destroy scenes?

  if (m_aoScenes[0] != nullptr)
  {
    delete m_aoScenes[0];
  }
  if (m_aoScenes[1] != nullptr)
  {
    delete m_aoScenes[1];
  }

  render::Shutdown();
}

// ------------------------

void CGameManager::Loop()
{
  m_bWantClose = render::IsKeyPressed(render::Key::Escape) || render::WindowShouldClose();
  
  const bool bCanChangeScene = m_aoScenes[m_uCurrentScene]->CanBeChanged();

  if (bCanChangeScene && render::IsKeyPressed(render::Key::Right))
  {
    m_uCurrentScene = (m_uCurrentScene + 1) % (uint8)EScenes::COUNT;
  }
  if (bCanChangeScene && render::IsKeyPressed(render::Key::Left))
  {
    m_uCurrentScene = std::abs((int32)(m_uCurrentScene + (uint8)EScenes::COUNT) - 1) % (uint8)EScenes::COUNT;
  }

  m_aoScenes[m_uCurrentScene]->Update(render::GetFrameTime());

  Draw();
}

// ------------------------

void CGameManager::Draw()
{
  render::BeginDrawing(render::Black);
  m_aoScenes[m_uCurrentScene]->Draw();
  render::EndDrawing();
}

// ------------------------

std::shared_ptr<render::Texture> CGameManager::GetTextureByElement(uint8 _uType)
{
  switch (_uType)
  {
    case 1:
    case 5:
    case 9:
    case 13:
    {
      return m_spTriangle;
    }
    case 2:
    case 6:
    case 10:
    case 14:
    {
      return m_spSquare;
    }
    case 3:
    case 7:
    case 11:
    case 15:
    {
      return m_spPentagon;
    }
    case 4:
    case 8:
    case 12:
    case 16:
    {
      return m_spCircle;
    }
    default:
    {

    }
  }

  return nullptr;
}

// ------------------------

render::Color CGameManager::GetColorByElement(uint8 _uType)
{
  switch (_uType)
  {
    case 1:
    case 2:
    case 3:
    case 4:
    {
      return { 230, 41, 55, 255 };
    }
    case 5:
    case 6:
    case 7:
    case 8:
    {
      return { 0, 228, 48, 255 };
    }
    case 9:
    case 10:
    case 11:
    case 12:
    {
      return { 0, 121, 241, 255 };
    }
    case 13:
    case 14:
    case 15:
    case 16:
    {
      return { 253, 249, 0, 255 };
    }
    default:
    {

    }
  }

  return { 200, 122, 255, 255 };
}

// ------------------------

render::Color CGameManager::GetPotionColor(uint8 _uType)
{
  switch (_uType)
  {
    case 0:
    {
      return { 200, 200, 200, 255 };
    }
    case 1:
    {
      return { 255, 203, 0, 255 };
    }
    default:
    {

    }
  }

  return { 200, 122, 255, 255 };
}

// ------------------------
// ------------------------
// ------------------------
