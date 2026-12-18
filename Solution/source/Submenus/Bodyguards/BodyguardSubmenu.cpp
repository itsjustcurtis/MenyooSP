#include "BodyguardManagement.h"
#include "BodyguardSettings.h"
#include "BodyguardSpawn.h"
#include "../../Menu/submenu_enum.h"
#include "../../Scripting/GTAped.h"
#include "../../Submenus/PedComponentChanger.h"
#include "BodyguardMenu.h"
#include "../../Submenus/WeaponOptions.h"
#include "../../Scripting/WeaponIndivs.h"
#include "../../Scripting/Camera.h"
#include "../../Scripting/World.h"
#include "../..//Natives/natives.h"
#include "../../Util/StringManip.h"

#include <algorithm>
#include <iterator>
#include <string>

namespace sub
{
    void ComponentChanger();
}

namespace sub::WeaponIndivs_catind
{
    extern int& selectedCategory;
}

namespace sub::BodyguardMenu
{
    void SetSelectedBodyguardAsActivePed() { g_activePedHandle = SelectedBodyguard->Handle.Handle(); }
    void BodyguardEntityOps()
    {
        std::string title = "Bodyguard";

        if (SelectedBodyguard)
        {
            if (SelectedBodyguard->Handle.Exists())
            {
                if (!SelectedBodyguard->Name.empty())
                {
                    title = SelectedBodyguard->Name;
                }
                else if (!SelectedBodyguard->hashName.empty())
                {
                    title = SelectedBodyguard->hashName;
                }
                else
                {
                    auto model = SelectedBodyguard->Handle.Model();
                    title = IntToHexString(model.hash, true);
                }
            }
            else
            {
                title = "Bodyguard (missing)";
            }
        }

        AddTitle(title);

        if (!SelectedBodyguard)
        {
            AddOption("No bodyguard selected");
            return;
        }

        if (!SelectedBodyguard->Handle.Exists())
        {
            AddOption("Bodyguard no longer exists");
            return;
        }

        AddOption("Wardrobe", null, SetSelectedBodyguardAsActivePed, SUB::COMPONENTS);
        AddOption("Voice Changer", null, SetSelectedBodyguardAsActivePed, SUB::VOICECHANGER);
        AddOption("Weapons", null, nullFunc, SUB::BODYGUARD_WEAPONCATEGORIES);
        AddOption("Secondary Weapon", null, nullFunc, SUB::BODYGUARD_SECONDARYWEAPON);
        AddOption("Loadouts", null, nullFunc, SUB::BODYGUARD_LOADOUTS);

        auto weaponLabel = [](unsigned long hash) -> std::string
            {
                return hash == 0 ? std::string("None") : GetWeaponLabel(hash, true);
            };

        AddOption("~italic~Primary: " + weaponLabel(GetBodyguardSlotWeapon(*SelectedBodyguard, false)), null);
        AddOption("~italic~Secondary: " + weaponLabel(GetBodyguardSlotWeapon(*SelectedBodyguard, true)), null);
    }

    void BodyguardWeaponOps()
    {
        if (!SelectedBodyguard || !SelectedBodyguard->Handle.Exists())
            return;

        Ped ped = SelectedBodyguard->Handle.GetHandle();

        g_WeaponOpsPedOverride = ped;
        g_WeaponOpsPlayerOverride = -1;
        g_WeaponMenuPedOverride = ped;


        WeaponIndivs_catind::Sub_CategoriesList();

        g_WeaponOpsPedOverride = 0;
        g_WeaponOpsPlayerOverride = -1;
        g_WeaponMenuPedOverride = 0;
    }

    static const char* const kBodyguardWeaponCategories[] =
    {
        "Pistols",
        "Submachine Guns",
        "Machine Guns",
        "Assault Rifles",
        "Shotguns",
        "Sniper Rifles",
        "Heavy Weapons"
    };

    void BodyguardWeaponCategories()
    {
        AddTitle("Weapons");

        if (!SelectedBodyguard)
        {
            AddOption("No bodyguard selected");
            return;
        }

        if (!SelectedBodyguard->Handle.Exists())
        {
            AddOption("Bodyguard no longer exists");
            return;
        }

        g_activePedHandle = SelectedBodyguard->Handle.GetHandle();
        g_activePlayerId = -1;
        g_WeaponTargetType = WeaponTargetType::TargetPed;
        g_WeaponTargetPed = g_activePedHandle;

        for (const char* categoryName : kBodyguardWeaponCategories)
        {
            auto it = std::find(WeaponIndivs::vCategoryNames.begin(), WeaponIndivs::vCategoryNames.end(), std::string(categoryName));
            if (it == WeaponIndivs::vCategoryNames.end())
                continue;

            bool bPressed = false;
            AddOption(*it, bPressed, nullFunc, -1, true);
            if (bPressed)
            {
                WeaponIndivs_catind::selectedCategory = (int)std::distance(WeaponIndivs::vCategoryNames.begin(), it);
                Menu::pendingSubmenu = SUB::WEAPONOPS_INDIVS_CATEGORY;
            }
        }
    }

    void BodyguardSecondaryWeapon()
    {
        AddTitle("Secondary Weapon");

        if (!SelectedBodyguard)
        {
            AddOption("No bodyguard selected");
            return;
        }

        if (!SelectedBodyguard->Handle.Exists())
        {
            AddOption("Bodyguard no longer exists");
            return;
        }

        BodyguardEntity& bg = *SelectedBodyguard;

        bool bChoose = false;
        AddOption("Choose Secondary Weapon", bChoose);
        AddOptionDescription("Only some weapons can be used in vehicles.");
        if (bChoose)
        {
            bg.EditingSecondary = true;
            Menu::pendingSubmenu = SUB::BODYGUARD_WEAPONCATEGORIES;
        }

        bool bClear = false;
        AddOption("Clear Secondary Weapon", bClear);
        AddOptionDescription("Removes the bodyguard's secondary weapon.");
        if (bClear)
            ClearBodyguardSecondaryWeapon(bg);
    }

    void BodyguardWeaponLoadoutOps()
    {
        if (!SelectedBodyguard || !SelectedBodyguard->Handle.Exists())
            return;

        Ped ped = SelectedBodyguard->Handle.GetHandle();

        g_WeaponOpsPedOverride = ped;
        g_WeaponOpsPlayerOverride = -1;
        g_WeaponMenuPedOverride = ped;

        if (g_WeaponOpsPedOverride != 0)
        {
            g_activePedHandle = g_WeaponOpsPedOverride;
            g_activePlayerId = g_WeaponOpsPlayerOverride;
        }
        else
        {
            g_activePedHandle = PLAYER::PLAYER_PED_ID();
            g_activePlayerId = PLAYER::PLAYER_ID();
        }

        WeaponsLoadouts_catind::Sub_Loadouts_InItem();

        g_WeaponOpsPedOverride = 0;
        g_WeaponOpsPlayerOverride = -1;
        g_WeaponMenuPedOverride = 0;
    }

}

#include "..\..\Menu\submenu_switch.h"
#include "..\..\Menu\submenu_enum.h"
REGISTER_SUBMENU(BODYGUARD_ENTITYOPS, sub::BodyguardMenu::BodyguardEntityOps)
REGISTER_SUBMENU(BODYGUARD_WEAPONOPS, sub::BodyguardMenu::BodyguardWeaponOps)
REGISTER_SUBMENU(BODYGUARD_WEAPONCATEGORIES, sub::BodyguardMenu::BodyguardWeaponCategories)
REGISTER_SUBMENU(BODYGUARD_SECONDARYWEAPON, sub::BodyguardMenu::BodyguardSecondaryWeapon)