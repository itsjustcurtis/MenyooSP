#pragma once

#include "BodyguardManagement.h"
#include "../../Menu/Menu.h"

namespace sub::BodyguardMenu
{
    void BodyguardList();
    void BodyguardOps_();

    extern BodyguardEntity* SelectedBodyguard;

    extern int WarpDelayIndex;
    int GetWarpDelayMs();
    void AddWarpDelayOption();
}