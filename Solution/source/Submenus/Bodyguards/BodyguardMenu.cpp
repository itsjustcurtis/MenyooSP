#include "BodyguardMenu.h"

#include "../../Menu/Menu.h"
#include "../../Scripting/Game.h"
#include "../../Natives/natives2.h"
#include "../../Submenus/Spooner/Submenus.h"
#include "../../Submenus/PedAnimation.h"
#include "../../Submenus/PedModelChanger.h"
#include "../../Submenus/PedSpeech.h"

#include <functional>
#include <algorithm>
#include <vector>
#include <string>
#include "../../Menu/Routine.h"
#include "../../Misc/MeteorShower.h"
#include "../../Scripting/GTAvehicle.h"
#include "../../Scripting/Model.h"
#include "../../Submenus/Spooner/MenuOptions.h"
#include "../../Scripting/ModelNames.h"
#include "../../Util/StringManip.h"
#include "../../Util\ExePath.h"
#include "../../Submenus/Spooner/EntityManagement.h"
#include "../../Submenus/Spooner/SpoonerEntity.h"
#include "../../Util/FileLogger.h"

#include "BodyguardManagement.h"
#include "BodyguardSettings.h"
#include "BodyguardSpawn.h"

#include "../../Scripting/GTAblip.h"
#include "../../Scripting/WeaponIndivs.h"
#include "../../Scripting/enums.h"
using namespace sub::BodyguardMenu;

namespace sub::BodyguardMenu
{
    int armor = 200;
    int health = 200;
    bool godmode = true;
    int blipIcon = 270;   // 270 = "Enemy", 1 = Standard, 280 = Friend, 480 = VIP
    int currentFormation = 0;
}

static constexpr int BLIP_COLOUR_BLUELIGHT = 3;

void sub::BodyguardMenu::RemoveBodyguardBlip(Ped ped)
{
    if (!ped || !ENTITY::DOES_ENTITY_EXIST(ped))
        return;

    int idx = BodyguardManagement::GetBodyguardIndexInDb(GTAentity(ped));
    if (idx >= 0 && BodyguardDb[idx].BlipHandle != 0)
    {
        GTAblip stored(BodyguardDb[idx].BlipHandle);
        if (stored.Exists())
            stored.Remove();
        BodyguardDb[idx].BlipHandle = 0;
    }

    Blip blip = GET_BLIP_FROM_ENTITY(ped);
    if (!blip)
        return;

    GTAblip gtaBlip(blip);
    if (gtaBlip.Exists())
        gtaBlip.Remove();
}

void sub::BodyguardMenu::ApplyBodyguardBlip(Ped ped, int icon)
{
    if (!ped || !ENTITY::DOES_ENTITY_EXIST(ped))
        return;

    RemoveBodyguardBlip(ped);

    Blip blip = ADD_BLIP_FOR_ENTITY(ped);
    if (!blip)
        return;

    SET_BLIP_SPRITE(blip, icon);
    SET_BLIP_SCALE(blip, 0.80f);
    SET_BLIP_COLOUR(blip, BLIP_COLOUR_BLUELIGHT);
    SET_BLIP_AS_FRIENDLY(blip, true);
    SET_BLIP_AS_SHORT_RANGE(blip, true);

    int idx = BodyguardManagement::GetBodyguardIndexInDb(GTAentity(ped));
    if (idx >= 0)
        BodyguardDb[idx].BlipHandle = blip;
}

void sub::BodyguardMenu::RefreshAllBodyguardBlips()
{
    for (unsigned int i = 0; i < sub::BodyguardMenu::BodyguardDb.size(); ++i)
    {
        auto& bg = sub::BodyguardMenu::BodyguardDb[i];
        if (!bg.Handle.Exists())
            continue;

        Ped ped = bg.Handle.GetHandle();
        if (!ped || !ENTITY::DOES_ENTITY_EXIST(ped))
            continue;

        int hp = ENTITY::GET_ENTITY_HEALTH(ped);
        if (hp <= 0)
            ApplyBodyguardBlip(ped, 274);
        else
            ApplyBodyguardBlip(ped, sub::BodyguardMenu::blipIcon);
    }
}

void sub::BodyguardMenu::UpdateBodyguardBlipsOnDeath()
{
    for (auto& bg : BodyguardDb)
    {
        if (!bg.Handle.Exists())
            continue;

        Ped ped = bg.Handle.GetHandle();
        if (!ped || !ENTITY::DOES_ENTITY_EXIST(ped))
            continue;

        if (ENTITY::GET_ENTITY_HEALTH(ped) > 0)
            continue;

        Blip blip = GET_BLIP_FROM_ENTITY(ped);
        if (!blip || GET_BLIP_SPRITE(blip) != 274)
            ApplyBodyguardBlip(ped, 274);
    }
}

void sub::BodyguardMenu::UpdateBodyguardBlipVisibility()
{
    for (auto& bg : BodyguardDb)
    {
        if (!bg.Handle.Exists())
            continue;

        Ped ped = bg.Handle.GetHandle();
        if (!ped || !ENTITY::DOES_ENTITY_EXIST(ped))
            continue;

        if (ENTITY::GET_ENTITY_HEALTH(ped) <= 0)
            continue;

        Blip blip = GET_BLIP_FROM_ENTITY(ped);
        if (!blip)
            continue;

        Vehicle veh = GET_VEHICLE_PED_IS_IN(ped, false);
        bool inVehicle = (veh != 0) && PED::IS_PED_IN_VEHICLE(ped, veh, false);

        int wantedAlpha = inVehicle ? 0 : 255;
        if (GET_BLIP_ALPHA(blip) != wantedAlpha)
            SET_BLIP_ALPHA(blip, wantedAlpha);
    }
}

void sub::BodyguardMenu::CleanupDespawnedBodyguards()
{
    bool anyGone = false;

    for (auto& bg : BodyguardDb)
    {
        if (bg.Handle.Exists())
            continue;

        if (bg.BlipHandle != 0)
        {
            GTAblip blip(bg.BlipHandle);
            if (blip.Exists())
                blip.Remove();
            bg.BlipHandle = 0;
        }
        anyGone = true;
    }

    if (!anyGone)
        return;

    GTAentity selectedHandle;
    if (SelectedBodyguard)
        selectedHandle = SelectedBodyguard->Handle;

    BodyguardDb.erase(
        std::remove_if(BodyguardDb.begin(), BodyguardDb.end(),
            [](const BodyguardEntity& e) { return !e.Handle.Exists(); }),
        BodyguardDb.end());

    SelectedBodyguard = nullptr;
    if (selectedHandle.GetHandle() != 0)
    {
        int idx = BodyguardManagement::GetBodyguardIndexInDb(selectedHandle);
        if (idx >= 0)
            SelectedBodyguard = &BodyguardDb[idx];
    }
}

static constexpr int kNoFreeSeat = -3;

static int FindFreeSeatForBodyguard(Vehicle veh, const std::vector<int>& claimed)
{
    const int numSeats = VEHICLE::GET_VEHICLE_MODEL_NUMBER_OF_SEATS(GTAentity(veh).Model().hash);

    for (int seat = 0; seat <= numSeats - 2; ++seat)
    {
        if (std::find(claimed.begin(), claimed.end(), seat) != claimed.end())
            continue;

        if (VEHICLE::IS_VEHICLE_SEAT_FREE(veh, seat, true))
            return seat;
    }
    return kNoFreeSeat;
}

void sub::BodyguardMenu::UpdateBodyguardVehicleWarp()
{
    const int delayMs = GetWarpDelayMs();

    Ped playerPed = PLAYER_PED_ID();
    Vehicle playerVeh = GET_VEHICLE_PED_IS_IN(playerPed, false);
    const bool playerSeated = (playerVeh != 0) && PED::IS_PED_IN_VEHICLE(playerPed, playerVeh, false);

    const int now = GET_GAME_TIMER();
    std::vector<int> claimedSeats;

    for (auto& bg : BodyguardDb)
    {
        if (!bg.Handle.Exists())
            continue;

        Ped ped = bg.Handle.GetHandle();

        const bool shouldWait = delayMs >= 0
            && playerSeated
            && ENTITY::GET_ENTITY_HEALTH(ped) > 0
            && !PED::IS_PED_IN_VEHICLE(ped, playerVeh, false);

        if (!shouldWait)
        {
            bg.WarpWaitStart = 0;
            bg.WarpWaitVehicle = 0;
            continue;
        }

        if (bg.WarpWaitStart == 0 || bg.WarpWaitVehicle != playerVeh)
        {
            bg.WarpWaitStart = now;
            bg.WarpWaitVehicle = playerVeh;
            continue;
        }

        if (now - bg.WarpWaitStart < delayMs)
            continue;

        const int seat = FindFreeSeatForBodyguard(playerVeh, claimedSeats);
        if (seat == kNoFreeSeat)
            continue;

        TASK::TASK_WARP_PED_INTO_VEHICLE(ped, playerVeh, seat);
        PLAY_SOUND_FRONTEND(-1, "GOLF_EAGLE", "HUD_AWARDS", true);
        claimedSeats.push_back(seat);
        bg.WarpWaitStart = 0;
        bg.WarpWaitVehicle = 0;
    }

}

static Hash FindLiveWeapon(Ped ped)
{
    Hash current = 0;
    GET_CURRENT_PED_WEAPON(ped, &current, true);
    if (current != WEAPON_UNARMED && HAS_PED_GOT_WEAPON(ped, current, false))
        return current;

    for (auto* category : WeaponIndivs::vAllWeapons)
    {
        for (const auto& w : *category)
        {
            if (HAS_PED_GOT_WEAPON(ped, w.weaponHash, false))
                return w.weaponHash;
        }
    }
    return 0;
}

static BodyguardWeaponData CaptureBodyguardWeapon(Ped ped, Hash whash)
{
    BodyguardWeaponData data;
    data.WeaponHash = whash;
    data.Tint = GET_PED_WEAPON_TINT_INDEX(ped, whash);

    const auto* info = WeaponIndivs::get_weapon(whash);
    if (info)
    {
        for (const auto& comp : info->components)
        {
            if (HAS_PED_GOT_WEAPON_COMPONENT(ped, whash, comp.hash))
                data.Components.push_back({ comp.hash, GET_PED_WEAPON_COMPONENT_TINT_INDEX(ped, whash, comp.hash) });
        }
    }
    return data;
}

static void RestoreBodyguardWeapon(Ped ped, const BodyguardWeaponData& data)
{
    if (data.WeaponHash == 0)
        return;

    GIVE_WEAPON_TO_PED(ped, data.WeaponHash, 1000, true, true);

    for (const auto& comp : data.Components)
    {
        GIVE_WEAPON_COMPONENT_TO_PED(ped, data.WeaponHash, comp.first);
        if (comp.second > 0)
            SET_PED_WEAPON_COMPONENT_TINT_INDEX(ped, data.WeaponHash, comp.first, comp.second);
    }
    SET_PED_WEAPON_TINT_INDEX(ped, data.WeaponHash, data.Tint);

    int maxAmmo = 0;
    GET_MAX_AMMO(ped, data.WeaponHash, &maxAmmo);
    SET_PED_AMMO(ped, data.WeaponHash, maxAmmo, 0);
    SET_AMMO_IN_CLIP(ped, data.WeaponHash, GET_MAX_AMMO_IN_CLIP(ped, data.WeaponHash, false));

    SET_CURRENT_PED_WEAPON(ped, data.WeaponHash, true);
}

static void SwapBodyguardWeapon(BodyguardEntity& bg, bool toSecondary)
{
    Ped ped = bg.Handle.GetHandle();

    BodyguardWeaponData& leaving = bg.HoldingSecondary ? bg.SecondaryWeapon : bg.PrimaryWeapon;
    BodyguardWeaponData& arriving = toSecondary ? bg.SecondaryWeapon : bg.PrimaryWeapon;

    Hash live = FindLiveWeapon(ped);
    if (live != 0)
        leaving = CaptureBodyguardWeapon(ped, live);

    REMOVE_ALL_PED_WEAPONS(ped, true);
    RestoreBodyguardWeapon(ped, arriving);

    bg.HoldingSecondary = toSecondary;
}

static bool IsBodyguardWeaponEditMenuOpen()
{
    auto current = Menu::activeSubmenu;
    return current == SUB::BODYGUARD_SECONDARYWEAPON
        || current == SUB::BODYGUARD_WEAPONCATEGORIES
        || current == SUB::WEAPONOPS_INDIVS_CATEGORY
        || current == SUB::WEAPONOPS_INDIVS_ITEM
        || current == SUB::WEAPONOPS_INDIVS_ITEM_MODS;
}

void sub::BodyguardMenu::UpdateBodyguardWeapons()
{
    const bool editMenuOpen = IsBodyguardWeaponEditMenuOpen();

    for (auto& bg : BodyguardDb)
    {
        if (!bg.Handle.Exists())
            continue;

        Ped ped = bg.Handle.GetHandle();
        if (ENTITY::GET_ENTITY_HEALTH(ped) <= 0)
            continue;

        if (bg.EditingSecondary && !editMenuOpen)
            bg.EditingSecondary = false;

        if (!bg.EditingSecondary && bg.SecondaryWeapon.WeaponHash == 0 && !bg.HoldingSecondary)
            continue;

        Vehicle veh = GET_VEHICLE_PED_IS_IN(ped, false);
        const bool inVehicle = (veh != 0) && PED::IS_PED_IN_VEHICLE(ped, veh, false);

        const bool wantSecondary = bg.EditingSecondary || inVehicle;
        if (wantSecondary != bg.HoldingSecondary)
            SwapBodyguardWeapon(bg, wantSecondary);
    }
}

unsigned long sub::BodyguardMenu::GetBodyguardSlotWeapon(const BodyguardEntity& bg, bool secondary)
{
    if (secondary == bg.HoldingSecondary)
        return bg.Handle.Exists() ? FindLiveWeapon(bg.Handle.GetHandle()) : 0;

    return secondary ? bg.SecondaryWeapon.WeaponHash : bg.PrimaryWeapon.WeaponHash;
}

void sub::BodyguardMenu::ClearBodyguardSecondaryWeapon(BodyguardEntity& bg)
{
    bg.EditingSecondary = false;

    if (bg.Handle.Exists() && bg.HoldingSecondary)
        SwapBodyguardWeapon(bg, false);

    bg.SecondaryWeapon = BodyguardWeaponData();
}

BodyguardWeaponData sub::BodyguardMenu::GetBodyguardSlotData(const BodyguardEntity& bg, bool secondary)
{
    if (secondary == bg.HoldingSecondary)
    {
        if (!bg.Handle.Exists())
            return BodyguardWeaponData();

        Ped ped = bg.Handle.GetHandle();
        Hash live = FindLiveWeapon(ped);
        return live != 0 ? CaptureBodyguardWeapon(ped, live) : BodyguardWeaponData();
    }

    return secondary ? bg.SecondaryWeapon : bg.PrimaryWeapon;
}

void sub::BodyguardMenu::ApplyBodyguardLoadout(BodyguardEntity& bg, const BodyguardWeaponData& primary, const BodyguardWeaponData& secondary)
{
    if (!bg.Handle.Exists())
        return;

    bg.EditingSecondary = false;
    bg.PrimaryWeapon = primary;
    bg.SecondaryWeapon = secondary;

    Ped ped = bg.Handle.GetHandle();
    Vehicle veh = GET_VEHICLE_PED_IS_IN(ped, false);
    const bool inVehicle = (veh != 0) && PED::IS_PED_IN_VEHICLE(ped, veh, false);
    const bool holdSecondary = inVehicle && secondary.WeaponHash != 0;

    REMOVE_ALL_PED_WEAPONS(ped, true);
    RestoreBodyguardWeapon(ped, holdSecondary ? secondary : primary);
    bg.HoldingSecondary = holdSecondary;
}

void sub::BodyguardMenu::Tick()
{
    if (BodyguardDb.empty())
        return;

    CleanupDespawnedBodyguards();
    UpdateBodyguardBlipsOnDeath();
    UpdateBodyguardBlipVisibility();
    UpdateBodyguardVehicleWarp();
    UpdateBodyguardWeapons();
}

namespace sub
{
    void BodyguardMainMenu()
    {
        bool bHealth_plus = false, bHealth_minus = false, bHealth_input = false;
        bool bArmor_plus = false, bArmor_minus = false, bArmor_input = false;
        int blipIndex = 0;
        static const std::vector<std::pair<int, std::string>> blipOptions =
        {
            { 270, "Enemy" },
            { 1,               "Standard" },
            { 280,             "Friend" },
            { 480,             "VIP" }
        };
        bool bBlipInput = false;
        bool bIcon_Plus = false, bIcon_Minus = false;
        bool oldGodmode = sub::BodyguardMenu::godmode;

        int formationIndex = 0;
        static const std::vector<std::pair<int, std::string>> formationOptions =
        {
            { 0, "Default Formation" },
            { 1, "Circle (Inward)" },
            { 2, "Circle (North)" },
            { 3, "Line" }
        };

        for (size_t i = 0; i < blipOptions.size(); ++i)
        {
            if (blipOptions[i].first == sub::BodyguardMenu::blipIcon)
            {
                blipIndex = (int)i;
                break;
            }
        }

        for (size_t i = 0; i < formationOptions.size(); ++i)
        {
            if (formationOptions[i].first == sub::BodyguardMenu::currentFormation)
            {
                formationIndex = (int)i;
                break;
            }
        }

        bool bFormationInput = false;
        bool bForm_Plus = false, bForm_Minus = false;
        bool bTeleportBodyguards = false;

        AddTitle("Bodyguards");

        AddOption("Spawn Bodyguard", null, nullFunc, SUB::BODYGUARD_SPAWN);
        AddOption("Bodyguard List", null, nullFunc, SUB::BODYGUARD_LIST);

        AddNumber("Default Health", sub::BodyguardMenu::health, 0, bHealth_input, bHealth_plus, bHealth_minus);
        AddOptionDescription("Health for newly spawned bodyguards.");
        if (bHealth_plus && sub::BodyguardMenu::health < INT_MAX) ++sub::BodyguardMenu::health;
        if (bHealth_minus && sub::BodyguardMenu::health > 0) --sub::BodyguardMenu::health;
        if (bHealth_input)
        {
            std::string inputStr = Game::InputBox("", 5U, "", std::to_string(sub::BodyguardMenu::health));
            if (!inputStr.empty())
            {
                try { sub::BodyguardMenu::health = std::stoi(inputStr); }
                catch (...) { Game::Print::PrintErrorInvalidInput(inputStr); }
            }
        }

        AddNumber("Default Armor", sub::BodyguardMenu::armor, 0, bArmor_input, bArmor_plus, bArmor_minus);
        AddOptionDescription("Armour for newly spawned bodyguards.");
        if (bArmor_plus && sub::BodyguardMenu::armor < INT_MAX) ++sub::BodyguardMenu::armor;
        if (bArmor_minus && sub::BodyguardMenu::armor > 0) --sub::BodyguardMenu::armor;
        if (bArmor_input)
        {
            std::string inputStr = Game::InputBox("", 5U, "", std::to_string(sub::BodyguardMenu::armor));
            if (!inputStr.empty())
            {
                try { sub::BodyguardMenu::armor = std::stoi(inputStr); }
                catch (...) { Game::Print::PrintErrorInvalidInput(inputStr); }
            }
        }

        AddToggle("Godmode", sub::BodyguardMenu::godmode);
        AddOptionDescription("New bodyguards are invincible.");

        if (oldGodmode != sub::BodyguardMenu::godmode)
        {
            for (unsigned int i = 0; i < sub::BodyguardMenu::BodyguardDb.size(); ++i)
            {
                auto& bg = sub::BodyguardMenu::BodyguardDb[i];
                if (!bg.Handle.Exists()) continue;

                Ped ped = bg.Handle.GetHandle();
                if (sub::BodyguardMenu::godmode) SetPedInvincibleOn(ped);
                else SetPedInvincibleOff(ped);
            }
        }

        AddTexter("Bodyguard Blip", 0, { blipOptions[blipIndex].second }, bBlipInput, bIcon_Plus, bIcon_Minus);
        AddOptionDescription("Map blip style for bodyguards.");

        if (bIcon_Plus)
        {
            addlog(ige::LogType::LOG_TRACE, "Bodyguard Blip Plus Pressed");
            blipIndex = (blipIndex + 1) % blipOptions.size();
            sub::BodyguardMenu::blipIcon = blipOptions[blipIndex].first;
            sub::BodyguardMenu::RefreshAllBodyguardBlips();
            addlog(ige::LogType::LOG_DEBUG, "Bodyguard Blip Set: " + std::to_string(blipIndex));
        }
        if (bIcon_Minus)
        {
            addlog(ige::LogType::LOG_TRACE, "Bodyguard Blip Minus Pressed");
            blipIndex = (blipIndex == 0 ? (int)blipOptions.size() - 1 : blipIndex - 1);
            sub::BodyguardMenu::blipIcon = blipOptions[blipIndex].first;
            sub::BodyguardMenu::RefreshAllBodyguardBlips();
            addlog(ige::LogType::LOG_DEBUG, "Bodyguard Blip Set: " + std::to_string(blipIndex));
        }

        AddTexter("Formation", 0, { formationOptions[formationIndex].second }, bFormationInput, bForm_Plus, bForm_Minus);
        AddOptionDescription("How bodyguards position themselves around you.");

        if (bForm_Plus)
        {
            addlog(ige::LogType::LOG_TRACE, "Formation Plus Pressed");
            formationIndex = (formationIndex + 1) % formationOptions.size();
            sub::BodyguardMenu::currentFormation = formationOptions[formationIndex].first;
            int playerGroup = PLAYER::GET_PLAYER_GROUP(PLAYER::PLAYER_ID());
            PED::SET_GROUP_FORMATION(playerGroup, formationOptions[formationIndex].first);
            addlog(ige::LogType::LOG_DEBUG, "Formation Set: " + std::to_string(formationIndex));
        }
        if (bForm_Minus)
        {
            addlog(ige::LogType::LOG_TRACE, "Formation Minus Pressed");
            formationIndex = (formationIndex == 0 ? (int)formationOptions.size() - 1 : formationIndex - 1);
            sub::BodyguardMenu::currentFormation = formationOptions[formationIndex].first;
            int playerGroup = PLAYER::GET_PLAYER_GROUP(PLAYER::PLAYER_ID());
            PED::SET_GROUP_FORMATION(playerGroup, formationOptions[formationIndex].first);
            addlog(ige::LogType::LOG_DEBUG, "Formation Set: " + std::to_string(formationIndex));
        }

        sub::BodyguardMenu::AddWarpDelayOption();

        AddOption("Bring Bodyguards To Self", bTeleportBodyguards);
        AddOptionDescription("Teleports all bodyguards to you.");

        if (bTeleportBodyguards)
        {
            Ped playerPed = PLAYER_PED_ID();
            if (ENTITY::DOES_ENTITY_EXIST(playerPed))
            {
                Vector3 playerPos = ENTITY::GET_ENTITY_COORDS(playerPed, true);
                Vector3 forward = ENTITY::GET_ENTITY_FORWARD_VECTOR(playerPed);

                float baseDist = 3.0f;
                float spacing = 0.75f;
                int placed = 0;

                for (unsigned int i = 0; i < sub::BodyguardMenu::BodyguardDb.size(); ++i)
                {
                    auto& bg = sub::BodyguardMenu::BodyguardDb[i];
                    if (!bg.Handle.Exists())
                        continue;

                    Ped ped = bg.Handle.GetHandle();

                    Vector3 targetPos =
                        playerPos +
                        (forward * baseDist) +
                        Vector3(0.0f, 0.0f, 0.2f) +
                        (forward * (spacing * placed));

                    ENTITY::SET_ENTITY_COORDS_NO_OFFSET(
                        ped,
                        targetPos.x,
                        targetPos.y,
                        targetPos.z,
                        false, false, false
                    );

                    placed++;
                }

                Game::Print::PrintBottomLeft("Bodyguards teleported.");
            }
        }
    }
}


#include "..\..\Menu\submenu_switch.h"
#include "..\..\Menu\submenu_enum.h"
REGISTER_SUBMENU(BODYGUARDMAINMENU, sub::BodyguardMainMenu)
REGISTER_SUBMENU(BODYGUARD_SPAWN, sub::BodyguardMenu::BodyguardSpawn)