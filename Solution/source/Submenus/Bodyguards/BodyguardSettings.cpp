#include "BodyguardSettings.h"
#include "BodyguardManagement.h"
#include "../../Menu/Menu.h"
#include "../../Menu/Keybinds.h"
#include "../../Natives/natives.h"
#include "../../Natives/natives2.h"

#include "../../Util/keyboard.h"
#include "../../Scripting/Game.h"
#include "BodyguardMenu.h"

#include <string>
#include <vector>

namespace sub::BodyguardMenu
{
    BodyguardEntity* SelectedBodyguard = nullptr;

    struct WarpDelayOption
    {
        const char* Label;
        int Ms;
    };

    static const WarpDelayOption kWarpDelayOptions[] =
    {
        { "Off",  -1 },
        { "3 s",  3000 },
        { "5 s",  5000 },
        { "8 s",  8000 },
        { "10 s", 10000 },
        { "15 s", 15000 },
    };
    static constexpr int kWarpDelayOptionCount = (int)(sizeof(kWarpDelayOptions) / sizeof(kWarpDelayOptions[0]));

    int WarpDelayIndex = 2;

    int GetWarpDelayMs()
    {
        if (WarpDelayIndex < 0 || WarpDelayIndex >= kWarpDelayOptionCount)
            WarpDelayIndex = 2;
        return kWarpDelayOptions[WarpDelayIndex].Ms;
    }

    void BodyguardList()
    {
        AddTitle("Bodyguard List");

        if (BodyguardDb.empty())
        {
            AddOption("No bodyguards spawned");
            return;
        }

        BodyguardEntity* pBodyguardToDelete = nullptr;

        for (UINT i = 0; i < BodyguardDb.size(); i++)
        {
            auto& bg = BodyguardDb[i];

            if (!bg.Handle.Exists())
                continue;

            bool bPressed = false;

            std::string label = !bg.Name.empty() ? bg.Name : bg.hashName;

            AddOption(label, bPressed, nullFunc, SUB::BODYGUARD_ENTITYOPS);

            if (bPressed)
            {
                SelectedBodyguard = &bg;
            }

            if (Menu::IsLastDrawnOptionSelected())
            {
                if (bg.Handle.Exists())
                    ENTITY::SET_ENTITY_HAS_GRAVITY(bg.Handle.GetHandle(), true);
                sub::BodyguardMenu::BodyguardManagement::ShowArrowAboveEntity(bg.Handle);

                bool bDeletePressed = false;
                Keybinds::AddBindIB("menu_action", "Delete Bodyguard");
                bDeletePressed = Keybinds::WasPressedThisFrame("menu_action");

                if (bDeletePressed)
                {
                    pBodyguardToDelete = &bg;
                }
            }
        }

        if (pBodyguardToDelete)
        {
            sub::BodyguardMenu::BodyguardManagement::DeleteBodyguard(*pBodyguardToDelete);
        }
    }

    void AddWarpDelayOption()
    {
        bool bWarpInput = false, bWarpPlus = false, bWarpMinus = false;
        AddTexter("Vehicle Warp Delay", 0, std::vector<std::string>{ kWarpDelayOptions[WarpDelayIndex].Label },
            bWarpInput, bWarpPlus, bWarpMinus);
        AddOptionDescription("How long a bodyguard can take to get into your vehicle before they're warped into a free seat. Off disables warping.");

        if (bWarpPlus)
            WarpDelayIndex = (WarpDelayIndex + 1) % kWarpDelayOptionCount;
        if (bWarpMinus)
            WarpDelayIndex = (WarpDelayIndex == 0) ? kWarpDelayOptionCount - 1 : WarpDelayIndex - 1;
    }

    void BodyguardOps_()
    {
        AddTitle("Bodyguard Settings");
    }
}


#include "..\..\Menu\submenu_switch.h"
#include "..\..\Menu\submenu_enum.h"
REGISTER_SUBMENU(BODYGUARD_LIST, sub::BodyguardMenu::BodyguardList)
REGISTER_SUBMENU(BODYGUARD_SETTINGS, sub::BodyguardMenu::BodyguardOps_)