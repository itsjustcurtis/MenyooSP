#pragma once

#include <string>
#include "../../Menu/Routine.h"
#include "BodyguardManagement.h"

using TargetPed = int;

namespace sub
{
    void BodyguardMainMenu();
}

namespace sub::BodyguardMenu
{
    extern int armor;
    extern int health;
    extern bool godmode;
    extern int blipIcon;

    void ApplyBodyguardBlip(Ped ped, int icon);
    void RemoveBodyguardBlip(Ped ped);
    void RefreshAllBodyguardBlips();
    void UpdateBodyguardBlipsOnDeath();
    void UpdateBodyguardBlipVisibility();
    void CleanupDespawnedBodyguards();
    void UpdateBodyguardVehicleWarp();

    void UpdateBodyguardWeapons();
    unsigned long GetBodyguardSlotWeapon(const BodyguardEntity& bg, bool secondary);
    void ClearBodyguardSecondaryWeapon(BodyguardEntity& bg);

    BodyguardWeaponData GetBodyguardSlotData(const BodyguardEntity& bg, bool secondary);
    void ApplyBodyguardLoadout(BodyguardEntity& bg, const BodyguardWeaponData& primary, const BodyguardWeaponData& secondary);

    void Tick();
}