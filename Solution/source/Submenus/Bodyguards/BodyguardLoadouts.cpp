#include "BodyguardLoadouts.h"
#include "BodyguardManagement.h"
#include "BodyguardSettings.h"
#include "BodyguardMenu.h"

#include "../../macros.h"
#include "../../Menu/Menu.h"
#include "../../Scripting/Game.h"
#include "../../Util/ExePath.h"
#include "../../Util/StringManip.h"

#include <Windows.h>
#include <cstdio>
#include <string>
#include <vector>
#include <pugixml\src\pugixml.hpp>

namespace sub::BodyguardMenu
{
    static std::string s_selectedLoadout;

    static std::string EnsureLoadoutDir()
    {
        static std::string dir;
        if (dir.empty())
        {
            dir = GetPathffA(Pathff::BodyguardLoadout, false);
            CreateDirectoryA(dir.c_str(), NULL);
        }
        return dir;
    }

    static void WriteWeaponNode(pugi::xml_node parent, const char* nodeName, const BodyguardWeaponData& data)
    {
        if (data.WeaponHash == 0)
            return;

        auto nodeWeapon = parent.append_child(nodeName);
        nodeWeapon.append_attribute("hash") = IntToHexString(data.WeaponHash, true).c_str();
        nodeWeapon.append_attribute("tint") = data.Tint;

        auto nodeComponents = nodeWeapon.append_child("Components");
        for (const auto& comp : data.Components)
        {
            auto nodeComponent = nodeComponents.append_child("Component");
            nodeComponent.append_attribute("hash") = IntToHexString(comp.first, true).c_str();
            nodeComponent.append_attribute("livery") = comp.second;
        }
    }

    static bool ReadWeaponNode(pugi::xml_node node, BodyguardWeaponData& out)
    {
        out = BodyguardWeaponData();
        if (!node)
            return false;

        out.WeaponHash = node.attribute("hash").as_uint();
        out.Tint = node.attribute("tint").as_int();

        for (auto nodeComponent = node.child("Components").first_child(); nodeComponent; nodeComponent = nodeComponent.next_sibling())
        {
            out.Components.push_back({ nodeComponent.attribute("hash").as_uint(), nodeComponent.attribute("livery").as_int() });
        }
        return out.WeaponHash != 0;
    }

    static bool SaveLoadoutFile(const BodyguardEntity& bg, const std::string& filePath)
    {
        pugi::xml_document doc;

        auto nodeDecleration = doc.append_child(pugi::node_declaration);
        nodeDecleration.append_attribute("version") = "1.0";
        nodeDecleration.append_attribute("encoding") = "ISO-8859-1";

        auto nodeLoadout = doc.append_child("BodyguardLoadout");
        nodeLoadout.append_attribute("menyoo_ver") = MENYOO_CURRENT_VER_;

        WriteWeaponNode(nodeLoadout, "Primary", GetBodyguardSlotData(bg, false));
        WriteWeaponNode(nodeLoadout, "Secondary", GetBodyguardSlotData(bg, true));

        return doc.save_file((const char*)filePath.c_str());
    }

    static bool LoadLoadoutFile(BodyguardEntity& bg, const std::string& filePath)
    {
        pugi::xml_document doc;
        if (doc.load_file((const char*)filePath.c_str()).status != pugi::status_ok)
            return false;

        auto nodeLoadout = doc.child("BodyguardLoadout");
        if (!nodeLoadout)
            return false;

        BodyguardWeaponData primary, secondary;
        ReadWeaponNode(nodeLoadout.child("Primary"), primary);
        ReadWeaponNode(nodeLoadout.child("Secondary"), secondary);

        ApplyBodyguardLoadout(bg, primary, secondary);
        return true;
    }

    void BodyguardLoadouts()
    {
        AddTitle("Bodyguard Loadouts");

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

        const std::string dir = EnsureLoadoutDir();

        bool bSave = false;
        AddOption("Save Current Loadout", bSave);
        AddOptionDescription("Saves this bodyguard's primary and secondary weapons, with attachments and tints, to a file.");
        if (bSave)
        {
            std::string inputStr = Game::InputBox("", 28U, "Enter loadout name:");
            if (inputStr.length() > 0)
            {
                if (!IsSafePath(inputStr))
                {
                    Game::Print::ShowNotification("~r~Error:", "Invalid characters in name.");
                }
                else if (SaveLoadoutFile(*SelectedBodyguard, dir + "\\" + inputStr + ".xml"))
                {
                    Game::Print::PrintBottomLeft("Loadout ~b~saved~s~.");
                }
                else
                {
                    Game::Print::PrintBottomLeft("~r~Error:~s~ Unable to save loadout.");
                }
            }
        }

        std::vector<std::string> files;
        get_all_filenames_with_extension(dir, ".xml", files, false);

        AddBreak("---Found Files---");

        if (files.empty())
            AddOption("No loadouts saved yet", null);

        for (const auto& name : files)
        {
            bool bPressed = false;
            AddOption(name, bPressed);
            if (bPressed)
            {
                s_selectedLoadout = name;
                Menu::pendingSubmenu = SUB::BODYGUARD_LOADOUTS_INITEM;
                return;
            }
        }
    }

    void BodyguardLoadouts_InItem()
    {
        AddTitle(s_selectedLoadout);

        if (!SelectedBodyguard || !SelectedBodyguard->Handle.Exists())
        {
            AddOption("Bodyguard no longer exists", null);
            return;
        }

        const std::string dir = EnsureLoadoutDir();
        const std::string filePath = dir + "\\" + s_selectedLoadout + ".xml";

        bool bApply = false, bRename = false, bOverwrite = false, bDelete = false;

        AddOption("Apply", bApply);
        AddOptionDescription("Replaces this bodyguard's primary and secondary weapons with this loadout.");
        AddOption("Rename File", bRename);
        AddOption("Overwrite File", bOverwrite);
        AddOptionDescription("Replaces this file with the bodyguard's current primary and secondary.");
        AddOption("Delete File", bDelete);

        if (bApply)
        {
            if (LoadLoadoutFile(*SelectedBodyguard, filePath))
                Game::Print::PrintBottomLeft("Loadout ~b~applied~s~.");
            else
                Game::Print::PrintBottomLeft("~r~Error~s~ applying loadout.");
        }

        if (bRename)
        {
            std::string inputStr = Game::InputBox("", 28U, "Enter new name:", s_selectedLoadout);
            if (inputStr.length())
            {
                if (!IsSafePath(inputStr))
                {
                    Game::Print::ShowNotification("~r~Error:", "Invalid characters in name.");
                }
                else if (std::rename(filePath.c_str(), (dir + "\\" + inputStr + ".xml").c_str()) == 0)
                {
                    s_selectedLoadout = inputStr;
                    Game::Print::PrintBottomLeft("File ~b~renamed~s~.");
                }
                else
                {
                    Game::Print::ShowNotification("~r~Error", "renaming file.");
                }
            }
        }

        if (bOverwrite)
        {
            if (SaveLoadoutFile(*SelectedBodyguard, filePath))
                Game::Print::PrintBottomLeft("File ~b~overwritten~s~.");
            else
                Game::Print::ShowNotification("~r~Error:", "Unable to overwrite file.");
        }

        if (bDelete)
        {
            if (std::remove(filePath.c_str()) == 0)
                Game::Print::PrintBottomLeft("File ~b~deleted~s~.");
            else
                Game::Print::ShowNotification("~r~Error", "deleting file.");
            Menu::SetPreviousMenu();
            Menu::Up();
            return;
        }
    }
}


#include "..\..\Menu\submenu_switch.h"
#include "..\..\Menu\submenu_enum.h"
REGISTER_SUBMENU(BODYGUARD_LOADOUTS, sub::BodyguardMenu::BodyguardLoadouts)
REGISTER_SUBMENU(BODYGUARD_LOADOUTS_INITEM, sub::BodyguardMenu::BodyguardLoadouts_InItem)