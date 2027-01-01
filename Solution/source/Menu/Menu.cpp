/*
* Menyoo PC - Grand Theft Auto V single-player trainer mod
* Copyright (C) 2019  MAFINS
*
* This program is free software: you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation, either version 3 of the License, or
* (at your option) any later version.
*/
#include "Menu.h"

#include "..\macros.h"

#include "..\Util\GTAmath.h"
#include "..\Util\keyboard.h"
#include "..\Natives\natives2.h"
#include "..\Natives\types.h" // RGBA/RgbS
#include "..\Scripting\Scaleform.h"
#include "..\Memory\GTAmemory.h"
#include "..\Scripting\Game.h"
#include "..\Scripting\GameplayCamera.h"
#include "..\Scripting\ModelNames.h" // _vNeonColours
#include "Routine.h" // (loop_hide_hud)
#include "..\Misc\FreeCam.h"
#include "Language.h"
#include "..\Util\FileLogger.h"
#include "..\Menu\Menu.h"
#include "..\Menu\Keybinds.h"
#include "..\Submenus\PedAnimation.h"

#include <Windows.h>
#include <utility>

#define TRUE 1
#define FALSE 0


float get_xcoord_at_menu_rightEdge(float widthOfElement, float extraWidth, bool centered)
{
	if (centered)
	{
		return (0.16f + menuPos.x + 0.1f) - 0.002f - extraWidth - (widthOfElement / 2);
	}

	return (0.16f + menuPos.x + 0.1f) - 0.002f - extraWidth - (widthOfElement);
}
float get_xcoord_at_menu_leftEdge(float width, bool centered)
{
	if (centered)
	{
		return (0.16f + menuPos.x - 0.1f) + 0.002f + (width / 2);
	}

	return (0.16f + menuPos.x - 0.1f) + 0.002f;
}

//--------------------------------MenuPressTimer-------------------------------------------------

namespace MenuPressTimer
{
	MenuPressTimer::Button trackedButton = { MenuPressTimer::Button::None };
	DWORD inputRepeatDeadline = 0;

	void Update()
	{
		//GeneralGlobalHax::DisableAnnoyingRecordingUI(true);

		if (trackedButton == Button::None)
		{
			inputRepeatDeadline = GetTickCount() + 630;
		}

		if (IS_DISABLED_CONTROL_PRESSED(2, INPUT_FRONTEND_RIGHT) || IsKeyDown(VirtualKey::Numpad6))
		{
			trackedButton = Button::Right;
		}
		else if (IS_DISABLED_CONTROL_PRESSED(2, INPUT_FRONTEND_LEFT) || IsKeyDown(VirtualKey::Numpad4))
		{
			trackedButton = Button::Left;
		}
		else if (IS_DISABLED_CONTROL_PRESSED(2, INPUT_FRONTEND_DOWN) || IsKeyDown(VirtualKey::Numpad2))
		{
			trackedButton = Button::Down;
		}
		else if (IS_DISABLED_CONTROL_PRESSED(2, INPUT_FRONTEND_UP) || IsKeyDown(VirtualKey::Numpad8))
		{
			trackedButton = Button::Up;
		}
		else
		{
			trackedButton = Button::None;
			inputRepeatDeadline = 0;
		}
	}
	bool IsButtonHeld(const MenuPressTimer::Button& button)
	{
		DWORD tickCount = GetTickCount();
		return (trackedButton == button && inputRepeatDeadline < tickCount);
	}
	bool IsButtonTapped(const MenuPressTimer::Button& button)
	{
		bool isTapped = true;
		switch (button)
		{
		case Button::Right: isTapped = IS_DISABLED_CONTROL_JUST_PRESSED(2, INPUT_FRONTEND_RIGHT) || IsKeyJustUp(VirtualKey::Numpad6); break;
		case Button::Left: isTapped = IS_DISABLED_CONTROL_JUST_PRESSED(2, INPUT_FRONTEND_LEFT) || IsKeyJustUp(VirtualKey::Numpad4); break;
		case Button::Down: isTapped = IS_DISABLED_CONTROL_JUST_PRESSED(2, INPUT_FRONTEND_DOWN) || IsKeyJustUp(VirtualKey::Numpad2); break;
		case Button::Up: isTapped = IS_DISABLED_CONTROL_JUST_PRESSED(2, INPUT_FRONTEND_UP) || IsKeyJustUp(VirtualKey::Numpad8); break;
		case Button::Back: isTapped = IS_DISABLED_CONTROL_JUST_PRESSED(2, INPUT_FRONTEND_RRIGHT) || IsKeyJustUp(VirtualKey::Numpad0); break;
		case Button::Accept: isTapped = IS_DISABLED_CONTROL_JUST_PRESSED(2, INPUT_FRONTEND_ACCEPT) || IsKeyJustUp(VirtualKey::Numpad5); break;
		}
		return isTapped;
	}
	bool IsButtonHeldOrTapped(const MenuPressTimer::Button& button)
	{
		return IsButtonHeld(button) || IsButtonTapped(button);
	}
}

//--------------------------------MenuInput------------------------------------------------------

bool MenuInput::IsUsingController()
{
	return !IS_USING_KEYBOARD_AND_MOUSE(2);
}
void MenuInput::UpdateDeltaCursorNormal()
{
	Vector2 l_deltaCursorNormal;
	l_deltaCursorNormal.x = GET_DISABLED_CONTROL_NORMAL(2, INPUT_CURSOR_X);
	l_deltaCursorNormal.y = GET_DISABLED_CONTROL_NORMAL(2, INPUT_CURSOR_Y);
	//if (l_deltaCursorNormal.x > 0.999f && l_deltaCursorNormal.x > g_deltaCursorNormal.x) l_deltaCursorNormal.x -= 0.01f;
	//if (l_deltaCursorNormal.y > 0.999f && l_deltaCursorNormal.y > g_deltaCursorNormal.y) l_deltaCursorNormal.y -= 0.01f;
	//if (l_deltaCursorNormal.x < -0.999f && l_deltaCursorNormal.x < g_deltaCursorNormal.x) l_deltaCursorNormal.x -= -0.01f;
	//if (l_deltaCursorNormal.y < -0.999f && l_deltaCursorNormal.y < g_deltaCursorNormal.y) l_deltaCursorNormal.y -= -0.01f;
	g_deltaCursorNormal = l_deltaCursorNormal - g_deltaCursorNormal;
}

//--------------------------------Menu-----------------------------------------------------------

bool titleBarStripeVisible;
bool numberInputActive = false;
bool menuHasNotOpened = true;
bool suppressMenuToggleUntilRelease = false;

static bool deferredMenuInitDone = false;
static DWORD nextDeferredInitCheckTimeMs = 0;
static constexpr DWORD kDeferredInitRetryDelayMs = 1000;

Vector2 menuPos;
Vector2 g_deltaCursorNormal;
float currentOptionY;

INT8 font_title = 7;
INT8 font_options = 4;
INT8 font_selection = 4;
INT8 font_breaks = 1;
INT8 font_hud = 0;
INT8 font_speedo = 0;

RGBA titlebox(0, 255, 255, 247);
RGBA BG(10, 10, 10, 200);
RGBA titletext(255, 255, 255, 255);
RGBA optiontext(255, 255, 255, 255);
RGBA selectedtext(0, 0, 0, 255);
RGBA optionbreaks(255, 255, 255, 240);
RGBA optioncount(255, 255, 255, 255);
RGBA selectionhi(255, 255, 255, 211);
RGBA _globalPedTrackers_Col(0, 255, 255, 205);

UINT16 Menu::activeSubmenu = 0, Menu::lastOpenedSubmenu = SUB::MAINMENU;
INT Menu::selectedOptionIndex = 0, * Menu::activeOptionIndex = &selectedOptionIndex;
INT Menu::selectedOptionWithBreaks = 0;
INT Menu::totalOptionCount = 0;
INT Menu::currentOptionCount = 0;
UINT16 Menu::currentBreakCount = 0;
UINT16 Menu::totalBreakCount = 0;
UINT8 Menu::activeBreakScrollDirection = 0;
INT16 Menu::menuHistoryIndex = 0;
INT Menu::submenuHistory[100] = {};
INT Menu::optionSelectionHistory[100] = {};
INT Menu::pendingSubmenu = -1;
int Menu::nextDeferredActionTime = 0;
bool Menu::usingControllerInput = 0, Menu::usingMouseInput = 0;
bool Menu::centerTitleText = 1, Menu::centerOptionText = 0, Menu::centerBreakText = 1,
Menu::useGradientBackgrounds = 1, Menu::drawSeparatorLine = 1, Menu::enableGlareEffect = 1, Menu::optionTextStroke = 0;
Scaleform Menu::scaleform_menuGlare;
Scaleform Menu::instructional_buttons;
std::vector<Scaleform_IbT> Menu::vIB;
std::function<void()> Menu::OnSubBack = nullptr;
std::string Menu::selectedOptionDescription;
INT8 g_loglevel = 2;


void Menu::SetInputMethods()
{
	usingControllerInput = MenuInput::IsUsingController();
}
void Menu::DisableControls()
{
	// Keyboard
	if (!usingControllerInput)
	{
		//DISPLAY_HUD(0);
		HIDE_HELP_TEXT_THIS_FRAME();
		SET_CINEMATIC_BUTTON_ACTIVE(1);
		DISABLE_CONTROL_ACTION(0, INPUT_LOOK_BEHIND, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_NEXT_CAMERA, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_VEH_SELECT_NEXT_WEAPON, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_VEH_CIN_CAM, TRUE);
		SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_ACCEPT);
		SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_CANCEL);
		DISABLE_CONTROL_ACTION(0, INPUT_HUD_SPECIAL, TRUE);
		SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_DOWN);
		SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_UP);
		SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_LEFT);
		SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_RIGHT);
		DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_ACCEPT, TRUE);
		DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_CANCEL, TRUE);
		DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_LEFT, TRUE);
		DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_RIGHT, TRUE);
		DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_DOWN, TRUE);
		DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_UP, TRUE);
		DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_ACCEPT, TRUE);
		HIDE_HUD_COMPONENT_THIS_FRAME(10);
		HIDE_HUD_COMPONENT_THIS_FRAME(6);
		HIDE_HUD_COMPONENT_THIS_FRAME(7);
		HIDE_HUD_COMPONENT_THIS_FRAME(9);
		HIDE_HUD_COMPONENT_THIS_FRAME(8);
		DISABLE_CONTROL_ACTION(0, INPUT_SELECT_CHARACTER_FRANKLIN, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_SELECT_CHARACTER_MICHAEL, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_SELECT_CHARACTER_TREVOR, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_SELECT_CHARACTER_MULTIPLAYER, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_CHARACTER_WHEEL, TRUE);
		DISABLE_CONTROL_ACTION(2, INPUT_CELLPHONE_CANCEL, TRUE);
		DISABLE_CONTROL_ACTION(2, INPUT_CELLPHONE_SELECT, TRUE);
		DISABLE_CONTROL_ACTION(2, INPUT_CELLPHONE_UP, TRUE);
		DISABLE_CONTROL_ACTION(2, INPUT_CELLPHONE_DOWN, TRUE);

		return;
	}
	// Controller
	//DISPLAY_HUD(0);
	HIDE_HELP_TEXT_THIS_FRAME();
	SET_CINEMATIC_BUTTON_ACTIVE(1);
	DISABLE_CONTROL_ACTION(0, INPUT_NEXT_CAMERA, TRUE);
	SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_X);
	SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_ACCEPT);
	SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_CANCEL);
	DISABLE_CONTROL_ACTION(0, INPUT_HUD_SPECIAL, TRUE);
	SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_DOWN);
	SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_UP);
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_ACCEPT, TRUE);
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_CANCEL, TRUE);
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_LEFT, TRUE);
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_RIGHT, TRUE);
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_DOWN, TRUE);
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_UP, TRUE);
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_RDOWN, TRUE);
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_ACCEPT, TRUE);
	HIDE_HUD_COMPONENT_THIS_FRAME(10);
	HIDE_HUD_COMPONENT_THIS_FRAME(6);
	HIDE_HUD_COMPONENT_THIS_FRAME(7);
	HIDE_HUD_COMPONENT_THIS_FRAME(9);
	HIDE_HUD_COMPONENT_THIS_FRAME(8);
	SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_LEFT);
	SET_INPUT_EXCLUSIVE(2, INPUT_FRONTEND_RIGHT);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_WEAPON, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_WEAPON_UNARMED, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_WEAPON_MELEE, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_WEAPON_HANDGUN, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_WEAPON_SHOTGUN, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_WEAPON_SMG, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_WEAPON_AUTO_RIFLE, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_WEAPON_SNIPER, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_WEAPON_HEAVY, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_WEAPON_SPECIAL, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_WEAPON_WHEEL_NEXT, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_WEAPON_WHEEL_PREV, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_WEAPON_SPECIAL, 1);
	DISABLE_CONTROL_ACTION(0, INPUT_WEAPON_SPECIAL_TWO, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_DIVE, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_LIGHT, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_HEAVY, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_MELEE_BLOCK, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_ARREST, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_VEH_HEADLIGHT, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_VEH_RADIO_WHEEL, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_CONTEXT, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_RELOAD, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_VEH_CIN_CAM, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_JUMP, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_VEH_SELECT_NEXT_WEAPON, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_VEH_FLY_SELECT_NEXT_WEAPON, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_CHARACTER_FRANKLIN, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_CHARACTER_MICHAEL, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_CHARACTER_TREVOR, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_SELECT_CHARACTER_MULTIPLAYER, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_CHARACTER_WHEEL, TRUE);
	DISABLE_CONTROL_ACTION(2, INPUT_CELLPHONE_CANCEL, TRUE);
	DISABLE_CONTROL_ACTION(2, INPUT_CELLPHONE_SELECT, TRUE);
	DISABLE_CONTROL_ACTION(2, INPUT_CELLPHONE_UP, TRUE);
	DISABLE_CONTROL_ACTION(2, INPUT_CELLPHONE_DOWN, TRUE);
	DISABLE_CONTROL_ACTION(0, INPUT_DETONATE, 1);
	DISABLE_CONTROL_ACTION(0, INPUT_SPRINT, 1);
	DISABLE_CONTROL_ACTION(0, INPUT_VEH_DUCK, 1);
	DISABLE_CONTROL_ACTION(0, INPUT_VEH_HEADLIGHT, 1);
	DISABLE_CONTROL_ACTION(0, INPUT_VEH_PUSHBIKE_SPRINT, 1);
	DISABLE_CONTROL_ACTION(0, INPUT_VEH_PUSHBIKE_PEDAL, 1);
}
void Menu::RequestMenuTextures()
{
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("MenyooExtras")) REQUEST_STREAMED_TEXTURE_DICT("MenyooExtras", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("CommonMenu")) REQUEST_STREAMED_TEXTURE_DICT("CommonMenu", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("shopui_title_highendsalon")) REQUEST_STREAMED_TEXTURE_DICT("shopui_title_highendsalon", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("shopui_title_highendfashion")) REQUEST_STREAMED_TEXTURE_DICT("shopui_title_highendfashion", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("shopui_title_midfashion")) REQUEST_STREAMED_TEXTURE_DICT("shopui_title_midfashion", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("shopui_title_tattoos")) REQUEST_STREAMED_TEXTURE_DICT("shopui_title_tattoos", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("shopui_title_tattoos3")) REQUEST_STREAMED_TEXTURE_DICT("shopui_title_tattoos3", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("shopui_title_conveniencestore")) REQUEST_STREAMED_TEXTURE_DICT("shopui_title_conveniencestore", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("shopui_title_carmod")) REQUEST_STREAMED_TEXTURE_DICT("shopui_title_carmod", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("shopui_title_gunclub")) REQUEST_STREAMED_TEXTURE_DICT("shopui_title_gunclub", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("shopui_title_movie_masks")) REQUEST_STREAMED_TEXTURE_DICT("shopui_title_movie_masks", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("director_editor_title")) REQUEST_STREAMED_TEXTURE_DICT("director_editor_title", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("shopui_title_carmod2")) REQUEST_STREAMED_TEXTURE_DICT("shopui_title_carmod2", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("shopui_title_supermod")) REQUEST_STREAMED_TEXTURE_DICT("shopui_title_supermod", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("shopui_title_tennis")) REQUEST_STREAMED_TEXTURE_DICT("shopui_title_tennis", 0);
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED("dock_dlc_banner")) REQUEST_STREAMED_TEXTURE_DICT("dock_dlc_banner", 0);
}
void Menu::base()
{
	//GET_ACTUAL_SCREEN_RESOLUTION(&Game::defaultScreenRes.first, &Game::defaultScreenRes.second);
	if (Menu::activeSubmenu != SUB::CLOSED)
	{
		RequestMenuTextures();
		background();
		titlebox_draw();
		optionhi();
		GeneralGlobalHax::DisableAnnoyingRecordingUI(true);
		MenuPressTimer::Update();
	}
	else
	{
		GeneralGlobalHax::DisableAnnoyingRecordingUI(false);
		scaleform_menuGlare.Unload();
	}

	SetInputMethods();
	draw_IB(); // Draw instructional buttons
}
void Menu::titlebox_draw()
{
	titleBarStripeVisible = true;

	// Oh why oh why did I do it this way
	switch (activeSubmenu)
	{
	case SUB::COMPONENTS: case SUB::COMPONENTS2: case SUB::COMPONENTS_OUTFITS: case SUB::COMPONENTS_OUTFITS2:
		DRAW_SPRITE("shopui_title_highendfashion", "shopui_title_highendfashion", 0.16f + menuPos.x, 0.0989f + menuPos.y, 0.20f, 0.083f, 0.0f, 255, 255, 255, titlebox.A, false, 0); break;
	case SUB::COMPONENTSPROPS: case SUB::COMPONENTSPROPS2:
		DRAW_SPRITE("shopui_title_midfashion", "shopui_title_midfashion", 0.16f + menuPos.x, 0.0989f + menuPos.y, 0.20f, 0.083f, 0.0f, 255, 255, 255, titlebox.A, false, 0); break;
	case SUB::PEDDECALS_TYPES: case SUB::PEDDECALS_ZONES: case SUB::PEDDECALS_INZONE:
		DRAW_SPRITE("shopui_title_tattoos", "shopui_title_tattoos", 0.16f + menuPos.x, 0.0989f + menuPos.y, 0.20f, 0.083f, 0.0f, 255, 255, 255, titlebox.A, false, 0); break;
	case SUB::PEDDAMAGET_CATEGORYLIST:	case SUB::PEDDAMAGET_BONESELECTION: case SUB::PEDDAMAGET_BLOOD: case SUB::PEDDAMAGET_DAMAGEDECALS: case SUB::PEDDAMAGET_DAMAGEPACKS:
		DRAW_SPRITE("shopui_title_tattoos3", "shopui_title_tattoos3", 0.16f + menuPos.x, 0.0989f + menuPos.y, 0.20f, 0.083f, 0.0f, 255, 255, 255, titlebox.A, false, 0); break;
	case SUB::PED_HEADFEATURES_MAIN: case SUB::PED_HEADFEATURES_HEADOVERLAYS: case SUB::PED_HEADFEATURES_HEADOVERLAYS_INITEM: case SUB::PED_HEADFEATURES_FACEFEATURES: case SUB::PED_HEADFEATURES_SKINTONE:
		DRAW_SPRITE("shopui_title_highendsalon", "shopui_title_highendsalon", 0.16f + menuPos.x, 0.0989f + menuPos.y, 0.20f, 0.083f, 0.0f, 255, 255, 255, titlebox.A, false, 0); break;
	case SUB::MODSHOP: case SUB::MSDOORS: case SUB::MSCATALL: case SUB::MSEXTRA: case SUB::MSLIGHTS: case SUB::MSNEONS: case SUB::MSWHEELS: case SUB::MSWHEELS2: case SUB::MSWHEELS3: case SUB::MSREMOVABLECOMPONENTS: case SUB::GETALLPAINTIDS: case SUB::MSPAINTS: case SUB::MSPAINTS2: case SUB::MSPAINTS2_CHROME: case SUB::MSPAINTS2_MATTE: case SUB::MSPAINTS2_METAL: case SUB::MSPAINTS2_CHAMELEON: case SUB::MSPAINTS2_METALLIC: case SUB::MSPAINTS2_NORMAL: case SUB::MSPAINTS2_SHARED: case SUB::MSENGINESOUND: //case SUB::MSPAINTS_RGB:
		if (Menu::submenuHistory[menuHistoryIndex] != SUB::MS_BENNYS)
		{
			DRAW_SPRITE("shopui_title_carmod", "shopui_title_carmod", 0.16f + menuPos.x, 0.0989f + menuPos.y, 0.20f, 0.083f, 0.0f, 255, 255, 255, titlebox.A, false, 0); break;
		}
	case SUB::MS_BENNYS:
		DRAW_SPRITE("shopui_title_supermod", "shopui_title_supermod", 0.16f + menuPos.x, 0.0989f + menuPos.y, 0.20f, 0.083f, 0.0f, 255, 255, 255, titlebox.A, false, 0); break;
	case SUB::WEAPONOPS: case SUB::KABOOMGUN: case SUB::BULLETGUN: case SUB::OBJECTGUN: case SUB::PEDGUN: case SUB::WEAPONOPS_WEAPONFAVOURITES: case SUB::WEAPONOPS_INDIVS_CATEGORIES: case SUB::WEAPONOPS_INDIVS_CATEGORY: case SUB::WEAPONOPS_INDIVS_ITEM: case SUB::WEAPONOPS_INDIVS_ITEM_MODS: case SUB::WEAPONOPS_PARACHUTE: case SUB::WEAPONOPS_LOADOUTS: case SUB::WEAPONOPS_LOADOUTS_INITEM: case SUB::WEAPONOPS_LASERSIGHT: case SUB::FORGEGUN: case SUB::GRAVITYGUN: case SUB::BODYGUARD_WEAPONCATEGORIES: case SUB::BODYGUARD_SECONDARYWEAPON: case SUB::BODYGUARD_LOADOUTS: case SUB::BODYGUARD_LOADOUTS_INITEM:
		DRAW_SPRITE("shopui_title_gunclub", "shopui_title_gunclub", 0.16f + menuPos.x, 0.0989f + menuPos.y, 0.20f, 0.083f, 0.0f, 255, 255, 255, titlebox.A, false, 0); break;
		//case SUB::OBJECTSPAWNER_LIGHTINGOPS: case SUB::OBJECTSPAWNER_LIGHT: case SUB::OBJECTSPAWNER_SPOTLIGHT:
			//DRAW_SPRITE("shopui_title_movie_masks", "shopui_title_movie_masks", 0.16f + menuPos.x, 0.0989f + menuPos.y, 0.20f, 0.083f, 0.0f, 255, 255, 255, titlebox.A); break;
	case SUB::SPAWNVEHICLE: case SUB::SPAWNVEHICLE_OPTIONS: case SUB::SPAWNVEHICLE_ALLCATS: case SUB::SPAWNVEHICLE_FAVOURITES: case SUB::FUNNYVEHICLES: case SUB::VEHICLE_SAVER: case SUB::VEHICLE_SAVER_INITEM:
		DRAW_SPRITE("shopui_title_carmod2", "shopui_title_carmod2", 0.16f + menuPos.x, 0.0989f + menuPos.y, 0.20f, 0.083f, 0.0f, 255, 255, 255, titlebox.A, false, 0); break;
	case SUB::ANIMATIONSUB: case SUB::ANIMATIONSUB_DEER: case SUB::ANIMATIONSUB_GESTSIT: case SUB::ANIMATIONSUB_GUARDREAC: case SUB::ANIMATIONSUB_MISSRAPPEL: case SUB::ANIMATIONSUB_RANDARREST: case SUB::ANIMATIONSUB_SHARK: case SUB::ANIMATIONSUB_SWAT: case SUB::ANIMATIONSUB_CUSTOM: case SUB::ANIMATIONSUB_SETTINGS: case SUB::AnimationTaskScenarios: case SUB::AnimationTaskScenarios2: case SUB::MOVEMENTGROUP:
		DRAW_SPRITE("shopui_title_tennis", "shopui_title_tennis", 0.16f + menuPos.x, 0.0989f + menuPos.y, 0.20f, 0.083f, 0.0f, 255, 255, 255, titlebox.A, false, 0); break;
	case SUB::TELEPORTOPS_YACHTS: case SUB::TELEPORTOPS_YACHTS_INGRP:
		DRAW_SPRITE("dock_dlc_banner", "yacht_banner_0", 0.16f + menuPos.x, 0.0989f + menuPos.y, 0.20f, 0.083f, 0.0f, 255, 255, 255, titlebox.A, false, 0); break;
		//case SUB::SPOONER_MAIN:
		//DxHookIMG::titleui_spooner.Draw(0, Vector2(0.16f + menuPos.x, 0.0989f + menuPos.y), Vector2(0.20f, 0.083f), 0.0f, RGBA(255, 255, 255, titlebox.A)); break;

	default:
		if (useGradientBackgrounds) DRAW_SPRITE("CommonMenu", "Gradient_Nav"/*"interaction_bgd"*/, 0.16f + menuPos.x, 0.1175f + menuPos.y, 0.20f, 0.083f, 0.0f, titlebox.R, titlebox.G, titlebox.B, titlebox.A, false, 0);
		else DRAW_RECT(0.16f + menuPos.x, 0.1175f + menuPos.y, 0.20f, 0.083f, titlebox.R, titlebox.G, titlebox.B, titlebox.A, false);
		RESET_SCRIPT_GFX_ALIGN();
		titleBarStripeVisible = false;
		//glare_test();
		break;

	}

	if (titleBarStripeVisible) // Draw titlebox lower stripe
	{
		if (useGradientBackgrounds) DRAW_SPRITE("CommonMenu", "Gradient_Nav"/*"interaction_bgd"*/, 0.16f + menuPos.x, 0.1496f + menuPos.y, 0.20f, 0.02f, 0.0f, titlebox.R, titlebox.G, titlebox.B, titlebox.A, false, 0);
		else DRAW_RECT(0.16f + menuPos.x, 0.1496f + menuPos.y, 0.20f, 0.02f, titlebox.R, titlebox.G, titlebox.B, titlebox.A, false);

	}


}
void Menu::background()
{
	float temp;
	if (totalOptionCount > GTA_MAXOP) temp = GTA_MAXOP; else temp = (float)totalOptionCount; // Calculate last option number to draw rect

	// Calculate Y Coord
	float bg_Y = ((temp * 0.035f) / 2.0f) + 0.159f;
	float bg_length = temp * 0.035f;


	// Draw background
	if (useGradientBackgrounds && BG.R < 20 && BG.G < 20 && BG.B < 20) DRAW_SPRITE("CommonMenu", "Gradient_Bgd", 0.16f + menuPos.x, bg_Y + menuPos.y, 0.20f, bg_length, 0.0f, 255, 255, 255, BG.A, false, 0);
	else DRAW_RECT(0.16f + menuPos.x, bg_Y + menuPos.y, 0.20f, bg_length, BG.R, BG.G, BG.B, BG.A, false);

	// Draw scroller indicator rect
	if (totalOptionCount > GTA_MAXOP) temp = GTA_MAXOP; else temp = totalOptionCount;
	float scr_rect_Y = ((temp + 1.0f) * 0.035f) + 0.1415f;
	if (useGradientBackgrounds) DRAW_SPRITE("CommonMenu", "Gradient_Nav"/*"interaction_bgd"*/, 0.16f + menuPos.x, scr_rect_Y + menuPos.y, 0.20f, 0.0345f, 0.0f, titlebox.R, titlebox.G, titlebox.B, titlebox.A, false, 0);
	else DRAW_RECT(0.16f + menuPos.x, scr_rect_Y + menuPos.y, 0.20f, 0.0345f, titlebox.R, titlebox.G, titlebox.B, titlebox.A, false);

	// Draw thin line over scroller indicator rect
	if (drawSeparatorLine)
	{
		if (totalOptionCount < GTA_MAXOP) DRAW_RECT(0.16f + menuPos.x, (totalOptionCount * 0.035f + 0.1589f) + menuPos.y, 0.20f, 0.0011f, 255, 255, 255, 255, false);
		else DRAW_RECT(0.16f + menuPos.x, (14.0f * 0.035f + 0.1589f) + menuPos.y, 0.20f, 0.0011f, 255, 255, 255, 255, false);
	}

	// Draw scroller indicator
	if ((totalOptionCount > GTA_MAXOP)) //&& HAS_STREAMED_TEXTURE_DICT_LOADED("CommonMenu"))
	{
		Vector3 texture_res = GET_TEXTURE_RESOLUTION("CommonMenu", "shop_arrows_upANDdown");
		texture_res.x /= (Game::defaultScreenRes.first * 2);
		texture_res.y /= (Game::defaultScreenRes.second * 2);

		temp = ((GTA_MAXOP + 1.0f) * 0.035f) + 0.1413f; //0.1259f;

		/*if (selectedOptionIndex == 1)	DRAW_SPRITE("CommonMenu", "arrowright", 0.16f + menuPos.x, temp + menuPos.y, texture_res.x, texture_res.y, 90.0f, optioncount.R, optioncount.G, optioncount.B, 255);
		else if (selectedOptionIndex == totalOptionCount) DRAW_SPRITE("CommonMenu", "arrowright", 0.16f + menuPos.x, temp + menuPos.y, texture_res.x, texture_res.y, 270.0f, optioncount.R, optioncount.G, optioncount.B, 255);
		else*/
		DRAW_SPRITE("CommonMenu", "shop_arrows_upANDdown", 0.16f + menuPos.x, temp + menuPos.y, texture_res.x, texture_res.y, 0.0f, optioncount.R, optioncount.G, optioncount.B, 255, false, 0);

	}

	// Draw option count
	temp = scr_rect_Y - 0.0124f;

	std::string toPrint = std::to_string(*activeOptionIndex) + " / " + std::to_string(totalOptionCount);

	Game::Print::SetupDraw(GTAfont::Arial, Vector2(0.0f, 0.26f), false, false, false, optioncount);
	float width = Game::Print::GetTextWidth(toPrint);
	Game::Print::SetupDraw(GTAfont::Arial, Vector2(0.0f, 0.26f), false, false, false, optioncount);
	Game::Print::drawstring(toPrint, get_xcoord_at_menu_rightEdge(width, 0.0f, false), temp + menuPos.y);
}
void Menu::optionhi()
{
	if (totalOptionCount < 1) { if (enableGlareEffect && !titleBarStripeVisible) glare_test(); return; }

	float Y_coord;
	if (*activeOptionIndex > GTA_SCROLLOP && totalOptionCount > GTA_MAXOP)
	{
		Y_coord = GTA_SCROLLOP;

		if (*activeOptionIndex > totalOptionCount - GTA_BETOP)
		{
			//for (inull = 0; inull <= GTA_BETOP; inull++)
			//if (selectedOptionIndex == totalOptionCount - GTA_BETOP + inull) break;
		Y_coord = GTA_SCROLLOP + *activeOptionIndex - totalOptionCount + GTA_BETOP;
		}
	}
	else Y_coord = *activeOptionIndex;

	Y_coord = (Y_coord * 0.035f) + 0.1415f;

	if (useGradientBackgrounds) DRAW_SPRITE("CommonMenu", "Gradient_Nav", 0.16f + menuPos.x, Y_coord + menuPos.y, 0.20f, 0.035f, 0.0f, selectionhi.R, selectionhi.G, selectionhi.B, selectionhi.A, false, 0);
	else DRAW_RECT(0.16f + menuPos.x, Y_coord + menuPos.y, 0.20f, 0.035f, selectionhi.R, selectionhi.G, selectionhi.B, selectionhi.A, false);

	if (enableGlareEffect && !titleBarStripeVisible) glare_test();
}
void Menu::draw_description()
{
	if (selectedOptionDescription.empty())
		return;

	const std::string text = Language::TranslateToSelected(selectedOptionDescription);
	selectedOptionDescription.clear();

	const float rows = (float)(std::min)(totalOptionCount, GTA_MAXOP);
	const float footerBottom = ((rows + 1.0f) * 0.035f) + 0.1415f + (0.0345f / 2.0f);
	const float boxTop = footerBottom + menuPos.y;
	const float textX = 0.066f + menuPos.x;
	const float textWrapEnd = 0.254f + menuPos.x;
	const float textScale = 0.3f;
	const float padding = 0.006f;

	auto setupText = [&]()
	{
		Game::Print::SetupDraw(GTAfont::Arial, Vector2(0.0f, textScale), false, false, true, optiontext, Vector2(textX, textWrapEnd));
	};

	setupText();
	if (text.length() < 100)
	{
		BEGIN_TEXT_COMMAND_GET_NUMBER_OF_LINES_FOR_STRING("STRING");
		ADD_TEXT_COMPONENT_SUBSTRING_PLAYER_NAME(text.c_str());
	}
	else
	{
		BEGIN_TEXT_COMMAND_GET_NUMBER_OF_LINES_FOR_STRING("jamyfafi");
		add_text_component_long_string(text);
	}
	int lineCount = END_TEXT_COMMAND_GET_NUMBER_OF_LINES_FOR_STRING(textX, boxTop);
	if (lineCount < 1) lineCount = 1;

	const float lineHeight = GET_RENDERED_CHARACTER_HEIGHT(textScale, GTAfont::Arial) * 1.3f;
	const float boxHeight = lineCount * lineHeight + padding * 2.0f;

	DRAW_RECT(0.16f + menuPos.x, boxTop + boxHeight / 2.0f, 0.20f, boxHeight, BG.R, BG.G, BG.B, BG.A, false);

	setupText();
	Game::Print::drawstring(text, textX, boxTop + padding);
}
bool Menu::isBinds()
{
	// Open menu - combination of two buttons, or a single button when no combo is bound.
	const Keybinds::KeybindEntry* entry = Keybinds::FindEntry("menu_open");
	if (entry == nullptr) return false;

	if (suppressMenuToggleUntilRelease)
	{
		if (!entry->IsHeld(Keybinds::Context::Auto))
			suppressMenuToggleUntilRelease = false;
		return false;
	}

	return entry->WasPressedThisFrame(Keybinds::Context::Auto);
}
bool Menu::IsGameReadyForDeferredInit()
{
	if (GET_IS_LOADING_SCREEN_ACTIVE())
		return false;
	if (GET_IS_INITIAL_LOADING_SCREEN_ACTIVE())
		return false;
	if (IS_PAUSE_MENU_ACTIVE())
		return false;
	if (!IS_PLAYER_PLAYING(PLAYER_ID()))
		return false;
	const Ped playerPed = PLAYER_PED_ID();
	if (playerPed == 0 || !DOES_ENTITY_EXIST(playerPed))
		return false;
	return true;
}

void Menu::TickDeferredMenuInit()
{
	if (deferredMenuInitDone)
		return;
	const DWORD nowMs = GET_GAME_TIMER();
	if (nowMs < nextDeferredInitCheckTimeMs)
		return;
	nextDeferredInitCheckTimeMs = nowMs + kDeferredInitRetryDelayMs;
	if (!IsGameReadyForDeferredInit())
		return;
	if (menuHasNotOpened)
		justopened();
	if (!GTAmemory::TryInitEnhancedPools())
		return;
	deferredMenuInitDone = true;
	addlog(ige::LogType::LOG_INIT, "Deferred menu init done");
}

void Menu::while_closed()
{
	if (isBinds())
	{
		addlog(ige::LogType::LOG_TRACE, "Binds Pressed, opening Menyoo");

		Game::Sound::PlayFrontend("FocusIn", "HintCamSounds");

		activeSubmenu = lastOpenedSubmenu;
		suppressMenuToggleUntilRelease = true;
		addlog(ige::LogType::LOG_TRACE, "Setting current submenu to lastOpenedSubmenu: " + std::to_string(lastOpenedSubmenu));
		if (activeSubmenu == SUB::MAINMENU)
		{
			addlog(ige::LogType::LOG_TRACE, "Current is MainMenu");
			selectedOptionIndex = 1;
			*activeOptionIndex = 1;
		}
	}
}

void Menu::while_opened()
{
	totalOptionCount = currentOptionCount; currentOptionCount = 0;
	totalBreakCount = currentBreakCount; currentBreakCount = 0; activeBreakScrollDirection = 0;

	if (IS_PAUSE_MENU_ACTIVE()) {
		addlog(ige::LogType::LOG_TRACE, "Game Paused, closing Menyoo");
		SetSub_closed();
	}

	if (IS_GAMEPLAY_HINT_ACTIVE()) STOP_GAMEPLAY_HINT(false);
	DISPLAY_AMMO_THIS_FRAME(0);
	DISPLAY_CASH(0);
	SET_RADAR_ZOOM(0);
	//FLOAT* g_3805 = reinterpret_cast<FLOAT *>(getGlobalPtr(0x3805));
	//SET_MOBILE_PHONE_POSITION(g_3805[0], g_3805[1], g_3805[2]);
	if (IS_MOBILE_PHONE_CALL_ONGOING()) STOP_SCRIPTED_CONVERSATION(0);
	//TERMINATE_ALL_SCRIPTS_WITH_THIS_NAME("cellphone_controller");

	if (!HAS_THIS_ADDITIONAL_TEXT_LOADED("HAR_MNU", 9)) REQUEST_ADDITIONAL_TEXT("HAR_MNU", 9);
	if (!HAS_THIS_ADDITIONAL_TEXT_LOADED("MOD_MNU", 2)) REQUEST_ADDITIONAL_TEXT("MOD_MNU", 2);
	DisableControls();
	//set_THEPHONEDOWN();

	if (Keybinds::IsRebinding())
	{
		if (Keybinds::IsKeybindSubmenu())
			Keybinds::RebindTick();
		else
			Keybinds::CancelRebind();
		return; // swallow all navigation while capturing
	}

	set_opened_IB();

	if (totalOptionCount > 0)
	{
		// Scroll up
		if (MenuPressTimer::IsButtonHeldOrTapped(MenuPressTimer::Button::Up))
		{
			if (*activeOptionIndex <= 1)
				Bottom();
			else
				Up();
		}

		// Scroll down
		if (MenuPressTimer::IsButtonHeldOrTapped(MenuPressTimer::Button::Down))
		{
			if (*activeOptionIndex >= totalOptionCount)
				Top();
			else
				Down();
		}
	}

	// B press
	if (MenuPressTimer::IsButtonTapped(MenuPressTimer::Button::Back))
	{
		if (activeSubmenu == SUB::MAINMENU)
			SetSub_closed();
		else
			SetPreviousMenu();
	}

	// Binds press
	if (isBinds())//&& activeSubmenu != SUB::MAINMENU)
	{
		SetSub_closed();
	}

}
bool Menu::isStopAnimBinds()
{
	return Keybinds::WasPressedThisFrame("stop_animation");
}
void Menu::while_stopanim()
{
	if (isStopAnimBinds())
	{
		sub::AnimationStopAnimationCallback();
	}
}
void Menu::Up(bool playSound)
{
	(*activeOptionIndex)--;
	selectedOptionWithBreaks--;
	if (playSound)
		Game::Sound::PlayFrontend_default("NAV_UP_DOWN");
	activeBreakScrollDirection = 1;
}
void Menu::Down(bool playSound)
{
	(*activeOptionIndex)++;
	selectedOptionWithBreaks++;
	if (playSound)
		Game::Sound::PlayFrontend_default("NAV_UP_DOWN");
	activeBreakScrollDirection = 2;
}
void Menu::Bottom(bool playSound)
{
	*activeOptionIndex = totalOptionCount;
	selectedOptionWithBreaks = totalOptionCount;
	if (playSound)
		Game::Sound::PlayFrontend_default("NAV_UP_DOWN");
	activeBreakScrollDirection = 1;
}
void Menu::Top(bool playSound)
{
	*activeOptionIndex = 1;
	selectedOptionWithBreaks = 1;
	if (playSound)
		Game::Sound::PlayFrontend_default("NAV_UP_DOWN");
	activeBreakScrollDirection = 2;
}
bool Menu::IsLastDrawnOptionSelected()
{
	return currentOptionCount == *activeOptionIndex;
}
bool Menu::IsSelectionAtBottom()
{
	return *activeOptionIndex >= totalOptionCount;
}
bool Menu::IsSelectionAtTop()
{
	return *activeOptionIndex <= 1;
}
bool Menu::IsSelectionPastDrawnOptions()
{
	return *activeOptionIndex > currentOptionCount;
}
void Menu::SetPreviousMenu()
{
	if (OnSubBack != nullptr)
	{
		OnSubBack();
		OnSubBack = nullptr;
	}

	activeSubmenu = submenuHistory[menuHistoryIndex]; // Get previous submenu from history and set as active submenu
	selectedOptionIndex = optionSelectionHistory[menuHistoryIndex]; // Get last selected option from history and set as current selected option

	submenuHistory[menuHistoryIndex] = -2;
	optionSelectionHistory[menuHistoryIndex] = -2;

	menuHistoryIndex--; // Decrement history index by 1
	currentOptionCount = 0; // Reset option print variable
	totalOptionCount = 0; // Reset total option count variable
	Game::Sound::PlayFrontend_default("BACK"); // Play sound

	*activeOptionIndex = selectedOptionIndex;

}

void Menu::NewSetMenu(INT sub_index)
{
	if (menuHistoryIndex >= 99)
		return; // Array bounds safety - max depth reached
	menuHistoryIndex++; //Increment history index
	submenuHistory[menuHistoryIndex] = activeSubmenu; // Store current submenu index in history
	activeSubmenu = sub_index; // Set new submenu as current submenu

	optionSelectionHistory[menuHistoryIndex] = *activeOptionIndex; // Store currently selected option in history
	selectedOptionIndex = 1; selectedOptionWithBreaks = 1; // Set new selected option as first option in submenu

	currentOptionCount = 0; // Reset currently printing option var
	totalOptionCount = 0; // Reset total number of options var"

	*activeOptionIndex = selectedOptionIndex; //SetSub_new complete

}


void Menu::SetSub_closed()
{
	//Game::RequestScript("cellphone_controller");
	ENABLE_ALL_CONTROL_ACTIONS(0);
	ENABLE_ALL_CONTROL_ACTIONS(2);
	Game::Sound::PlayFrontend_default("BACK");

	lastOpenedSubmenu = activeSubmenu;
	activeSubmenu = SUB::CLOSED;

	// if the current sub is stored in Menu::lastOpenedSubmenu, it can be reopened on menuOpen.
	// This way, the binds can be used in any submenu and that submenu can be reopened instantly
	// But this isn't possible due to the infobox loop below

	/*for (auto& su : Menu::submenuHistory) su = SUB::CLOSED;
	activeSubmenu = SUB::CLOSED;*/
}

void Menu::glare_test()
{
	if (FreeCamMode::IsActive())
	{
		//Label_unloadglare:;
		scaleform_menuGlare.Unload();
	}

	if (!scaleform_menuGlare.Load("MP_MENU_GLARE")) return;

	scaleform_menuGlare.PushFunction("SET_DATA_SLOT");
	scaleform_menuGlare.PushFloat(0.0f); // glare_test_camstuff(_0x5B4E4C817FCC2DFB(2).z, 0.0f, 360.0f)
	scaleform_menuGlare.PopFunction();
	static float offsetx = 0.034f;
	static float offsety = 0.033f;
	/*SET_SCRIPT_GFX_ALIGN(0, 0);
	SET_SCRIPT_GFX_ALIGN_PARAMS(0.0f, 0.0f, 0.0f, 0.0f);
	RESET_SCRIPT_GFX_ALIGN();*/

	Vector2 enhancedPos = { offsetx + 0.4800f + menuPos.x, offsety + 0.4850f + menuPos.y };
	Vector2 legacyPos = { 0.4800f + menuPos.x, 0.4850f + menuPos.y };
	static Vector2 size = { 0.9800f, 0.9100f };
	//Vector2 pos = { _global_glare_pos.x + menuPos.x, _global_glare_pos.y + menuPos.y };
	//Vector2& size = _global_glare_size;
	
	scaleform_menuGlare.Render2DScreenSpace(g_isEnhanced? enhancedPos : legacyPos, size, { titletext.R, titletext.G, titletext.A, titlebox.A });
}

void Menu::set_opened_IB()
{
	if (!numberInputActive)
		add_IB(INPUT_CELLPHONE_SELECT, "ITEM_SELECT");
	if (activeSubmenu != SUB::MAINMENU)
		add_IB(INPUT_FRONTEND_RRIGHT, "ITEM_BACK");
	else
		add_IB(INPUT_FRONTEND_RRIGHT, "ITEM_EXIT");

	numberInputActive = false;
}
void Menu::add_IB(ControllerInput button_id, std::string string_val)
{
	vIB.push_back({ button_id, (string_val), false });
}
void Menu::add_IB(VirtualKey::VirtualKey button_id, std::string string_val)
{
	vIB.push_back({ button_id, (string_val), true });
}
void Menu::add_IB(ScaleformButton button_id, std::string string_val)
{
	vIB.push_back({ int(button_id) + 1000, (string_val), false });
}
void Menu::add_IB(ControllerInput button_id, ControllerInput button2_id, std::string string_val)
{
	vIB.push_back({ button_id, (string_val), false, button2_id });
}
void Menu::add_IB(VirtualKey::VirtualKey button_id, VirtualKey::VirtualKey button2_id, std::string string_val)
{
	vIB.push_back({ button_id, (string_val), true, button2_id });
}
std::string Menu::get_key_IB(const Scaleform_IbT& ib)
{
	if (ib.button == -3)
		return "";

	// '%' packs several keycaps into one slot. The scaleform draws them in reverse string
	// order, so a combo's second member leads the id.
	if (ib.isKey)
	{
		if (ib.button2 == -1)
			return Keybinds::KeyboardKeyIbId((UINT16)ib.button);
		return Keybinds::KeyboardKeyIbId((UINT16)ib.button2) + "%"
			+ Keybinds::KeyboardKeyIbId((UINT16)ib.button);
	}

	if (ib.button2 == -1)
		return GET_CONTROL_INSTRUCTIONAL_BUTTONS_STRING(2, ib.button, 1);
	return std::string(GET_CONTROL_INSTRUCTIONAL_BUTTONS_STRING(2, ib.button2, 1)) + "%"
		+ GET_CONTROL_INSTRUCTIONAL_BUTTONS_STRING(2, ib.button, 1);
}
void Menu::draw_IB()
{
	if (vIB.empty() || UPDATE_ONSCREEN_KEYBOARD() == 0 || hideHUD)//IS_HUD_HIDDEN())
	{
		//instructional_buttons.Unload();
		return;
	}

	if (!instructional_buttons.Load("instructional_buttons"))
		return;

	instructional_buttons.PushFunction("CLEAR_ALL");
	instructional_buttons.PopFunction();

	instructional_buttons.PushFunction("SET_MAX_WIDTH");
	instructional_buttons.PushFloat(100.0f);
	instructional_buttons.PopFunction();

	instructional_buttons.PushFunction("TOGGLE_MOUSE_BUTTONS");
	instructional_buttons.PushBoolean(true);
	instructional_buttons.PopFunction();

	for (UINT8 i = 0; i < vIB.size(); i++)
	{
		instructional_buttons.PushFunction("SET_DATA_SLOT");
		instructional_buttons.PushInteger(i);

		if (vIB[i].button >= 1000) // Direct scaleform button index
		{
			instructional_buttons.PushInteger(vIB[i].button - 1000);
			instructional_buttons.PushTextComponent(vIB[i].text);
		}
		else
		{
			instructional_buttons.PushString2(get_key_IB(vIB[i]));
			instructional_buttons.PushTextComponent(vIB[i].text);
			if (vIB[i].isKey)
			{
				instructional_buttons.PushBoolean(false);
				instructional_buttons.PushInteger(-1);
			}
			else
			{
				instructional_buttons.PushBoolean(true);
				instructional_buttons.PushInteger(vIB[i].button);
			}
		}
		instructional_buttons.PopFunction();
	}

	instructional_buttons.PushFunction("SET_BACKGROUND_COLOUR");
	instructional_buttons.PushRGBA(RGBA(0, 0, 0, 80));
	instructional_buttons.PopFunction();

	instructional_buttons.PushFunction("DRAW_INSTRUCTIONAL_BUTTONS");
	instructional_buttons.PushInteger(0);
	instructional_buttons.PopFunction();

	SET_SCRIPT_GFX_ALIGN(76, 66); // Safezone
	SET_SCRIPT_GFX_ALIGN_PARAMS(0.0f, 0.0f, 0.0f, 0.0f); // Offset
	RESET_SCRIPT_GFX_ALIGN(); // Safezone end

	instructional_buttons.Render2D();

	vIB.clear();
}

void Menu::sub_handler()
{
	static bool firstRun = true, isClosed = true;
	if(firstRun) 
	{
		addlog(ige::LogType::LOG_TRACE, "First Run sub_handler");;
	}
	if (activeSubmenu == SUB::CLOSED)
	{
		if (!isClosed)
		{
			addlog(ige::LogType::LOG_TRACE, "Sub Closed");;
			isClosed = true;
		}
		while_closed();
	}
	else
	{
		if (isClosed)
		{
			addlog(ige::LogType::LOG_TRACE, "Sub Opened");;
			isClosed = false;
		}
		submenu_switch();
		draw_description();

		if (Menu::selectedOptionIndex > Menu::currentOptionCount) { Menu::selectedOptionIndex = Menu::currentOptionCount + 1; Menu::Up(false); }
		else if (Menu::selectedOptionIndex < 1) { Menu::selectedOptionIndex = 0; Menu::Down(false); }

		//// These czechs is kill
		//if (selectedOptionIndex < 1) selectedOptionIndex = 1;
		//else if (selectedOptionIndex > totalOptionCount) selectedOptionIndex = totalOptionCount;

		if (pendingSubmenu != -1)
		{
			NewSetMenu(pendingSubmenu);
			pendingSubmenu = -1;
		}

		while_opened();
	}

	while_stopanim();

	if (GET_GAME_TIMER() >= nextDeferredActionTime)
	{
		nextDeferredActionTime = GET_GAME_TIMER() + 810; // Delay for rainbow related loops
		if (nextDeferredActionTime > INT_MAX - 1000) nextDeferredActionTime = 0;
	}
	firstRun = false;
}

//--------------------------------MouseSupport---------------------------------------------------

bool MouseSupport::mouseSelectionConfirmed = 0;
INT MouseSupport::mouseSelectedOptionIndex = -1;
std::vector<MouseSupport::ItemNumber> MouseSupport::visibleItems;
INT MouseSupport::ItemNumberToItemNumberOnScreen(INT itemNumber)
{
	/*if (itemNumber >= visibleItems.size() + Menu::currentBreakCount)
	{
	return -1;
	}*/
	for (auto& it : visibleItems)
	{
		if (itemNumber == it.menuOptionIndex)
			return it.screenRowIndex;
	}
	return -1;
}

Vector2 MouseSupport::ItemNumberToItemCoords(INT itemNumber)
{
	INT itemNumberOnScreen = ItemNumberToItemNumberOnScreen(itemNumber);

	if (itemNumberOnScreen < 0)
		return Vector2(-1, -1);

	return Vector2(0.16f + menuPos.x, (itemNumberOnScreen * 0.035f) + 0.1415f + menuPos.y);

}

void MouseSupport::Tick()
{
	Menu::activeOptionIndex = Menu::usingMouseInput ? &MouseSupport::mouseSelectedOptionIndex : &Menu::selectedOptionIndex;

	mouseSelectionConfirmed = false;

	if (Menu::usingMouseInput && Menu::activeSubmenu != SUB::CLOSED)
	{
		// sometimes hover/selected gets set to 0 temp fix 
		if (mouseSelectedOptionIndex < 1)
			mouseSelectedOptionIndex = Menu::selectedOptionIndex;
		if (Menu::totalOptionCount > 0 && mouseSelectedOptionIndex > Menu::totalOptionCount)
			mouseSelectedOptionIndex = Menu::selectedOptionIndex;

		DisableControls();

		if (IS_DISABLED_CONTROL_JUST_PRESSED(2, INPUT_AIM))
		{
			if (Menu::activeSubmenu == SUB::MAINMENU)
				Menu::SetSub_closed();
			else
				Menu::SetPreviousMenu();
		}

		if (Menu::activeSubmenu != SUB::CLOSED)
		{
			DoMouseTick();
		}

		// Keep selectedOptionIndex in sync so the scroll window follows the selection
		Menu::selectedOptionIndex = mouseSelectedOptionIndex;
	}
}

void MouseSupport::DisableControls()
{
	std::vector<ControllerInput> list
	{
		INPUT_ATTACK,
		INPUT_ATTACK2,
		INPUT_AIM,
		INPUT_VEH_ATTACK,
		INPUT_VEH_ATTACK2,
		INPUT_WEAPON_WHEEL_NEXT,
		INPUT_WEAPON_WHEEL_PREV,
		INPUT_SELECT_NEXT_WEAPON,
		INPUT_SELECT_PREV_WEAPON,
		INPUT_FRONTEND_ACCEPT,
		INPUT_FRONTEND_AXIS_X,
		INPUT_FRONTEND_AXIS_Y,
		INPUT_FRONTEND_CANCEL,
		INPUT_FRONTEND_SELECT,
		INPUT_CURSOR_SCROLL_UP,
		INPUT_CURSOR_SCROLL_DOWN,
		INPUT_CURSOR_X,
		INPUT_CURSOR_Y,
		INPUT_LOOK_LR,
		INPUT_LOOK_UD,
		INPUT_VEH_FLY_YAW_LEFT,
		INPUT_VEH_FLY_YAW_RIGHT,
		INPUT_VEH_FLY_ROLL_LR,
		INPUT_VEH_FLY_PITCH_UD,
		INPUT_VEH_HANDBRAKE
	};

	for (auto& control : list)
	{
		DISABLE_CONTROL_ACTION(0, control, true);
		DISABLE_CONTROL_ACTION(2, control, true);
	}
	//not sure if needed 
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_UP, true);
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_DOWN, true);
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_LEFT, true);
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_RIGHT, true);
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_ACCEPT, true);
	DISABLE_CONTROL_ACTION(2, INPUT_FRONTEND_CANCEL, true);
}

void MouseSupport::DoMouseTick()
{

	//Vector2& safezoneOffset = GetSafezoneBounds();

	SET_MOUSE_CURSOR_THIS_FRAME();
	SET_MOUSE_CURSOR_STYLE(1);

	DoScrollChecks();


	Vector2 pos;
	for (auto& item : visibleItems)
	{
		pos = ItemNumberToItemCoords(item.menuOptionIndex);

		if (IsMouseInBounds(pos, Vector2(0.20f, 0.035f)))
		{
			// hover highlight
			DRAW_RECT(pos.x, pos.y, 0.20f, 0.035f, selectionhi.R, selectionhi.G, selectionhi.B, selectionhi.A / 3, false);

			if (IS_DISABLED_CONTROL_JUST_PRESSED(0, INPUT_ATTACK))
			{
				//mouseSelectionConfirmed = false;
				if (mouseSelectedOptionIndex != item.menuOptionIndex)
					mouseSelectedOptionIndex = item.menuOptionIndex;
				else
				{
					mouseSelectionConfirmed = true; // used for proper highlight, execute press
				}
			}
		}


	}

}

void MouseSupport::DrawOptionHighlight()
{
	if (Menu::totalOptionCount < 1)
		return;

	Vector2 pos = ItemNumberToItemCoords(MouseSupport::mouseSelectedOptionIndex);
	Vector2 size = { 0.20f, 0.035f };

	if (Menu::useGradientBackgrounds)
		DRAW_SPRITE("CommonMenu", "Gradient_Nav", pos.x, pos.y, size.x, size.y, 0.0f, selectionhi.R, selectionhi.G, selectionhi.B, selectionhi.A, false, 0);
	else
		DRAW_RECT(pos.x, pos.y, size.x, size.y, selectionhi.R, selectionhi.G, selectionhi.B, selectionhi.A, false);

}

Vector2 MouseSupport::GetSafezoneBounds()
{
	float g = GET_SAFE_ZONE_SIZE(); // Safezone size.
	g = (g * 100) - 90;
	g = 10 - g;

	const float hmp = 5.4f;
	int screenw, screenh;
	GET_ACTUAL_SCREEN_RESOLUTION(&screenw, &screenh);
	float ratio = (float)screenw / screenh;
	float wmp = ratio * hmp;

	return Vector2(round(g * wmp) / 1920, round(g * hmp) / 1080);
}

Vector2 MouseSupport::MousePosition()
{
	//auto& res = MouseSupport::GetScreenResolutionMantainRatio();
	Vector2 pos;

	pos.x = GET_DISABLED_CONTROL_NORMAL(2, INPUT_CURSOR_X); //idk
	pos.y = GET_DISABLED_CONTROL_NORMAL(2, INPUT_CURSOR_Y);

	return pos;
}
bool MouseSupport::IsMouseInBounds(Vector2 const& boxCentre, Vector2 const& boxSize)
{
	Vector2 pos = MousePosition();

	return (pos.x >= boxCentre.x - boxSize.x / 2 && pos.x <= boxCentre.x + boxSize.x / 2)
		&& (pos.y > boxCentre.y - boxSize.y / 2 && pos.y < boxCentre.y + boxSize.y / 2);
}

std::pair<int, int> MouseSupport::GetScreenResolutionMantainRatio()
{
	int screenw, screenh;
	GET_ACTUAL_SCREEN_RESOLUTION(&screenw, &screenh);
	const float height = 1080.0f;
	float ratio = (float)screenw / screenh;
	float width = height * ratio;

	return std::make_pair((int)width, (int)height);
}

void MouseSupport::DoScrollChecks()
{
	if (Menu::totalOptionCount > 0)
	{
		if (IS_DISABLED_CONTROL_PRESSED(0, INPUT_CURSOR_SCROLL_UP))
		{
			if (*Menu::activeOptionIndex > 1)
				Menu::Up();
		}
		else if (IS_DISABLED_CONTROL_PRESSED(0, INPUT_CURSOR_SCROLL_DOWN))
		{
			if (*Menu::activeOptionIndex < Menu::totalOptionCount)
				Menu::Down();
		}
	}
}

//--------------------------------Menu option drawing functions--------------------------------

bool IsOptionPressed()
{
	if (MenuPressTimer::IsButtonTapped(MenuPressTimer::Button::Accept) || MouseSupport::mouseSelectionConfirmed)
	{
		Game::Sound::PlayFrontend_default("SELECT");
		return true;
	}
	return false;
}
bool IsOptionRPressed()
{
	if (MenuPressTimer::IsButtonHeldOrTapped(MenuPressTimer::Button::Right))
	{
		Game::Sound::PlayFrontend_default("NAV_LEFT_RIGHT");
		return true;
	}
	else return false;
}
bool IsOptionLPressed()
{
	if (MenuPressTimer::IsButtonHeldOrTapped(MenuPressTimer::Button::Left))
	{
		Game::Sound::PlayFrontend_default("NAV_LEFT_RIGHT");
		return true;
	}
	else return false;
}

bool null;
int inull;
void nullFunc() { return; }

void AddTitle(std::string text)
{
	text = Language::TranslateToSelected(text);

	if (titleBarStripeVisible)
	{
		Game::Print::SetupDraw(font_title, Vector2(0.26, 0.26), true, false, false, titletext);
		Game::Print::drawstringGXT(text, 0.16f + menuPos.x, 0.1406f + menuPos.y);
		return;
	}

	Game::Print::setupdraw();
	if (titletext.A > 0 && titletext.R > 240 && titletext.G > 240 && titletext.B > 240) SET_TEXT_OUTLINE();
	SET_TEXT_FONT(font_title);

	SET_TEXT_COLOUR(titletext.R, titletext.G, titletext.B, titletext.A);

	if (Menu::centerTitleText)
	{
		SET_TEXT_CENTRE(1);
		currentOptionY = 0.16f; // X coord
	}
	else currentOptionY = 0.066f; // X coord

	auto length = text.length();

	FLOAT offset = 0;

	if (length < 15)
		SET_TEXT_SCALE(0.75f, 0.75f);
	else if (length < 19)
	{
		SET_TEXT_SCALE(0.62f, 0.62f);
		offset = 0.006f;
	}
	else if (length < 23)
	{
		SET_TEXT_SCALE(0.51f, 0.51f);
		offset = 0.011f;
	}
	else offset = 0.015f;//SET_TEXT_SCALE(0.40f, 0.40f);

	Game::Print::drawstringGXT(text, currentOptionY + menuPos.x, 0.1f + offset + menuPos.y);

}
void AddOption(std::string text, bool& option_code_bool, void(&callback)(), int submenu_index, bool show_arrow, bool gxt)
{
	std::string tempChar;

	Menu::currentOptionCount++;

	currentOptionY = 0;
	if ((Menu::selectedOptionIndex < GTA_SCROLLOP && Menu::currentOptionCount <= GTA_MAXOP) || Menu::totalOptionCount <= GTA_MAXOP)
	{
		currentOptionY = Menu::currentOptionCount;
	}
	else
	{
		if (Menu::selectedOptionIndex >= GTA_SCROLLOP)
		{

			if (Menu::selectedOptionIndex > (Menu::totalOptionCount - GTA_BETOP))
			{
				currentOptionY = GTA_SCROLLOP + (GTA_BETOP - (Menu::totalOptionCount - Menu::currentOptionCount));
			}
			else
			{
				currentOptionY = GTA_SCROLLOP + (Menu::currentOptionCount - Menu::selectedOptionIndex);
			}
		}
	}
	if (currentOptionY > GTA_MAXOP || currentOptionY <= 0) return;

	// store on screen item number in array
	if (Menu::currentOptionCount == 1) MouseSupport::visibleItems.clear();
	MouseSupport::visibleItems.push_back({ Menu::currentOptionCount, (int)currentOptionY });

	currentOptionY = currentOptionY * 0.035f + 0.125f;

	Game::Print::setupdraw();
	if (Menu::optionTextStroke) SET_TEXT_OUTLINE();
	if (font_options == 0)
		SET_TEXT_SCALE(0, 0.33f);
	SET_TEXT_FONT(font_options);
	SET_TEXT_COLOUR(optiontext.R, optiontext.G, optiontext.B, optiontext.A);
	if (Menu::usingMouseInput ? Menu::currentOptionCount == MouseSupport::mouseSelectedOptionIndex : Menu::currentOptionCount == Menu::selectedOptionIndex)
	{
		if (font_selection == 2 || font_selection == 7) tempChar = "  ~b~=="; // Font unsafe
		else tempChar = "  ~b~>"; // Font safe

		SET_TEXT_FONT(font_selection);
		SET_TEXT_COLOUR(selectedtext.R, selectedtext.G, selectedtext.B, selectedtext.A);
		if (IsOptionPressed())
		{
			/*if (&option_code_bool != &null)*/ option_code_bool = true;
			callback();
			if (submenu_index != -1)
				Menu::pendingSubmenu = submenu_index;
		}
	}
	else
	{
		if (font_options == 2 || font_options == 7)
			tempChar = "  ~b~=="; // Font unsafe
		else
			tempChar = "  ~b~>"; // Font safe
	}

	text = Language::TranslateToSelected(text);

	if (show_arrow || submenu_index != -1)
	{
		//Menu::possibleNameOfactiveSubmenumenu = text;
		if (!gxt)
			text += tempChar;
	}
	if (gxt)
	{
		if (Menu::centerOptionText)
		{
			SET_TEXT_CENTRE(1);
			Game::Print::drawstringGXT(text, 0.16f + menuPos.x, currentOptionY + menuPos.y);
		}
		else
			Game::Print::drawstringGXT(text, 0.066f + menuPos.x, currentOptionY + menuPos.y);
	}
	else
	{
		if (Menu::centerOptionText)
		{
			SET_TEXT_CENTRE(1);
			Game::Print::drawstring(text, 0.16f + menuPos.x, currentOptionY + menuPos.y);
		}
		else
			Game::Print::drawstring(text, 0.066f + menuPos.x, currentOptionY + menuPos.y);
	}
}
inline void AddOption(std::ostream& os, bool& option_code_bool, void(&callback)(), int submenu_index, bool show_arrow, bool gxt)
{
	AddOption(dynamic_cast<std::ostringstream&>(os).str(), option_code_bool, callback, submenu_index, show_arrow, gxt);
}
void AddOptionDescription(const std::string& text)
{
	if (Menu::currentOptionCount == *Menu::activeOptionIndex)
		Menu::selectedOptionDescription = text;
}
void OptionStatus(BOOL status)
{
	if (currentOptionY < 0.6325f && currentOptionY > 0.1425f)
	{
		if (!HAS_STREAMED_TEXTURE_DICT_LOADED("mprankbadge")) REQUEST_STREAMED_TEXTURE_DICT("mprankbadge", 0);

		Vector2 res = { 0.022f, 0.03f };

		if (status == 0)
		{
			DRAW_SPRITE("mprankbadge", "rankglobe_21x21_colour", get_xcoord_at_menu_rightEdge(res.x, 0.0f, true), currentOptionY + 0.0166f + menuPos.y, res.x, res.y, 0.0f, 255, 102, 102, 250, false, 0);
		}
		else
		{
			DRAW_SPRITE("mprankbadge", "rankglobe_21x21_colour", get_xcoord_at_menu_rightEdge(res.x, 0.0f, true), currentOptionY + 0.0166f + menuPos.y, res.x, res.y, 0.0f, 102, 255, 102, 250, false, 0);
		}
	}
}
void AddToggle(const std::string& text, bool& loop_variable, bool& extra_option_code_ON, bool& extra_option_code_OFF, bool gxt)
{
	null = 0;
	AddOption(text, null, nullFunc, -1, false, gxt);

	if (null) {
		loop_variable = !loop_variable;
		if (loop_variable != 0) extra_option_code_ON = true;
		else extra_option_code_OFF = true;
	}

	OptionStatus(loop_variable); // Display ON/OFF
}
void AddToggle(const std::string& text, bool& loop_variable, void(&callback_ON)(), void(&callback_OFF)(), bool gxt)
{
	null = 0;
	AddOption(text, null, nullFunc, -1, false, gxt);

	if (null) {
		loop_variable = !loop_variable;
		if (loop_variable != 0) callback_ON();
		else callback_OFF();
	}

	OptionStatus(loop_variable); // Display ON/OFF
}
void AddLocal(const std::string& text, BOOL condition, bool& option_code_ON, bool& option_code_OFF, bool gxt)
{
	null = 0;
	AddOption(text, null, nullFunc, -1, false, gxt);
	if (null)
	{
		if (condition == 0) option_code_ON = true;
		else option_code_OFF = true;
	}

	OptionStatus(condition); // Display ON/OFF
}
void AddLocal(const std::string& text, BOOL condition, void(&callback_ON)(), void(&callback_OFF)(), bool gxt)
{
	null = 0;
	AddOption(text, null, nullFunc, -1, false, gxt);
	if (null)
	{
		if (condition == 0) callback_ON();
		else callback_OFF();
	}

	OptionStatus(condition); // Display ON/OFF
}
void AddBreak(std::string text)
{
	Menu::currentOptionCount++; Menu::currentBreakCount++;

	currentOptionY = 0;
	if ((Menu::selectedOptionIndex < GTA_SCROLLOP && Menu::currentOptionCount <= GTA_MAXOP) || Menu::totalOptionCount <= GTA_MAXOP)
	{
		currentOptionY = Menu::currentOptionCount;
	}
	else
	{
		if (Menu::selectedOptionIndex >= GTA_SCROLLOP)
		{

			if (Menu::selectedOptionIndex > (Menu::totalOptionCount - GTA_BETOP))
			{
				currentOptionY = GTA_SCROLLOP + (GTA_BETOP - (Menu::totalOptionCount - Menu::currentOptionCount));
			}
			else
			{
				currentOptionY = GTA_SCROLLOP + (Menu::currentOptionCount - Menu::selectedOptionIndex);
			}
		}
	}
	if (currentOptionY > GTA_MAXOP || currentOptionY <= 0) return;

	currentOptionY = currentOptionY * 0.035f + 0.125f;


	Game::Print::setupdraw();
	if (Menu::optionTextStroke) SET_TEXT_OUTLINE();
	SET_TEXT_FONT(font_breaks);
	SET_TEXT_COLOUR(optionbreaks.R, optionbreaks.G, optionbreaks.B, optionbreaks.A);
	if (Menu::currentOptionCount == Menu::selectedOptionIndex)
	{
		switch (Menu::activeBreakScrollDirection)
		{
		case 1: // Up
			if (Menu::selectedOptionIndex <= 1) Menu::Bottom();
			else Menu::Up();
			break;
		case 2: default: // Down
			if (Menu::selectedOptionIndex >= Menu::totalOptionCount) Menu::Top();
			else Menu::Down();
			break;
		}

	}

	text = Language::TranslateToSelected(text);

	if (Menu::centerBreakText)
	{
		SET_TEXT_CENTRE(1);
		Game::Print::drawstringGXT(text, 0.16f + menuPos.x, currentOptionY + menuPos.y);
	}
	else
	{
		Game::Print::drawstringGXT(text, 0.066f + menuPos.x, currentOptionY + menuPos.y);
	}

}
void AddNumber(const std::string& text, double value, __int8 decimal_places, bool& A_PRESS, bool& RIGHT_PRESS, bool& LEFT_PRESS, bool gxt)
{
	null = 0;
	AddOption(text, null, nullFunc, -1, false, gxt);

	if (currentOptionY < 0.6325f && currentOptionY > 0.1425f)
	{
		FLOAT newXpos;
		Game::Print::SetupDraw(0, Vector2(0.26, 0.26), true, true, Menu::optionTextStroke, optiontext);
		if (Menu::IsLastDrawnOptionSelected())
		{
			if (&RIGHT_PRESS != &null && &LEFT_PRESS != &null)
			{
				Vector3 textureRes = GET_TEXTURE_RESOLUTION("CommonMenu", "arrowright");
				textureRes.x /= (Game::defaultScreenRes.first * 2);
				textureRes.y /= (Game::defaultScreenRes.second * 2);
				newXpos = get_xcoord_at_menu_rightEdge(textureRes.x - 0.005, 0.0f, true);
				DRAW_SPRITE("CommonMenu", "arrowright", newXpos, currentOptionY + 0.016f + menuPos.y, textureRes.x, textureRes.y, 0.0f, selectedtext.R, selectedtext.G, selectedtext.B, selectedtext.A, false, 0); // Right
				newXpos = get_xcoord_at_menu_rightEdge(textureRes.x - 0.005, textureRes.x - 0.005 + Game::Print::GetTextWidth(value, decimal_places), true);
				DRAW_SPRITE("CommonMenu", "arrowleft", newXpos, currentOptionY + 0.016f + menuPos.y, textureRes.x, textureRes.y, 0.0f, selectedtext.R, selectedtext.G, selectedtext.B, selectedtext.A, false, 0); // Left

				Game::Print::SetupDraw(0, Vector2(0.26, 0.26), true, true, Menu::optionTextStroke, selectedtext);
				newXpos = get_xcoord_at_menu_rightEdge(Game::Print::GetTextWidth(value, decimal_places), textureRes.x - 0.005, true);
				Game::Print::SetupDraw(0, Vector2(0.26, 0.26), true, true, Menu::optionTextStroke, selectedtext);
			}
			else
			{
				newXpos = get_xcoord_at_menu_rightEdge(Game::Print::GetTextWidth(value, decimal_places), 0.0024f, true);
				Game::Print::SetupDraw(0, Vector2(0.26, 0.26), true, true, Menu::optionTextStroke, selectedtext);
			}
		}
		else
		{
			newXpos = get_xcoord_at_menu_rightEdge(Game::Print::GetTextWidth(value, decimal_places), 0.0024f, true);
			Game::Print::SetupDraw(0, Vector2(0.26, 0.26), true, true, Menu::optionTextStroke, optiontext);
		}

		Game::Print::drawfloat(value, decimal_places, newXpos, currentOptionY + 0.0056 + menuPos.y);
	}

	if (Menu::IsLastDrawnOptionSelected())
	{
		numberInputActive = true;
		if (&A_PRESS != &null) Menu::add_IB(INPUT_CELLPHONE_SELECT, "Input");

		if (null) A_PRESS = true;
		else if (IsOptionRPressed()) RIGHT_PRESS = true;
		else if (IsOptionLPressed()) LEFT_PRESS = true;
	}

}
template<typename T>
bool AddNumberStepper(const std::string& text, T &value, __int8 decimal_places, double step_size, std::optional<double> min, std::optional<double> max, bool gxt, bool wrap)
{
	const T previousValue = value;
	bool enterPressed = false, right = false, left = false;
	AddNumber(text, (double)value, decimal_places, enterPressed, right, left, gxt);
	if (right) value = (T)((double)value + step_size);
	if (left)  value = (T)((double)value - step_size);
	if (enterPressed)
	{
		std::string inputStr = Game::InputBox("", 11U, "", std::to_string(value).substr(0, 10));
		if (inputStr.length() > 0)
		{
			try
			{
				value = (T)std::stod(inputStr);
			}
			catch (...) { Game::Print::PrintErrorInvalidInput(inputStr); }
		}
	}
	if (wrap && min.has_value() && max.has_value())
	{
		if (value > (T)max.value()) value = (T)min.value();
		else if (value < (T)min.value()) value = (T)max.value();
	}
	else
	{
		if (min.has_value() && value < (T)min.value()) value = (T)min.value();
		if (max.has_value() && value > (T)max.value()) value = (T)max.value();
	}
	return value != previousValue;
}
template bool AddNumberStepper<int>(const std::string&, int&, __int8, double, std::optional<double>, std::optional<double>, bool, bool);
template bool AddNumberStepper<float>(const std::string&, float&, __int8, double, std::optional<double>, std::optional<double>, bool, bool);
template bool AddNumberStepper<double>(const std::string&, double&, __int8, double, std::optional<double>, std::optional<double>, bool, bool);
template<typename T>
void AddNumberMultiplier(const std::string& text, T &value, __int8 decimal_places, double multiplier, std::optional<double> min, std::optional<double> max, bool invert, bool gxt)
{
	bool enterPressed = false, right = false, left = false;
	AddNumber(text, (double)value, decimal_places, enterPressed, right, left, gxt);
	if (invert) std::swap(right, left);
	if (right) value = (T)((double)value * multiplier);
	if (left)  value = (T)((double)value / multiplier);
	if (enterPressed)
	{
		std::string inputStr = Game::InputBox("", 5U, "", std::to_string(value));
		if (inputStr.length() > 0)
		{
			try
			{
				value = (T)std::stod(inputStr);
			}
			catch (...) { Game::Print::PrintErrorInvalidInput(inputStr); }
		}
	}
	if (min.has_value() && value < (T)min.value()) value = (T)min.value();
	if (max.has_value() && value > (T)max.value()) value = (T)max.value();
}
template void AddNumberMultiplier<int>(const std::string&, int&, __int8, double, std::optional<double>, std::optional<double>, bool, bool);
template void AddNumberMultiplier<float>(const std::string&, float&, __int8, double, std::optional<double>, std::optional<double>, bool, bool);
template void AddNumberMultiplier<double>(const std::string&, double&, __int8, double, std::optional<double>, std::optional<double>, bool, bool);
void draw_tickol_tick_BNW(const std::string& textureDict, const std::string& normal, const std::string& selected, const RGBA& colour)
{
	if (!HAS_STREAMED_TEXTURE_DICT_LOADED(textureDict.c_str())) REQUEST_STREAMED_TEXTURE_DICT(textureDict.c_str(), 0);
	std::string textureName;
	if (Menu::IsLastDrawnOptionSelected())
		textureName = selected;
	else textureName = normal;
	Vector3 texture_res = GET_TEXTURE_RESOLUTION(textureDict.c_str(), textureName.c_str());
	texture_res.x /= (Game::defaultScreenRes.first * 2);
	texture_res.y /= (Game::defaultScreenRes.second * 2);
	DRAW_SPRITE(textureDict.c_str(), textureName.c_str(), get_xcoord_at_menu_rightEdge(texture_res.x, 0.0f, true), currentOptionY + 0.016f + menuPos.y, texture_res.x, texture_res.y, 0.0f, 255, 255, 255, colour.A, false, 0);

}
inline void draw_tickol_tick(TICKOL tickType, float rotation)
{
	RGBA* colour = &optiontext;
	if (Menu::IsLastDrawnOptionSelected()) colour = &selectedtext;
	std::string textureDict, textureName;
	Vector3 texture_res;

	switch (tickType)
	{
	case TICKOL::TICK: textureDict = "CommonMenu"; textureName = "shop_tick_icon"; break;
	case TICKOL::TICK2: textureDict = "crosstheline"; textureName = "timer_largetick_32"; break;
	case TICKOL::CROSS: textureDict = "crosstheline"; textureName = "timer_largecross_32"; break;

	case TICKOL::ARROWRIGHT: textureDict = "CommonMenu"; textureName = "arrowright"; break;
	case TICKOL::ARROWLEFT: textureDict = "CommonMenu"; textureName = "arrowleft"; break;

	case TICKOL::MANWON: textureDict = "CommonMenuTU"; textureName = "last_team_standing"; break;

	case TICKOL::SKULL_DM: textureDict = "CommonMenuTU"; textureName = "deathmatch"; break;
	case TICKOL::SKULL_TDM: textureDict = "CommonMenuTU"; textureName = "team_deathmatch"; break;

	case TICKOL::CARBANG_DM: textureDict = "CommonMenuTU"; textureName = "vehicle_deathmatch"; break;

	case TICKOL::SMALLNEWSTAR: textureDict = "CommonMenu"; textureName = "shop_new_star"; break;

	case TICKOL::PERCENTAGESTICKER: textureDict = "mpshopsale"; textureName = "saleicon"; break;

	case TICKOL::BOXTICK:
		draw_tickol_tick_BNW("CommonMenu", "shop_box_tick", "shop_box_tickb", *colour);
		return; break;
	case TICKOL::BOXCROSS:
		draw_tickol_tick_BNW("CommonMenu", "shop_box_cross", "shop_box_crossb", *colour);
		return; break;
	case TICKOL::BOXBLANK:
		draw_tickol_tick_BNW("CommonMenu", "shop_box_blank", "shop_box_blankb", *colour);
		return; break;

	case TICKOL::CARTHING:
		draw_tickol_tick_BNW("CommonMenu", "shop_garage_icon_a", "shop_garage_icon_b", *colour);
		return; break;

	case TICKOL::BIKETHING:
		draw_tickol_tick_BNW("CommonMenu", "shop_garage_bike_icon_a", "shop_garage_bike_icon_b", *colour);
		return; break;

	case TICKOL::WEAPONTHING:
		draw_tickol_tick_BNW("CommonMenu", "shop_gunclub_icon_a", "shop_gunclub_icon_b", *colour);
		return; break;

	case TICKOL::TATTOOTHING:
		draw_tickol_tick_BNW("CommonMenu", "shop_tattoos_icon_a", "shop_tattoos_icon_b", *colour);
		return; break;

	case TICKOL::MAKEUPTHING:
		draw_tickol_tick_BNW("CommonMenu", "shop_makeup_icon_a", "shop_makeup_icon_b", *colour);
		return; break;

	case TICKOL::MASKTHING:
		draw_tickol_tick_BNW("CommonMenu", "shop_mask_icon_a", "shop_mask_icon_b", *colour);
		return; break;

		//case TICKOL::


	}

	if (!HAS_STREAMED_TEXTURE_DICT_LOADED(textureDict.c_str())) REQUEST_STREAMED_TEXTURE_DICT(textureDict.c_str(), 0);
	texture_res = GET_TEXTURE_RESOLUTION(textureDict.c_str(), textureName.c_str());
	texture_res.x /= (Game::defaultScreenRes.first * 2);
	texture_res.y /= (Game::defaultScreenRes.second * 2);

	DRAW_SPRITE(textureDict.c_str(), textureName.c_str(), get_xcoord_at_menu_rightEdge(texture_res.x, 0.0f, true), currentOptionY + 0.016f + menuPos.y, texture_res.x, texture_res.y, rotation, colour->R, colour->G, colour->B, colour->A, false, 0);

}
void AddTickol(const std::string& text, BOOL condition, bool& option_code_ON, bool& option_code_OFF, TICKOL tickTrue, TICKOL tickFalse, bool gxt, float rotationTrue, float rotationFalse)
{
	null = 0;
	AddOption(text, null, nullFunc, -1, false, gxt);

	if (currentOptionY < 0.6325f && currentOptionY > 0.1425f)
	{
		if (condition)
		{
			if (tickTrue != TICKOL::NONE) draw_tickol_tick(tickTrue, rotationTrue);
		}
		else
		{
			if (tickFalse != TICKOL::NONE) draw_tickol_tick(tickFalse, rotationFalse);
		}
	}

	if (null)
	{
		if (condition == 0) option_code_ON = true;
		else option_code_OFF = true;
	}
}
void AddTickol(const std::string& text, BOOL condition, void(&callback_ON)(), void(&callback_OFF)(), TICKOL tickTrue, TICKOL tickFalse, bool gxt, float rotationTrue, float rotationFalse)
{
	null = 0;
	AddOption(text, null, nullFunc, -1, false, gxt);

	if (currentOptionY < 0.6325f && currentOptionY > 0.1425f)
	{
		if (condition)
		{
			if (tickTrue != TICKOL::NONE) draw_tickol_tick(tickTrue, rotationTrue);
		}
		else
		{
			if (tickFalse != TICKOL::NONE) draw_tickol_tick(tickFalse, rotationFalse);
		}
	}

	if (null)
	{
		if (condition == 0) callback_ON();
		else callback_OFF();
	}
}
template<typename TA>
inline void AddTexter(const std::string& text, int selectedindex, const TA& textarray, bool& A_PRESS, bool& RIGHT_PRESS, bool& LEFT_PRESS, bool gxt)
{
	null = 0;
	AddOption(text, null, nullFunc, -1, false, gxt);

	if (currentOptionY < 0.6325f && currentOptionY > 0.1425f)
	{
		std::string chartickStr;
		if (selectedindex < 0 || (selectedindex >= textarray.size()))
		{
			chartickStr = std::to_string(selectedindex);
		}
		else
		{
			chartickStr = textarray.at(selectedindex);
		}

		chartickStr = DOES_TEXT_LABEL_EXIST(chartickStr.c_str()) ? GET_FILENAME_FOR_AUDIO_CONVERSATION(chartickStr.c_str()) : Language::TranslateToSelected(chartickStr);
		FLOAT newXpos;
		Game::Print::SetupDraw(0, Vector2(0.26, 0.26), true, true, Menu::optionTextStroke, optiontext);

		if (Menu::IsLastDrawnOptionSelected())
		{
			if (&RIGHT_PRESS != &null && &LEFT_PRESS != &null)
			{
				Vector3 textureRes = GET_TEXTURE_RESOLUTION("CommonMenu", "arrowright");
				textureRes.x /= (Game::defaultScreenRes.first * 2);
				textureRes.y /= (Game::defaultScreenRes.second * 2);
				newXpos = get_xcoord_at_menu_rightEdge(textureRes.x - 0.005, 0.0f, true);
				DRAW_SPRITE("CommonMenu", "arrowright", newXpos, currentOptionY + 0.016f + menuPos.y, textureRes.x, textureRes.y, 0.0f, selectedtext.R, selectedtext.G, selectedtext.B, selectedtext.A, false, 0); // Right
				newXpos = get_xcoord_at_menu_rightEdge(textureRes.x - 0.005, textureRes.x - 0.005 + Game::Print::GetTextWidth(chartickStr), true);
				DRAW_SPRITE("CommonMenu", "arrowleft", newXpos, currentOptionY + 0.016f + menuPos.y, textureRes.x, textureRes.y, 0.0f, selectedtext.R, selectedtext.G, selectedtext.B, selectedtext.A, false, 0); // Left

				Game::Print::SetupDraw(0, Vector2(0.26, 0.26), true, true, Menu::optionTextStroke, selectedtext);
				newXpos = get_xcoord_at_menu_rightEdge(Game::Print::GetTextWidth(chartickStr), textureRes.x - 0.005, true);
				Game::Print::SetupDraw(0, Vector2(0.26, 0.26), true, true, Menu::optionTextStroke, selectedtext);
			}
			else
			{
				newXpos = get_xcoord_at_menu_rightEdge(Game::Print::GetTextWidth(chartickStr), 0.0024f, true);
				Game::Print::SetupDraw(0, Vector2(0.26, 0.26), true, true, Menu::optionTextStroke, selectedtext);
			}
		}
		else
		{
			newXpos = get_xcoord_at_menu_rightEdge(Game::Print::GetTextWidth(chartickStr), 0.0024f, true);
			Game::Print::SetupDraw(0, Vector2(0.26, 0.26), true, true, Menu::optionTextStroke, optiontext);
		}

		Game::Print::drawstring(chartickStr, newXpos, currentOptionY + 0.0056 + menuPos.y);
	}

	if (Menu::IsLastDrawnOptionSelected())
	{
		numberInputActive = true;
		if (&A_PRESS != &null) Menu::add_IB(INPUT_CELLPHONE_SELECT, "Input");

		if (null) A_PRESS = true;
		else if (IsOptionRPressed()) RIGHT_PRESS = true;
		else if (IsOptionLPressed()) LEFT_PRESS = true;

	}

}
int AddTexterCycler(const std::string& label, int currentIdx, const std::vector<std::string>& opts, bool &pressed)
{
	bool right = false, left = false;
	AddTexter(label, currentIdx, opts, pressed, right, left);
	if (right && currentIdx < (int)opts.size() - 1) currentIdx++;
	if (left && currentIdx > 0) currentIdx--;
	return currentIdx;
}
int AddTexterCycler(const std::string& label, int currentIdx, const std::vector<std::string>& opts)
{
	bool discarded = false;
	return AddTexterCycler(label, currentIdx, opts, discarded);
}
void AddTexter(const std::string& text, int selectedindex, const std::vector<std::string>& textarray, bool& A_PRESS, bool& RIGHT_PRESS, bool& LEFT_PRESS, bool gxt)
{
	AddTexter<std::vector<std::string>>(text, selectedindex, textarray, A_PRESS, RIGHT_PRESS, LEFT_PRESS, gxt);
}

void AddKeybindOption(const std::string& label, const std::string& bindText, const std::string& description, bool& A_PRESS, bool capturingThis)
{
	null = 0;
	AddOption(label, null, nullFunc, -1, false, false);

	if (currentOptionY < 0.6325f && currentOptionY > 0.1425f)
	{
		std::string shownText = bindText;
		if (capturingThis)
			shownText = (GetTickCount() / 400) % 2 ? "Press a key..." : "";
		else if (bindText.empty())
			shownText = "None";

		Game::Print::SetupDraw(0, Vector2(0.26, 0.26), true, true, Menu::optionTextStroke,
			Menu::IsLastDrawnOptionSelected() ? selectedtext : optiontext);
		FLOAT newXpos = get_xcoord_at_menu_rightEdge(Game::Print::GetTextWidth(shownText), 0.0024f, true);
		Game::Print::drawstring(shownText, newXpos, currentOptionY + 0.0056f + menuPos.y);
	}

	AddOptionDescription(description);

	if (Menu::IsLastDrawnOptionSelected())
	{
		if (&A_PRESS != &null)
			Menu::add_IB(INPUT_CELLPHONE_SELECT, "Input");
		if (null) A_PRESS = true;
	}
}



void AddPresetColourOptionsPreviews(UINT8 const r, UINT8 const g, UINT8 const b)
{
	Vector2 res = { 0.1f, 0.0889f };

	FLOAT x_coord = 0.324f + menuPos.x;
	if (menuPos.x > 0.45f) x_coord = menuPos.x - 0.003f;

	DRAW_RECT(x_coord, currentOptionY + 0.044f + menuPos.y, res.x + 0.003f, res.y + 0.003f, 0, 0, 0, 212, false);

	DRAW_RECT(x_coord, currentOptionY + 0.044f + menuPos.y, res.x, res.y, r, g, b, 255, false);
}
void AddPresetColourOptionsPreview(const RgbS& rgb)
{
	AddPresetColourOptionsPreviews(rgb.R, rgb.G, rgb.B);
}
void AddPresetColourOptionsPreviews(const RGBA& rgb)
{
	AddPresetColourOptionsPreviews(rgb.R, rgb.G, rgb.B);
}
bool AddPresetColourOptions(INT& r, INT& g, INT& b)
{
	bool bPressed = false;
	for (auto& colol : _vNeonColours)
	{
		null = 0;
		AddTickol(colol.name.c_str(), r == colol.rgb.R && g == colol.rgb.G && b == colol.rgb.B, null, null);
		if (null)
		{
			r = colol.rgb.R;
			g = colol.rgb.G;
			b = colol.rgb.B;
			bPressed = true;
		}

	if (Menu::IsLastDrawnOptionSelected())
			AddPresetColourOptionsPreviews(colol.rgb.R, colol.rgb.G, colol.rgb.B);
	}
	return bPressed;
}












