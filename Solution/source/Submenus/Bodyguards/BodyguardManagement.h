#pragma once

#include <vector>
#include <string>
#include <utility>

#include "..\..\Scripting/GTAentity.h"
#include "..\..\Natives/types.h"

namespace sub::BodyguardMenu
{
    struct BodyguardWeaponData
    {
        unsigned long WeaponHash = 0;
        int Tint = 0;
        std::vector<std::pair<unsigned long, int>> Components;
    };

    class BodyguardEntity
    {
    public:
        EntityType Type{};
        std::string Name;
        std::string hashName;
        GTAentity Handle;
        int BlipHandle = 0;
        int WarpWaitStart = 0;
        int WarpWaitVehicle = 0;

        BodyguardWeaponData PrimaryWeapon;
        BodyguardWeaponData SecondaryWeapon;
        bool HoldingSecondary = false;
        bool EditingSecondary = false;
    };

    extern std::vector<BodyguardEntity> BodyguardDb;

    bool operator==(const BodyguardEntity& a, const BodyguardEntity& b);
    bool operator!=(const BodyguardEntity& a, const BodyguardEntity& b);

    namespace BodyguardManagement
    {
        unsigned int GetNumberOfBodyguardsSpawned(const EntityType&);
        int GetBodyguardIndexInDb(const GTAentity&);
        int GetBodyguardIndexInDb(const BodyguardEntity&);
        void RemoveBodyguardFromDb(const BodyguardEntity&);
        void DeleteBodyguard(BodyguardEntity&);
        void AddBodyguardToDb(BodyguardEntity ent);

        void ShowArrowAboveEntity(const GTAentity& ent, RGBA colour = { 255, 0, 0, 190 });
    }
}