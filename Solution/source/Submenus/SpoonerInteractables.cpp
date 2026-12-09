#include "SpoonerInteractables.h"
#include "Menu/Menu.h"
#include "Scripting/Game.h"
#include "Scripting/Model.h"
#include "Submenus/Spooner/EntityManagement.h"
#include "Scripting/GTAped.h"
#include "Scripting/GTAentity.h"
#include "Submenus/Spooner/Submenus.h"
#include "Scripting/World.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <Scripting/CustomHelpText.h>

namespace sub::Spooner::Interactables
{
	// ========================================================================
	//  1. MODEL HASHES
	// ========================================================================
	static const Hash CashStack = GET_HASH_KEY("h4_prop_h4_cash_stack_01a");
	static const Hash WeedStack = GET_HASH_KEY("h4_prop_h4_weed_stack_01a");
	static const Hash GoldStack = GET_HASH_KEY("h4_prop_h4_gold_stack_01a");
	static const Hash CokeStack = GET_HASH_KEY("h4_prop_h4_coke_stack_01a");
	static const Hash BookStack = GET_HASH_KEY("m24_2_prop_m42_book_stack_01a");
	static const Hash ServerStack = GET_HASH_KEY("m24_2_prop_m42_server_stack_01a");
	static const Hash HarddriveStack = GET_HASH_KEY("m24_2_prop_m42_harddrive_stack_01a");
	static const Hash BagFallback = GET_HASH_KEY("h4_p_h4_m_bag_var22_arm_s");

	static const Hash ContainerClosed = GET_HASH_KEY("m23_2_prop_m32_container_01a");
	static const Hash ContainerOpened = GET_HASH_KEY("m23_2_prop_m32_container_01b");
	static const Hash Container_MW_Closed = GET_HASH_KEY("m23_1_prop_m31_container_01a");
	static const Hash Container_MW_Opened = GET_HASH_KEY("m23_1_prop_m31_container_01b");

	static const Hash BagPro2 = GET_HASH_KEY("p_ld_heist_bag_s_pro2_s");
	static const Hash BagVar01 = GET_HASH_KEY("ch_p_m_bag_var01_arm_s");
	static const Hash BagVar02 = GET_HASH_KEY("ch_p_m_bag_var02_arm_s");
	static const Hash BagVar04 = GET_HASH_KEY("ch_p_m_bag_var04_arm_s");
	static const Hash BagVar05 = GET_HASH_KEY("ch_p_m_bag_var05_arm_s");
	static const Hash BagVar06 = GET_HASH_KEY("ch_p_m_bag_var06_arm_s");
	static const Hash BagVar07 = GET_HASH_KEY("ch_p_m_bag_var07_arm_s");
	static const Hash BagVar08 = GET_HASH_KEY("ch_p_m_bag_var08_arm_s");
	static const Hash BagVar09 = GET_HASH_KEY("ch_p_m_bag_var09_arm_s");
	static const Hash BagVar10 = GET_HASH_KEY("ch_p_m_bag_var10_arm_s");
	static const Hash BagVar22 = GET_HASH_KEY("xm3_p_xm3_m_bag_var22_arm_s");
	static const Hash BagVar22_Green = GET_HASH_KEY("m23_2_p_m32_m_bag_var22_arm_s_g");

	static const Hash TrContainer01a = GET_HASH_KEY("tr_prop_tr_container_01a");
	static const Hash TrContainer01b = GET_HASH_KEY("tr_prop_tr_container_01b");
	static const Hash TrContainer01c = GET_HASH_KEY("tr_prop_tr_container_01c");
	static const Hash TrContainer01d = GET_HASH_KEY("tr_prop_tr_container_01d");
	static const Hash TrContainer01e = GET_HASH_KEY("tr_prop_tr_container_01e");
	static const Hash TrContainer01f = GET_HASH_KEY("tr_prop_tr_container_01f");
	static const Hash TrContainer01g = GET_HASH_KEY("tr_prop_tr_container_01g");
	static const Hash TrContainer01h = GET_HASH_KEY("tr_prop_tr_container_01h");
	static const Hash TrContainer01i = GET_HASH_KEY("tr_prop_tr_container_01i");
	static const Hash TrGrinder01a = GET_HASH_KEY("tr_prop_tr_grinder_01a");
	static const Hash TrLock01a = GET_HASH_KEY("tr_prop_tr_lock_01a");
	static const Hash TrContCollision = GET_HASH_KEY("tr_prop_tr_cont_coll_01a");

	static const Hash SmallContainer = GET_HASH_KEY("m25_1_prop_m51_containersmall_01b");
	static const Hash ChainLock = GET_HASH_KEY("h4_prop_h4_chain_lock_01a");
	static const Hash BoltCutters = GET_HASH_KEY("h4_prop_h4_bolt_cutter_01a");

	static const Hash ElectricBox1 = GET_HASH_KEY("h4_prop_h4_elecbox_01a");
	static const Hash ElectricBox2 = GET_HASH_KEY("m24_2_prop_m42_elecbox_01a");

	static const Hash Lever1 = GET_HASH_KEY("m23_1_prop_m31_lever_box_01a");
	static const Hash Lever2 = GET_HASH_KEY("h4_prop_h4_lever_box_01a");
	static const Hash Lever3 = GET_HASH_KEY("m23_2_prop_m32_lever_box_01a");
	static const Hash Lever5AntennaOff = GET_HASH_KEY("h4_prop_h4_ante_off_01a");
	static const Hash Lever5AntennaOn = GET_HASH_KEY("h4_prop_h4_ante_on_01a");

	static const Hash DisplayCase1 = GET_HASH_KEY("h4_prop_h4_glass_disp_01a");
	static const Hash DisplayCase2 = GET_HASH_KEY("h4_prop_h4_glass_disp_01b");
	static const Hash DisplayCase3 = GET_HASH_KEY("h4_prop_h4_glass_cut_01a");
	static const Hash PlasmaCutter = GET_HASH_KEY("h4_prop_h4_cutter_01a");

	static const Hash PericoTarget1A = GET_HASH_KEY("h4_prop_h4_diamond_01a");
	static const Hash PericoTarget1B = GET_HASH_KEY("h4_prop_h4_diamond_disp_01a");
	static const Hash PericoTarget2A = GET_HASH_KEY("h4_prop_h4_necklace_01a");
	static const Hash PericoTarget2B = GET_HASH_KEY("h4_prop_h4_neck_disp_01a");
	static const Hash PericoTarget3 = GET_HASH_KEY("h4_prop_h4_t_bottle_01a");
	static const Hash PericoTarget4 = GET_HASH_KEY("h4_prop_h4_t_bottle_02a");
	static const Hash PericoTarget5 = GET_HASH_KEY("h4_prop_h4_t_bottle_02b");
	static const Hash PericoTarget6 = GET_HASH_KEY("h4_prop_h4_art_pant_01a");

	static const Hash Laptop = GET_HASH_KEY("prop_laptop_01a");
	static const Hash Guitar = GET_HASH_KEY("prop_acc_guitar_01");
	static const Hash GuitarStand = GET_HASH_KEY("sf_prop_sf_acc_stand_01a");

	static const Hash FuseBox = GET_HASH_KEY("reh_prop_reh_b_computer_04a");
	static const Hash FuseBoxOpen = GET_HASH_KEY("reh_prop_reh_b_computer_04b");
	static const Hash FuseFresh = GET_HASH_KEY("reh_prop_reh_fuse_01a");
	static const Hash FuseBlown = GET_HASH_KEY("reh_prop_reh_fuse_01b");

	static const Hash PowerBox = GET_HASH_KEY("xm_prop_x17_powerbox_01");

	static const Hash ClipboardSchedule = GET_HASH_KEY("tr_prop_tr_clipboard_sh_01a");
	static const Hash ClipboardSchedule2 = GET_HASH_KEY("tr_prop_tr_clipboard_sh_01a");

	static const Hash ServerCleanStack = GET_HASH_KEY("tr_prop_tr_corp_servercln_01a");
	static const Hash ServerDrive = GET_HASH_KEY("m24_2_prop_m42_serverdrive_01a");

	static const Hash PaintingCase = GET_HASH_KEY("ch_prop_ch_sec_cabinet_02a");
	static const Hash PaintingDiamondCasino01a = GET_HASH_KEY("ch_prop_vault_painting_01a");
	static const Hash PaintingDiamondCasino01b = GET_HASH_KEY("ch_prop_vault_painting_01b");
	static const Hash PaintingDiamondCasino01c = GET_HASH_KEY("ch_prop_vault_painting_01c");
	static const Hash PaintingDiamondCasino01d = GET_HASH_KEY("ch_prop_vault_painting_01d");
	static const Hash PaintingDiamondCasino01e = GET_HASH_KEY("ch_prop_vault_painting_01e");
	static const Hash PaintingDiamondCasino01f = GET_HASH_KEY("ch_prop_vault_painting_01f");
	static const Hash PaintingDiamondCasino01g = GET_HASH_KEY("ch_prop_vault_painting_01g");
	static const Hash PaintingDiamondCasino01h = GET_HASH_KEY("ch_prop_vault_painting_01h");
	static const Hash PaintingDiamondCasino01i = GET_HASH_KEY("ch_prop_vault_painting_01i");
	static const Hash PaintingCayoPerico01a = GET_HASH_KEY("h4_prop_h4_painting_01a");
	static const Hash PaintingCayoPerico01b = GET_HASH_KEY("h4_prop_h4_painting_01b");
	static const Hash PaintingCayoPerico01c = GET_HASH_KEY("h4_prop_h4_painting_01c");
	static const Hash PaintingCayoPerico01d = GET_HASH_KEY("h4_prop_h4_painting_01d");
	static const Hash PaintingCayoPerico01e = GET_HASH_KEY("h4_prop_h4_painting_01e");
	static const Hash PaintingCayoPerico01f = GET_HASH_KEY("h4_prop_h4_painting_01f");
	static const Hash PaintingCayoPerico01g = GET_HASH_KEY("h4_prop_h4_painting_01g");
	static const Hash PaintingCayoPerico01h = GET_HASH_KEY("h4_prop_h4_painting_01h");
	static const Hash PaintingBottomDollar01a = GET_HASH_KEY("m24_1_prop_m41_painting_01a");
	static const Hash PaintingBottomDollar01b = GET_HASH_KEY("m24_1_prop_m41_painting_01b");
	static const Hash PaintingBottomDollar01c = GET_HASH_KEY("m24_1_prop_m41_painting_01c");
	static const Hash PaintingBottomDollar01d = GET_HASH_KEY("m24_1_prop_m41_painting_01d");

	static const Hash TrolleyCash = GET_HASH_KEY("hei_prop_hei_cash_trolly_01");
	static const Hash TrolleyCashDiamondCasino = GET_HASH_KEY("ch_prop_ch_cash_trolly_01b");
	static const Hash TrolleyDiamond = GET_HASH_KEY("ch_prop_diamond_trolly_01b");
	static const Hash TrolleyGold = GET_HASH_KEY("ch_prop_gold_trolly_01c");
	static const Hash TrolleyGoldDiamondCasino = GET_HASH_KEY("ch_prop_gold_trolly_01b");
	static const Hash ItemCash = GET_HASH_KEY("hei_prop_heist_cash_pile");
	static const Hash ItemDiamonds = GET_HASH_KEY("ch_prop_vault_dimaondbox_01a");
	static const Hash ItemGold = GET_HASH_KEY("ch_prop_gold_bar_01a");

	static const Hash JewelCabinet = GET_HASH_KEY("p_new_j_counter_02");
	static const Hash JewelCabGlass = GET_HASH_KEY("p_counter_02_glass");
	static const Hash JewelCabStart1 = GET_HASH_KEY("des_jewel_cab_start");
	static const Hash JewelCabStart2 = GET_HASH_KEY("des_jewel_cab2_start");
	static const Hash JewelCabStart3 = GET_HASH_KEY("des_jewel_cab3_start");
	static const Hash JewelCabStart4 = GET_HASH_KEY("des_jewel_cab4_start");
	static const Hash JewelCabEnd1 = GET_HASH_KEY("des_jewel_cab_end");
	static const Hash JewelCabEnd2 = GET_HASH_KEY("des_jewel_cab2_end");
	static const Hash JewelCabEnd3 = GET_HASH_KEY("des_jewel_cab3_end");
	static const Hash JewelCabEnd4 = GET_HASH_KEY("des_jewel_cab4_end");
	static const Hash JewelCabRoot1 = GET_HASH_KEY("des_jewel_cab_root");
	static const Hash JewelCabRootB1 = GET_HASH_KEY("des_jewel_cab_root2");
	static const Hash JewelCabRoot2 = GET_HASH_KEY("des_jewel_cab2_root");
	static const Hash JewelCabRootB2 = GET_HASH_KEY("des_jewel_cab2_rootb");
	static const Hash JewelCabRoot3 = GET_HASH_KEY("des_jewel_cab3_root");
	static const Hash JewelCabRootB3 = GET_HASH_KEY("des_jewel_cab3_rootb");
	static const Hash JewelCabRoot4 = GET_HASH_KEY("des_jewel_cab4_root");
	static const Hash JewelCabRootB4 = GET_HASH_KEY("des_jewel_cab4_rootb");

	static const Hash VendingMachineEcola = GET_HASH_KEY("prop_vend_soda_01");
	static const Hash VendingMachineSprunk = GET_HASH_KEY("prop_vend_soda_02");
	static const Hash VendingMachineJunk = GET_HASH_KEY("sf_prop_sf_vend_drink_01a");
	static const Hash SodaCanEcola = GET_HASH_KEY("prop_ecola_can");
	static const Hash SodaCanSprunk = GET_HASH_KEY("prop_ld_can_01b");
	static const Hash SodaCanJunk = GET_HASH_KEY("sf_prop_sf_can_01a");

	static const Hash DogBowlFull = GET_HASH_KEY("m25_1_prop_m51_dog_bowl_full");
	static const Hash DogBowlEmpty = GET_HASH_KEY("m25_1_prop_m51_dog_bowl_empty");
	static const Hash DogFoodCan = GET_HASH_KEY("m25_1_prop_m51_dogfoodcan_02a");
	static const Hash DogFoodCanEmpty = GET_HASH_KEY("m25_1_prop_m51_dogfoodcan_01a");

	static const Hash Sand1a = GET_HASH_KEY("tr_prop_tr_sand_01a");
	static const Hash Sand1b = GET_HASH_KEY("tr_prop_tr_sand_01b");
	static const Hash Sand2a = GET_HASH_KEY("tr_prop_tr_sand_cs_01a");
	static const Hash Sand2b = GET_HASH_KEY("tr_prop_tr_sand_cs_01b");
	static const Hash SandAmmoBox = GET_HASH_KEY("h4_prop_h4_box_ammo_01a");
	static const Hash SandCashBag = GET_HASH_KEY("h4_prop_h4_cash_bag_01a");

	static const Hash TreasureChest = GET_HASH_KEY("h4_prop_h4_chest_01a");
	static const Hash TreasureChestCoinpile = GET_HASH_KEY("h4_prop_h4_gold_pile_01a");
	static const Hash TreasureChestCoin = GET_HASH_KEY("h4_prop_h4_gold_coin_01a");

	static const Hash SafeProp = GET_HASH_KEY("p_v_43_safe_s");
	static const Hash SafePropBlack = GET_HASH_KEY("sf_prop_v_43_safe_s_bk_01a");
	static const Hash SafePropGold = GET_HASH_KEY("sf_prop_v_43_safe_s_gd_01a");
	static const Hash SafeCodeProp_01_23_45 = GET_HASH_KEY("xm3_prop_xm3_code_01_23_45");
	static const Hash HeistSafeCayoPerico = GET_HASH_KEY("h4_prop_h4_safe_01a");
	static const Hash HeistSafeDrugWars = GET_HASH_KEY("xm3_prop_xm3_safe_01a");
	static const Hash HeistFileCylinder = GET_HASH_KEY("h4_prop_h4_file_cylinder_01a");
	static const Hash HeistCashBond = GET_HASH_KEY("h4_prop_h4_cash_bon_01a");

	static const Hash SecCabinet1a = GET_HASH_KEY("m23_2_prop_m32_sec_cabinet_01a");
	static const Hash SecCabinet1b = GET_HASH_KEY("m23_2_prop_m32_sec_cabinet_01b");
	static const Hash SecCabinet1c = GET_HASH_KEY("m23_2_prop_m32_sec_cabinet_01c");
	static const Hash LockboxKeycard = GET_HASH_KEY("vw_prop_vw_key_card_01a");
	static const Hash LockboxMoneyBag = GET_HASH_KEY("ch_prop_ch_moneybag_01a");
	static const Hash LockboxDrill = GET_HASH_KEY("ch_prop_vault_drill_01a");

	static const Hash LaundryDryer = GET_HASH_KEY("m23_2_prop_m32_prtmachine_dryer_op");
	static const Hash LaundryDryerMoney = GET_HASH_KEY("m23_2_prop_m32_money_dry_01a");

	static const Hash CashRegister = GET_HASH_KEY("p_till_01_s");

	static const Hash MilitaryRadar = GET_HASH_KEY("m23_1_prop_m31_radar_01a");

	static const Hash BigCrate = GET_HASH_KEY("xm3_prop_xm3_crate_01a");
	static const Hash BigCrateCluckinBell = GET_HASH_KEY("m23_2_prop_m32_cbcrate_01a");

	// ========================================================================
	//  2. WORN-BAG MATCHING (slot 9 = Story Mode TASK, slot 5 = Online HAND)
	// ========================================================================
	static const std::vector<KnownBagVariant> vKnownBagVariants =
	{
		{ 5, 40, -1, BagPro2 },
		{ 5, 41, -1, BagPro2 },

		{ 5, 81, 0,  BagVar02 },
		{ 5, 81, 2,  BagVar22 },
		{ 5, 81, 4,  BagVar22_Green },
		{ 5, 81, 8,  BagVar04 },
		{ 5, 81, 9,  BagVar01 },
		{ 5, 81, 10, BagVar08 },
		{ 5, 81, 11, BagVar09 },
		{ 5, 81, 12, BagVar06 },
		{ 5, 81, 13, BagVar05 },
		{ 5, 81, 14, BagVar10 },
		{ 5, 81, 15, BagVar07 },

		{ 5, 82, 0,  BagVar02 },
		{ 5, 82, 2,  BagVar22 },
		{ 5, 82, 4,  BagVar22_Green },
		{ 5, 82, 8,  BagVar04 },
		{ 5, 82, 9,  BagVar01 },
		{ 5, 82, 10, BagVar08 },
		{ 5, 82, 11, BagVar09 },
		{ 5, 82, 12, BagVar06 },
		{ 5, 82, 13, BagVar05 },
		{ 5, 82, 14, BagVar10 },
		{ 5, 82, 15, BagVar07 },
	};

	static const std::vector<BagDrawablePair> vBagDrawablePairs =
	{
		{ 9, 1,  2 },
		{ 9, 12, 11 },
		{ 5, 41, 40 },
		{ 5, 45, 44 },
		{ 5, 81, 82 },
		{ 5, 86, 85 },
	};

	struct WornBagInfo { bool Found = false; int Slot = -1; int DrawableId = -1; int TextureId = -1; };

	static WornBagInfo DetectWornBag(GTAped& myPed)
	{
		for (int slot : { 9, 5 })
		{
			int drawableId = PED::GET_PED_DRAWABLE_VARIATION(myPed.Handle(), slot);
			if (drawableId <= 0) continue;
			int textureId = PED::GET_PED_TEXTURE_VARIATION(myPed.Handle(), slot);
			return { true, slot, drawableId, textureId };
		}
		return {};
	}

	static Hash ResolveWornBagModel(const WornBagInfo& worn, Hash fallbackModel)
	{
		if (!worn.Found) return fallbackModel;
		for (auto& variant : vKnownBagVariants)
		{
			if (variant.Slot == worn.Slot && variant.DrawableId == worn.DrawableId &&
				(variant.TextureId == -1 || variant.TextureId == worn.TextureId))
				return variant.PropModel;
		}
		return fallbackModel;
	}

	// ========================================================================
	//  3. SHARED HELPERS
	// ========================================================================
	static void ApplyPlayerInteriorRoom(SpoonerEntity& prop)
	{
		if (!prop.handle.Exists())
			return;

		GTAped player = PLAYER_PED_ID();
		int interior = GET_INTERIOR_FROM_ENTITY(player.Handle());
		int room = GET_ROOM_KEY_FROM_ENTITY(player.Handle());
		FORCE_ROOM_FOR_ENTITY(prop.handle.Handle(), interior, room);
	}

	Vector3 GetInteractPosition(const InteractableInstance& inst)
	{
		float headingRad = -inst.AnchorRot.z * 3.14159f / 180.0f;
		Vector3 forward = Vector3(sinf(headingRad), cosf(headingRad), 0.0f);
		Vector3 right = Vector3(cosf(headingRad), -sinf(headingRad), 0.0f);

		return inst.AnchorPos
			+ (right * inst.Def->PlayerStandOffset.x)
			+ (forward * inst.Def->PlayerStandOffset.y)
			+ Vector3(0.0f, 0.0f, inst.Def->PlayerStandOffset.z);
	}

	static Vector3 GetSceneOrigin(const InteractableInstance& inst)
	{
		const Vector3& o = inst.Def->SceneOriginOffset;
		const Vector3 basePos = inst.bSceneBaseValid ? inst.SceneBasePos : inst.AnchorPos;
		const float baseYaw = inst.bSceneBaseValid ? inst.SceneBaseYaw : inst.AnchorRot.z;

		const float headingRad = -baseYaw * 3.14159f / 180.0f;
		const Vector3 forward = Vector3(sinf(headingRad), cosf(headingRad), 0.0f);
		const Vector3 right = Vector3(cosf(headingRad), -sinf(headingRad), 0.0f);

		return basePos + (right * o.x) + (forward * o.y) + Vector3(0.0f, 0.0f, o.z);
	}

	static const char* CurrentAnimDict(const InteractableInstance& inst)
	{
		return inst.ActiveAnimDict.empty() ? inst.Def->AnimDict.c_str() : inst.ActiveAnimDict.c_str();
	}

	static const char* ParticipantDict(const InteractableInstance& inst, const SceneParticipant& p)
	{
		return p.AnimDict.empty() ? CurrentAnimDict(inst) : p.AnimDict.c_str();
	}

	static void RequireAnimDict(InteractableInstance& inst, const std::string& dict)
	{
		if (dict.empty() || std::find(inst.ExtraAnimDicts.begin(), inst.ExtraAnimDicts.end(), dict) != inst.ExtraAnimDicts.end())
			return;

		inst.ExtraAnimDicts.push_back(dict);
		STREAMING::REQUEST_ANIM_DICT(dict.c_str());
	}

	static std::vector<std::string> CollectAnimDicts(const InteractableInstance& inst)
	{
		std::vector<std::string> dicts;
		auto add = [&dicts](const std::string& d)
			{
				if (!d.empty() && std::find(dicts.begin(), dicts.end(), d) == dicts.end())
					dicts.push_back(d);
			};

		add(inst.Def->AnimDict);
		for (auto& st : inst.Def->Stages)
			for (auto& p : st.Participants)
				add(p.AnimDict);
		for (auto& d : inst.ExtraAnimDicts)
			add(d);
		return dicts;
	}

	static bool LoadAnimDicts(const std::vector<std::string>& dicts)
	{
		for (auto& d : dicts)
			STREAMING::REQUEST_ANIM_DICT(d.c_str());

		for (int waitCount = 0; waitCount < 500; waitCount++)
		{
			bool allLoaded = true;
			for (auto& d : dicts)
			{
				if (!STREAMING::HAS_ANIM_DICT_LOADED(d.c_str()))
				{
					allLoaded = false;
					break;
				}
			}
			if (allLoaded)
				return true;
			WAIT(0);
		}
		return false;
	}

	static Hash PickExtraModel(const InteractableInstance& inst, size_t index)
	{
		if (index < inst.ExtraModelOverride.size() && inst.ExtraModelOverride[index] != 0)
			return inst.ExtraModelOverride[index];

		const ExtraPropDef& def = inst.Def->ExtraProps[index];
		if (!def.PropModelVariants.empty())
			return def.PropModelVariants[rand() % (int)def.PropModelVariants.size()];
		return def.PropModel;
	}

	static void ApplyExtraDynamic(SpoonerEntity& extra, const ExtraPropDef& def)
	{
		if (!def.Dynamic || !extra.handle.Exists())
			return;

		extra.handle.SetDynamic(true);
		extra.handle.FreezePosition(false);
		extra.dynamic = true;
	}

	static void SpawnContainerPersistentProps(InteractableInstance& inst)
	{
		inst.ExtraEnts.resize(inst.Def->ExtraProps.size());

		for (size_t i = 0; i < inst.Def->ExtraProps.size(); i++)
		{
			const auto& extraDef = inst.Def->ExtraProps[i];
			if (!extraDef.SpawnAtPlacement)
				continue;

			SpoonerEntity extraEnt = EntityManagement::AddProp(PickExtraModel(inst, i), extraDef.Label);
			ApplyPlayerInteriorRoom(extraEnt);
			if (extraEnt.handle.Exists())
			{
				extraEnt.handle.SetIsCollisionEnabled(false);
				if (extraDef.StartInvisible)
					extraEnt.handle.SetVisible(false);

				EntityManagement::AttachEntity(extraEnt, inst.Ent.handle, extraDef.PrimaryAttachBone, extraDef.AttachOffset, extraDef.AttachRotation);
				EntityManagement::RemoveEntityFromDb(extraEnt);
				ApplyExtraDynamic(extraEnt, extraDef);
			}
			inst.ExtraEnts[i] = extraEnt;
		}
	}

	static int CreateScene(const InteractableInstance& inst, const InteractableStage& stage, bool holdLastFrame, bool applySceneOffset = true)
	{
		const Vector3 origin = applySceneOffset ? GetSceneOrigin(inst) : inst.AnchorPos;
		const float yaw = applySceneOffset
			? (inst.bSceneBaseValid ? inst.SceneBaseYaw : inst.AnchorRot.z) + inst.Def->SceneHeadingOffset
			: inst.AnchorRot.z;

		int scene = CREATE_SYNCHRONIZED_SCENE(origin.x, origin.y, origin.z,
			inst.AnchorRot.x, inst.AnchorRot.y, yaw, 2);
		if (scene == -1)
			return -1;

		SET_SYNCHRONIZED_SCENE_HOLD_LAST_FRAME(scene, holdLastFrame);
		SET_SYNCHRONIZED_SCENE_RATE(scene, stage.SceneRate);

		if (stage.LoopUntilInteract || stage.Looped)
			SET_SYNCHRONIZED_SCENE_LOOPED(scene, true);

		return scene;
	}

	static int CreatePrimaryScene(const InteractableInstance& inst, const InteractableStage& stage)
	{
		const Vector3 origin = inst.bPrimaryBaseValid ? inst.PrimaryBasePos : inst.AnchorPos;
		const float yaw = inst.bPrimaryBaseValid ? inst.PrimaryBaseYaw : inst.AnchorRot.z;

		int scene = CREATE_SYNCHRONIZED_SCENE(origin.x, origin.y, origin.z,
			inst.AnchorRot.x, inst.AnchorRot.y, yaw, 2);
		if (scene == -1)
			return -1;

		SET_SYNCHRONIZED_SCENE_HOLD_LAST_FRAME(scene, stage.PauseOnEnd);
		SET_SYNCHRONIZED_SCENE_RATE(scene, stage.SceneRate);

		if (stage.LoopUntilInteract || stage.Looped)
			SET_SYNCHRONIZED_SCENE_LOOPED(scene, true);

		return scene;
	}

	static void PlayPropParticipant(InteractableInstance& inst, const SceneParticipant& p, int syncedScene, const InteractableStage& stage)
	{
		if (p.Target == AnimTarget::ExtraProp && (size_t)p.ExtraPropIndex >= inst.ExtraEnts.size())
			return;

		SpoonerEntity& targetEnt = (p.Target == AnimTarget::PrimaryProp)
			? inst.Ent
			: inst.ExtraEnts[p.ExtraPropIndex];

		EntityManagement::DetachEntity(targetEnt);
		targetEnt.handle.FreezePosition(false);

		if (p.Target == AnimTarget::PrimaryProp)
		{
			targetEnt.handle.SetPosition(inst.AnchorPos);
			targetEnt.handle.SetRotation(inst.AnchorRot);
		}

		ENTITY::PLAY_SYNCHRONIZED_ENTITY_ANIM(
			targetEnt.handle.Handle(), syncedScene,
			p.ClipName.c_str(), ParticipantDict(inst, p),
			stage.BlendIn, stage.BlendOut, stage.PropFlags, stage.PlaybackRate
		);
	}

	static void PlayWeaponParticipant(InteractableInstance& inst, const SceneParticipant& p, int syncedScene, const InteractableStage& stage)
	{
		GTAentity weapon = GET_CURRENT_PED_WEAPON_ENTITY_INDEX(PLAYER_PED_ID(), 0);
		if (!weapon.Exists())
			return;

		ENTITY::PLAY_SYNCHRONIZED_ENTITY_ANIM(
			weapon.Handle(), syncedScene,
			p.ClipName.c_str(), ParticipantDict(inst, p),
			stage.BlendIn, stage.BlendOut, stage.PropFlags, stage.PlaybackRate
		);
	}

	static int PlaySideScene(InteractableInstance& inst, const std::vector<SceneParticipant>& participants, bool applySceneOffset = false)
	{
		const InteractableStage& stage = inst.Def->Stages[inst.CurrentStage];

		const int scene = CreateScene(inst, stage, true, applySceneOffset);
		if (scene == -1)
			return -1;

		for (auto& p : participants)
			PlayPropParticipant(inst, p, scene, stage);

		return scene;
	}

	static bool CalibrateSceneOrigin(InteractableInstance& inst, const char* primaryClip, const char* dict = nullptr)
	{
		const char* useDict = (dict && dict[0]) ? dict : inst.Def->AnimDict.c_str();
		const Vector3 anchorPos = inst.AnchorPos;
		const Vector3 anchorRot = inst.AnchorRot;

		inst.bSceneBaseValid = false;

		SpoonerEntity probe = EntityManagement::AddProp(inst.Ent.handle.Model().hash, "Scene Calibration");
		ApplyPlayerInteriorRoom(probe);
		if (!probe.handle.Exists())
			return false;

		EntityManagement::RemoveEntityFromDb(probe);
		probe.handle.SetVisible(false);
		probe.handle.SetIsCollisionEnabled(false);
		probe.handle.FreezePosition(false);
		probe.handle.SetPosition(anchorPos);
		probe.handle.SetRotation(anchorRot);

		const int scene = CREATE_SYNCHRONIZED_SCENE(anchorPos.x, anchorPos.y, anchorPos.z, anchorRot.x, anchorRot.y, anchorRot.z, 2);
		if (scene == -1)
		{
			EntityManagement::DeleteEntity(probe);
			return false;
		}

		ENTITY::PLAY_SYNCHRONIZED_ENTITY_ANIM(probe.handle.Handle(), scene, primaryClip, useDict, 1000.0f, -8.0f, 0, 1000.0f);

		Vector3 pos = anchorPos;
		Vector3 rot = anchorRot;
		bool moved = false;
		for (int i = 0; i < 4 && !moved; i++)
		{
			WAIT(0);
			pos = probe.handle.GetPosition();
			rot = probe.handle.GetRotation();
			moved = fabsf(pos.x - anchorPos.x) > 0.001f || fabsf(pos.y - anchorPos.y) > 0.001f
				|| fabsf(pos.z - anchorPos.z) > 0.001f || fabsf(rot.z - anchorRot.z) > 0.01f;
		}

		EntityManagement::DeleteEntity(probe);

		if (!moved)
			return true;

		float dYaw = rot.z - anchorRot.z;
		while (dYaw > 180.0f) dYaw -= 360.0f;
		while (dYaw < -180.0f) dYaw += 360.0f;

		const float dx = pos.x - anchorPos.x;
		const float dy = pos.y - anchorPos.y;
		const float dz = pos.z - anchorPos.z;

		const float phi = -dYaw * 3.14159f / 180.0f;
		const float rx = dx * cosf(phi) - dy * sinf(phi);
		const float ry = dx * sinf(phi) + dy * cosf(phi);

		inst.SceneBasePos = Vector3(anchorPos.x - rx, anchorPos.y - ry, anchorPos.z - dz);
		inst.SceneBaseYaw = anchorRot.z - dYaw;
		inst.bSceneBaseValid = true;
		return true;
	}

	static const bool StageCamEnabled = true;
	static const char* const StageCamType = "DEFAULT_ANIMATED_CAMERA";
	static const int StageCamEaseOutMs = 800;

	static float GetSceneYaw(const InteractableInstance& inst)
	{
		return (inst.bSceneBaseValid ? inst.SceneBaseYaw : inst.AnchorRot.z) + inst.Def->SceneHeadingOffset;
	}

	static void PlayStageCam(InteractableInstance& inst, const InteractableStage& stage)
	{
		if (!StageCamEnabled || stage.CamClip.empty())
			return;

		if (inst.SceneCam == 0 || !DOES_CAM_EXIST(inst.SceneCam))
			inst.SceneCam = CREATE_CAM(StageCamType, false);

		const Vector3 origin = GetSceneOrigin(inst);

		PLAY_CAM_ANIM(
			inst.SceneCam, stage.CamClip.c_str(), CurrentAnimDict(inst),
			origin.x, origin.y, origin.z,
			inst.AnchorRot.x, inst.AnchorRot.y, GetSceneYaw(inst),
			false, 2);

		SET_CAM_ACTIVE(inst.SceneCam, true);
		RENDER_SCRIPT_CAMS(true, false, 0, true, false, 0);
	}

	static void StopStageCam(InteractableInstance& inst)
	{
		if (inst.SceneCam == 0)
			return;

		if (DOES_CAM_EXIST(inst.SceneCam))
		{
			SET_CAM_ACTIVE(inst.SceneCam, false);
			RENDER_SCRIPT_CAMS(false, true, StageCamEaseOutMs, true, false, 0);
			DESTROY_CAM(inst.SceneCam, false);
		}
		inst.SceneCam = 0;
	}

	// ========================================================================
	//  4A. DISPLAY CASE HOOKS
	//      Extra slots: 0 Bag, 1 Cutter, 2 Display Case (Opened), 3 Glass Piece, 4 Treasure (Display), 5 Treasure (Item)
	//      Stages:      0 enter, 1 cutting_loop, 2-4 overheat 1-3, 5 success
	// ========================================================================
	struct TreasureOption { Hash Outer; Hash Inner; };

	static const std::vector<TreasureOption> vTreasureOptions =
	{
		{ PericoTarget1B, PericoTarget1A },
		{ PericoTarget2B, PericoTarget2A },
		{ PericoTarget3,  0 },
		{ PericoTarget4,  0 },
		{ PericoTarget5,  0 },
		{ PericoTarget6,  0 },
	};

	static void SpawnDisplayCasePersistentProps(InteractableInstance& inst)
	{
		inst.ExtraEnts.resize(inst.Def->ExtraProps.size());
		inst.ExtraRuntime.resize(inst.Def->ExtraProps.size());

		{
			const auto& def2 = inst.Def->ExtraProps[2];
			SpoonerEntity e = EntityManagement::AddProp(def2.PropModel, def2.Label);
			ApplyPlayerInteriorRoom(e);
			if (e.handle.Exists())
			{
				e.handle.SetIsCollisionEnabled(false);
				e.handle.SetVisible(false);
				EntityManagement::AttachEntity(e, inst.Ent.handle, 0, def2.AttachOffset, def2.AttachRotation);
				EntityManagement::RemoveEntityFromDb(e);
			}
			inst.ExtraEnts[2] = e;
		}

		int pick = rand() % (int)vTreasureOptions.size();
		const auto& option = vTreasureOptions[pick];
		Vector3 offset(0.0f, 0.0f, 1.0300f);

		SpoonerEntity outerEnt = EntityManagement::AddProp(option.Outer, "Treasure (Display)");
		ApplyPlayerInteriorRoom(outerEnt);
		if (outerEnt.handle.Exists())
		{
			outerEnt.handle.SetIsCollisionEnabled(false);
			EntityManagement::AttachEntity(outerEnt, inst.Ent.handle, 0, offset, Vector3());
			EntityManagement::RemoveEntityFromDb(outerEnt);
		}
		inst.ExtraEnts[4] = outerEnt;

		if (option.Inner != 0 && outerEnt.handle.Exists())
		{
			SpoonerEntity innerEnt = EntityManagement::AddProp(option.Inner, "Treasure (Item)");
			ApplyPlayerInteriorRoom(innerEnt);
			if (innerEnt.handle.Exists())
			{
				innerEnt.handle.SetIsCollisionEnabled(false);
				EntityManagement::AttachEntity(innerEnt, outerEnt.handle, 0, Vector3(), Vector3());
				EntityManagement::RemoveEntityFromDb(innerEnt);
			}
			inst.ExtraEnts[5] = innerEnt;
		}
	}

	//Manual Controls
	enum DisplayCaseStage : size_t
	{
		DcStageEnter, DcStageIdle, DcStageCut,
		DcStageOverheat1, DcStageOverheat2, DcStageOverheat3,
		DcStageSuccess, DcStageExit, DcStageEnterAlt
	};
	enum DisplayCaseFlags { DcFlagLeave = 1, DcFlagIdleHelpShown = 2, DcFlagCutHelpShown = 4 };

	static const int    DisplayCaseMaxOverheats = 3;
	static const DWORD  DisplayCaseExitGraceMs = 500;
	static const bool   DisplayCaseTrace = false;
	static const size_t DisplayCaseSlotCutter = 1;

	static bool IsStageFinished(const InteractableInstance& inst, const InteractableStage& stage);

	static void SpawnDisplayCaseCutter(InteractableInstance& inst)
	{
		if (inst.ExtraEnts.size() <= DisplayCaseSlotCutter)
			return;
		if (inst.ExtraEnts[DisplayCaseSlotCutter].handle.Exists())
			return;

		const ExtraPropDef& def = inst.Def->ExtraProps[DisplayCaseSlotCutter];
		SpoonerEntity cutter = EntityManagement::AddProp(def.PropModel, def.Label);
		ApplyPlayerInteriorRoom(cutter);
		if (!cutter.handle.Exists())
			return;

		cutter.handle.SetIsCollisionEnabled(false);
		GTAped myPed = PLAYER_PED_ID();
		int bone = ResolveAttachBoneIndex(myPed, def.BoneOverride, myPed.GetBoneIndex(Bone::SKEL_ROOT));
		EntityManagement::AttachEntity(cutter, myPed, bone, def.AttachOffset, def.AttachRotation);
		EntityManagement::RemoveEntityFromDb(cutter);
		inst.ExtraEnts[DisplayCaseSlotCutter] = cutter;
	}

	static void OnStageStart_DisplayCase(InteractableInstance& inst, size_t stageIndex)
	{
		MiniGameState& m = inst.Mini;

		if (stageIndex == DcStageEnter || stageIndex == DcStageEnterAlt)
		{
			m = MiniGameState();
			inst.OverheatCount = 0;
			inst.bAnchorLocked = true;
			SpawnDisplayCaseCutter(inst);
			return;
		}

		if (stageIndex == DcStageIdle)
		{
			if (!(m.Flags & DcFlagIdleHelpShown))
			{
				Game::CustomHelpText::ShowTimedText(
					"Hold ~INPUT_ATTACK~ to cut.~n~~INPUT_CONTEXT~ to end interactable.", 10000);
				m.Flags |= DcFlagIdleHelpShown;
			}
			return;
		}

		if (stageIndex == DcStageCut)
		{
			if (!(m.Flags & DcFlagCutHelpShown))
			{
				Game::CustomHelpText::ShowTimedText(
					"While cutting use ~INPUT_AIM~ to finish cutting.~n~~INPUT_JUMP~ to overheat.", 10000);
				m.Flags |= DcFlagCutHelpShown;
			}
			return;
		}

		if (stageIndex != DcStageSuccess)
			return;

		inst.Ent.handle.SetAlpha(0);

		if (inst.ExtraEnts[2].handle.Exists())
		{
			inst.ExtraEnts[2].handle.SetAlpha(255);
			inst.ExtraEnts[2].handle.SetVisible(true);
		}

		const auto& def3 = inst.Def->ExtraProps[3];
		SpoonerEntity e3 = EntityManagement::AddProp(def3.PropModel, def3.Label);
		ApplyPlayerInteriorRoom(e3);
		if (e3.handle.Exists())
		{
			e3.handle.SetIsCollisionEnabled(false);
			GTAped myPed = PLAYER_PED_ID();
			int wristBone = myPed.GetBoneIndex(Bone::RightWrist);
			EntityManagement::AttachEntity(e3, myPed, wristBone, def3.AttachOffset, def3.AttachRotation);
			EntityManagement::RemoveEntityFromDb(e3);
		}
		inst.ExtraEnts[3] = e3;
	}

	static void TryPickupDisplayCaseTreasure(InteractableInstance& inst)
	{
		if (inst.bTreasurePickedUp)
			return;

		bool isDuo = inst.ExtraEnts.size() > 5 && inst.ExtraEnts[5].handle.Exists();
		int itemIndex = isDuo ? 5 : 4;

		if ((size_t)itemIndex >= inst.ExtraEnts.size() || !inst.ExtraEnts[itemIndex].handle.Exists())
			return;

		GTAped myPed = PLAYER_PED_ID();
		int wristBone = myPed.GetBoneIndex(Bone::LeftWrist);

		Vector3 wristPos = myPed.GetBoneCoord(wristBone);
		Vector3 treasurePos = inst.ExtraEnts[itemIndex].handle.GetPosition();

		float distance = GET_DISTANCE_BETWEEN_COORDS(
			wristPos.x, wristPos.y, wristPos.z,
			treasurePos.x, treasurePos.y, treasurePos.z,
			true
		);

		if (distance > 0.86f)
			return;

		SpoonerEntity& treasure = inst.ExtraEnts[itemIndex];

		EntityManagement::DetachEntity(treasure);
		treasure.handle.FreezePosition(false);
		EntityManagement::AttachEntity(treasure, myPed, wristBone, Vector3(), Vector3());
		EntityManagement::RemoveEntityFromDb(treasure);

		inst.bTreasurePickedUp = true;
	}

	static void DisplayCaseRequestStage(MiniGameState& m, size_t stage)
	{
		m.NextStage = stage;
		m.Flags |= DcFlagLeave;
	}

	static size_t DisplayCaseHubForInput()
	{
		return IS_DISABLED_CONTROL_PRESSED(0, INPUT_ATTACK) ? (size_t)DcStageCut : (size_t)DcStageIdle;
	}

	static void OnStageTick_DisplayCase(InteractableInstance& inst, size_t stageIndex)
	{
		DISABLE_CONTROL_ACTION(0, INPUT_ATTACK, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_AIM, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_JUMP, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_LIGHT, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_HEAVY, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_ALTERNATE, TRUE);

		if (stageIndex == DcStageSuccess)
		{
			TryPickupDisplayCaseTreasure(inst);
			return;
		}

		const bool isHub = stageIndex == DcStageIdle || stageIndex == DcStageCut;
		MiniGameState& m = inst.Mini;
		if (!isHub || (m.Flags & DcFlagLeave))
			return;

		const bool holding = IS_DISABLED_CONTROL_PRESSED(0, INPUT_ATTACK) != 0;

		if (stageIndex == DcStageIdle)
		{
			if (holding)
			{
				DisplayCaseRequestStage(m, DcStageCut);
			}
			else if (PAD::IS_CONTROL_JUST_PRESSED(0, INPUT_CONTEXT) && (GET_GAME_TIMER() - inst.ActivationTime) > DisplayCaseExitGraceMs)
			{
				DisplayCaseRequestStage(m, DcStageExit);
			}
			return;
		}

		if (!holding)
		{
			DisplayCaseRequestStage(m, DcStageIdle);
		}
		else if (IS_DISABLED_CONTROL_JUST_PRESSED(0, INPUT_AIM))
		{
			DisplayCaseRequestStage(m, DcStageSuccess);
		}
		else if (IS_DISABLED_CONTROL_JUST_PRESSED(0, INPUT_JUMP) && inst.OverheatCount < DisplayCaseMaxOverheats)
		{
			DisplayCaseRequestStage(m, (size_t)DcStageOverheat1 + (size_t)inst.OverheatCount);
			inst.OverheatCount++;
		}
	}

	static bool StageDone_DisplayCase(InteractableInstance& inst, size_t stageIndex)
	{
		if (stageIndex == DcStageIdle || stageIndex == DcStageCut)
			return (inst.Mini.Flags & DcFlagLeave) != 0;

		return IsStageFinished(inst, inst.Def->Stages[stageIndex]);
	}

	static size_t GetNextStage_DisplayCase(InteractableInstance& inst, size_t currentStage)
	{
		MiniGameState& m = inst.Mini;

		switch (currentStage)
		{
		case DcStageEnter:
		case DcStageEnterAlt:
		case DcStageOverheat1:
		case DcStageOverheat2:
		case DcStageOverheat3:
			return DisplayCaseHubForInput();

		case DcStageIdle:
		case DcStageCut:
			m.Flags &= ~DcFlagLeave;
			return m.NextStage;

		default:
			return inst.Def->Stages.size();
		}
	}

	static void CustomCleanup_DisplayCase(InteractableInstance& inst)
	{
		if (inst.CurrentStage == DcStageExit)
		{
			inst.ResumeStage = DcStageEnterAlt;
			return;
		}

		if (inst.CurrentStage != DcStageSuccess)
			return;

		if (inst.ExtraEnts.size() > DisplayCaseSlotCutter && inst.ExtraEnts[DisplayCaseSlotCutter].handle.Exists())
		{
			EntityManagement::DeleteEntity(inst.ExtraEnts[DisplayCaseSlotCutter]);
		}

		if (inst.ExtraEnts.size() > 5 && inst.ExtraEnts[5].handle.Exists())
		{
			EntityManagement::DeleteEntity(inst.ExtraEnts[5]);
		}
		else if (inst.ExtraEnts.size() > 4 && inst.ExtraEnts[4].handle.Exists())
		{
			EntityManagement::DeleteEntity(inst.ExtraEnts[4]);
		}

		inst.bCleanupDone = true;
	}

	// ========================================================================
	//  4B. GUITAR HOOKS
	// ========================================================================
	static void OnStageStart_Guitar(InteractableInstance& inst, size_t stageIndex)
	{
		if (stageIndex != 0) return;

		inst.Ent.handle.SetAlpha(0);
		inst.Ent.handle.SetIsCollisionEnabled(false);

		const auto& heldDef = inst.Def->ExtraProps[0];
		SpoonerEntity held = EntityManagement::AddProp(heldDef.PropModel, heldDef.Label);
		ApplyPlayerInteriorRoom(held);
		if (held.handle.Exists())
		{
			held.handle.SetIsCollisionEnabled(false);
			GTAped myPed = PLAYER_PED_ID();
			int bone = ResolveAttachBoneIndex(myPed, heldDef.BoneOverride, myPed.GetBoneIndex(Bone::SKEL_ROOT));
			EntityManagement::AttachEntity(held, myPed, bone, heldDef.AttachOffset, heldDef.AttachRotation);
			EntityManagement::RemoveEntityFromDb(held);
		}
		inst.ExtraEnts[0] = held;
	}

	static void OnStageStart_Clipboard(InteractableInstance& inst, size_t stageIndex)
	{
		if (stageIndex != 0)
			return;

		inst.Ent.handle.SetAlpha(0);
		inst.Ent.handle.SetIsCollisionEnabled(false);

		const auto& clipboardDef = inst.Def->ExtraProps[0];

		SpoonerEntity clipboard = EntityManagement::AddProp(
			clipboardDef.PropModel,
			clipboardDef.Label
		);
		ApplyPlayerInteriorRoom(clipboard);

		if (clipboard.handle.Exists())
		{
			clipboard.handle.SetIsCollisionEnabled(false);

			GTAped myPed = PLAYER_PED_ID();
			int wristBone = myPed.GetBoneIndex(Bone::LeftWrist);

			EntityManagement::AttachEntity(
				clipboard,
				myPed,
				wristBone,
				clipboardDef.AttachOffset,
				clipboardDef.AttachRotation
			);

			EntityManagement::RemoveEntityFromDb(clipboard);
		}

		inst.ExtraEnts[0] = clipboard;
	}

	static void OnStageStart_AngleGrinder(InteractableInstance& inst, size_t stageIndex)
	{
		if (stageIndex != 0)
			return;

		if (inst.ExtraEnts.size() > 1 && inst.ExtraEnts[1].handle.Exists())
			inst.ExtraEnts[1].handle.SetVisible(true);
	}


	// ========================================================================
//  4C. FIX BREAKER
//      Extra prop indices: 0-3 = blown fuse in slot 1-4, 4-7 = fresh fuse in slot 1-4.
//      Stage indices:      0 = open the box, 1-4 = replace the fuse in that slot, 5 = success.
//      Flow: the first interaction plays stage 0 and ends. The box is then left alone in its held scene
//      (same as the Angle Grinder container) until the next interaction, which resumes at ResumeStage
//      and runs through to success.
// ========================================================================
	static const char* const BreakerAnimDict = "anim@scripted@ulp_missions@fuse@male@";
	static const size_t StageOpen = 0;
	static const size_t StageSuccess = 5;
	static const int BreakerStageTimeoutMs = 20000;
	static const DWORD BreakerSettleMs = 1500;

	static int BlownExtraIndex(int slot) { return slot - 1; }
	static int FreshExtraIndex(int slot) { return 4 + (slot - 1); }

	struct FusePose { int ExtraIndex; std::string Clip; };

	static std::string FuseReplaceClip(int step, bool broken, int slot)
	{
		if (step == 1 && broken && slot == 4)
			return "replace_fuse_01_broken_fuse_4";

		return "replace_fuse_0" + std::to_string(step) + (broken ? "_broken_fuse_" : "_fresh_fuse_") + std::to_string(slot);
	}

	static std::vector<FusePose> GetBreakerFusePoses(const InteractableInstance& inst, size_t stage)
	{
		std::vector<FusePose> poses;
		const int step = (int)stage;

		for (int slot = 1; slot <= 4; slot++)
		{
			const bool blown = (inst.FuseBlownMask & (1 << (slot - 1))) != 0;
			const std::string s = std::to_string(slot);

			if (stage == StageOpen)
			{
				if (blown) poses.push_back({ BlownExtraIndex(slot), "enter_broken_fuse_" + s });
				else       poses.push_back({ FreshExtraIndex(slot), "success_fresh_fuse_" + s });
			}
			else if (stage == StageSuccess)
			{
				poses.push_back({ FreshExtraIndex(slot), "success_fresh_fuse_" + s });
				if (blown)
					poses.push_back({ BlownExtraIndex(slot), "" });
			}
			else if (slot < step)
			{
				poses.push_back({ FreshExtraIndex(slot), FuseReplaceClip(step, false, slot) });
				if (blown)
					poses.push_back({ BlownExtraIndex(slot), "" });
			}
			else if (slot == step)
			{
				poses.push_back({ BlownExtraIndex(slot), FuseReplaceClip(step, true,  slot) });
				poses.push_back({ FreshExtraIndex(slot), FuseReplaceClip(step, false, slot) });
			}
			else if (blown)
			{
				if (step == 2 && slot == 4)
					poses.push_back({ BlownExtraIndex(slot), "" });
				else
					poses.push_back({ BlownExtraIndex(slot), FuseReplaceClip(step, true, slot) });
			}
			else
			{
				poses.push_back({ FreshExtraIndex(slot), "success_fresh_fuse_" + s });
			}
		}
		return poses;
	}

	static void ApplyBreakerFuseVisibility(InteractableInstance& inst, const std::vector<FusePose>& poses)
	{
		for (size_t i = 0; i < inst.ExtraEnts.size(); i++)
		{
			if (!inst.ExtraEnts[i].handle.Exists())
				continue;

			bool wanted = std::any_of(poses.begin(), poses.end(),
				[i](const FusePose& p) { return p.ExtraIndex == (int)i; });
			inst.ExtraEnts[i].handle.SetVisible(wanted);
		}
	}

	static size_t NextBlownStage(int blownMask, int afterSlot)
	{
		for (int slot = afterSlot + 1; slot <= 4; slot++)
		{
			if (blownMask & (1 << (slot - 1)))
				return (size_t)slot;
		}
		return StageSuccess;
	}

	static std::vector<ExtraPropDef> MakeBreakerFuseExtras()
	{
		std::vector<ExtraPropDef> extras;
		for (int i = 0; i < 8; i++)
		{
			const bool blown = i < 4;
			const std::string label = std::string(blown ? "Blown Fuse " : "Fresh Fuse ") + std::to_string((i % 4) + 1);
			extras.push_back(ExtraProp(label.c_str(), blown ? FuseBlown : FuseFresh)
				.AttachToPrimaryProp()
				.StartsHidden()
				.SpawnsAtPlacement()
				.KeepWhenDone()
				.Build());
		}
		return extras;
	}

	static std::vector<InteractableStage> MakeBreakerStages()
	{
		auto makeStage = [](const char* playerClip, const char* boxClip)
			{
				return Stage(BreakerStageTimeoutMs)
					.PlayerClip(playerClip)
					.PrimaryPropClip(boxClip)
					.PauseOnEnd()
					.Build();
			};

		std::vector<InteractableStage> stages;
		stages.push_back(makeStage("enter", "enter_fusebox"));
		stages.push_back(makeStage("replace_fuse_01", "replace_fuse_01_fusebox"));
		stages.push_back(makeStage("replace_fuse_02", "replace_fuse_02_fusebox"));
		stages.push_back(makeStage("replace_fuse_03", "replace_fuse_03_fusebox"));
		stages.push_back(makeStage("replace_fuse_04", "replace_fuse_04_fusebox"));
		stages.push_back(makeStage("success", "success_fusebox"));
		return stages;
	}

	static void ResolveParticipants_Breaker(InteractableInstance& inst, size_t stageIndex, std::vector<SceneParticipant>& participants)
	{
		for (auto& pose : GetBreakerFusePoses(inst, stageIndex))
		{
			if (pose.Clip.empty())
				continue;
			participants.push_back({ AnimTarget::ExtraProp, pose.Clip, pose.ExtraIndex });
		}
	}

	static void OnStageStart_Breaker(InteractableInstance& inst, size_t stageIndex)
	{
		ApplyBreakerFuseVisibility(inst, GetBreakerFusePoses(inst, stageIndex));
	}

	static size_t GetNextStage_Breaker(InteractableInstance& inst, size_t currentStage)
	{
		if (currentStage == StageOpen)
		{
			inst.bAnchorLocked = true;
			inst.ResumeStage = NextBlownStage(inst.FuseBlownMask, 0);
			return inst.Def->Stages.size();
		}

		if (currentStage >= StageSuccess)
			return inst.Def->Stages.size();

		return NextBlownStage(inst.FuseBlownMask, (int)currentStage);
	}

	static void CustomCleanup_Breaker(InteractableInstance& inst)
	{
		if (inst.CurrentStage == StageSuccess)
			inst.bCleanupDone = true;
	}

	static bool PinBreakerOpen(InteractableInstance& inst)
	{
		const InteractableStage& stage = inst.Def->Stages[StageOpen];
		const char* dict = inst.Def->AnimDict.c_str();

		STREAMING::REQUEST_ANIM_DICT(dict);
		int waitCount = 0;
		while (!STREAMING::HAS_ANIM_DICT_LOADED(dict) && waitCount++ < 500)
			WAIT(0);

		if (!STREAMING::HAS_ANIM_DICT_LOADED(dict))
			return false;

		int scene = CreateScene(inst, stage, true);
		if (scene == -1)
			return false;

		std::vector<FusePose> poses = GetBreakerFusePoses(inst, StageOpen);
		ApplyBreakerFuseVisibility(inst, poses);

		PlayPropParticipant(inst, { AnimTarget::PrimaryProp, "enter_fusebox" }, scene, stage);
		for (auto& pose : poses)
		{
			if (pose.Clip.empty())
				continue;
			PlayPropParticipant(inst, { AnimTarget::ExtraProp, pose.Clip, pose.ExtraIndex }, scene, stage);
		}

		inst.Ent.handle.SetIsCollisionEnabled(true);
		inst.bAnchorLocked = true;
		return true;
	}

	static void OnIdleTick_Breaker(InteractableInstance& inst)
	{
		if (inst.ResumeStage == 0 || inst.bAnchorLocked)
			return;

		const Vector3 pos = inst.Ent.handle.GetPosition();
		const Vector3 rot = inst.Ent.handle.GetRotation();
		const bool moved =
			fabsf(pos.x - inst.AnchorPos.x) > 0.005f || fabsf(pos.y - inst.AnchorPos.y) > 0.005f || fabsf(pos.z - inst.AnchorPos.z) > 0.005f ||
			fabsf(rot.x - inst.AnchorRot.x) > 0.1f || fabsf(rot.y - inst.AnchorRot.y) > 0.1f || fabsf(rot.z - inst.AnchorRot.z) > 0.1f;

		const DWORD now = GET_GAME_TIMER();
		if (moved || inst.BreakerSettleStart == 0)
		{
			inst.BreakerSettleStart = now;
			return;
		}

		if (now - inst.BreakerSettleStart < BreakerSettleMs)
			return;

		if (!PinBreakerOpen(inst))
			inst.BreakerSettleStart = now;
	}

	static void SpawnBreaker(InteractableInstance& inst, int blownMask, bool preOpened)
	{
		SpawnContainerPersistentProps(inst);
		inst.FuseBlownMask = blownMask;
		inst.ResumeStage = preOpened ? NextBlownStage(blownMask, 0) : 0;
	}

	static void SpawnBreaker_PreOpened(InteractableInstance& inst) { SpawnBreaker(inst, 0xF, true); }
	static void SpawnBreaker_AllBlown(InteractableInstance& inst) { SpawnBreaker(inst, 0xF, false); }

	// ========================================================================
//  4D. JEWEL CABINET HOOKS
//      Extra slots: 0 Extra Glass, 1 Start, 2 End, 3 Root, 4 Root B
//      Flow: Start is deleted at the smash; Root + Root B appear and play their clips; End takes over when finished.
// ========================================================================
	struct JewelCabVariant
	{
		Hash Start, End, Root, RootB;
		const char* Dict;
		const char* RootClip;
		const char* RootBClip;
	};

	static const std::vector<JewelCabVariant> vJewelCabVariants =
	{
		{ JewelCabStart1, JewelCabEnd1, JewelCabRoot1, JewelCabRootB1, "des_jewel_cab",  "des_jewel_cab_root",  "des_jewel_cab_root2" },
		{ JewelCabStart2, JewelCabEnd2, JewelCabRoot2, JewelCabRootB2, "des_jewel_cab2", "des_jewel_cab2_root", "des_jewel_cab2_rootb" },
		{ JewelCabStart3, JewelCabEnd3, JewelCabRoot3, JewelCabRootB3, "des_jewel_cab3", "des_jewel_cab3_root", "des_jewel_cab3_rootb" },
	};

	static const size_t JewelSlotStart = 1;
	static const size_t JewelSlotEnd = 2;
	static const size_t JewelSlotRoot = 3;
	static const size_t JewelSlotRootB = 4;
	static const float JewelSmashPhase = 0.1f;

	static const int JewelAttachBone = -1;

	static void AttachToPrimaryExactly(InteractableInstance& inst, SpoonerEntity& extra)
	{
		EntityManagement::AttachEntity(extra, inst.Ent.handle, JewelAttachBone, Vector3(0.0f, 0.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f));
		EntityManagement::RemoveEntityFromDb(extra);
	}

	static void SpawnJewelCabinetGroup(InteractableInstance& inst)
	{
		if (inst.Def->ExtraProps.size() <= JewelSlotRootB)
			return;

		inst.VariantIndex = rand() % (int)vJewelCabVariants.size();
		const JewelCabVariant& v = vJewelCabVariants[inst.VariantIndex];

		RequireAnimDict(inst, v.Dict);

		const Hash models[] = { inst.Def->ExtraProps[0].PropModel, v.Start, v.End, v.Root, v.RootB };

		inst.ExtraEnts.resize(inst.Def->ExtraProps.size());
		inst.ExtraRuntime.resize(inst.Def->ExtraProps.size());

		for (size_t i = 0; i <= JewelSlotRootB; i++)
		{
			const auto& extraDef = inst.Def->ExtraProps[i];

			SpoonerEntity e = EntityManagement::AddProp(models[i], extraDef.Label);
			ApplyPlayerInteriorRoom(e);
			if (e.handle.Exists())
			{
				e.handle.SetIsCollisionEnabled(false);
				if (extraDef.StartInvisible)
					e.handle.SetVisible(false);
			}
			inst.ExtraEnts[i] = e;
		}

		for (size_t i = 0; i <= JewelSlotRootB; i++)
		{
			if (inst.ExtraEnts[i].handle.Exists())
				AttachToPrimaryExactly(inst, inst.ExtraEnts[i]);
		}
	}

	static void OnStageTick_JewelCabinet(InteractableInstance& inst, size_t stageIndex)
	{
		if (stageIndex != 0 || inst.SyncedScene == -1 || inst.VariantIndex < 0 || inst.ExtraEnts.size() <= JewelSlotRootB)
			return;

		SpoonerEntity& startProp = inst.ExtraEnts[JewelSlotStart];
		if (!startProp.handle.Exists())
			return;

		if (GET_SYNCHRONIZED_SCENE_PHASE(inst.SyncedScene) < JewelSmashPhase)
			return;

		const JewelCabVariant& v = vJewelCabVariants[inst.VariantIndex];

		EntityManagement::DeleteEntity(startProp);

		for (size_t slot : { JewelSlotRoot, JewelSlotRootB })
		{
			SpoonerEntity& e = inst.ExtraEnts[slot];
			if (e.handle.Exists())
			{
				e.handle.SetVisible(true);
				e.handle.SetAlpha(255);
			}
		}

		PlaySideScene(inst, {
			{ AnimTarget::ExtraProp, v.RootClip,  (int)JewelSlotRoot,  v.Dict },
			{ AnimTarget::ExtraProp, v.RootBClip, (int)JewelSlotRootB, v.Dict } });
	}

	static void CustomCleanup_JewelCabinet(InteractableInstance& inst)
	{
		if (inst.ExtraEnts.size() > JewelSlotEnd && inst.ExtraEnts[JewelSlotEnd].handle.Exists())
		{
			inst.ExtraEnts[JewelSlotEnd].handle.SetVisible(true);
			inst.ExtraEnts[JewelSlotEnd].handle.SetAlpha(255);
		}
	}

	//4E Safe Cracking
	static bool IsStageFinished(const InteractableInstance& inst, const InteractableStage& stage);

	enum SafeStage : size_t
	{
		SafeStageEnter, SafeStageIdle, SafeStageTurnRight, SafeStageTurnLeft,
		SafeStageCorrect, SafeStageWrong, SafeStageOpen, SafeStageExit
	};
	enum SafeFlags { SafeFlagLeave = 1, SafeFlagHelpShown = 2, SafeFlagSolved = 4 };

	static const int SafeInputCorrect = INPUT_JUMP;
	static const int SafeInputFail = INPUT_VEH_DUCK;
	static const int SafeInputOpen = INPUT_ATTACK;
	static const int SafeInputExit = INPUT_CONTEXT;
	static const DWORD SafeExitGraceMs = 800;
	static const int SafeClipVariants = 4;

	static int SafeReadTurn()
	{
		const float axis = GET_DISABLED_CONTROL_NORMAL(0, INPUT_MOVE_LR);
		if (axis > 0.5f) return 1;
		if (axis < -0.5f) return -1;
		return 0;
	}

	static void SafeRequestStage(MiniGameState& m, size_t stage)
	{
		m.NextStage = stage;
		m.Flags |= SafeFlagLeave;
	}

	static void OnStageStart_Safe(InteractableInstance& inst, size_t stageIndex)
	{
		MiniGameState& m = inst.Mini;

		if (stageIndex == SafeStageEnter)
		{
			m = MiniGameState();

			CalibrateSceneOrigin(inst, "door_open_succeed_stand_safe");

			m.EnterTime = GET_GAME_TIMER();
		}
		else if (stageIndex == SafeStageIdle && !(m.Flags & SafeFlagHelpShown))
		{
			Game::CustomHelpText::ShowTimedText(
				"~INPUT_MOVE_LR~ Turn dial~n~~INPUT_JUMP~ Correct~n~~INPUT_VEH_DUCK~ Fail~n~~INPUT_ATTACK~ Open safe~n~~INPUT_CONTEXT~ Exit", 10000);
			m.Flags |= SafeFlagHelpShown;
		}
	}

	static void OnStageTick_Safe(InteractableInstance& inst, size_t stageIndex)
	{
		DISABLE_CONTROL_ACTION(0, INPUT_MOVE_LR, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_JUMP, TRUE);

		const bool isHub = stageIndex == SafeStageIdle || stageIndex == SafeStageTurnRight || stageIndex == SafeStageTurnLeft;
		MiniGameState& m = inst.Mini;
		if (!isHub || (m.Flags & SafeFlagLeave))
			return;

		const DWORD now = GET_GAME_TIMER();

		if (PAD::IS_CONTROL_JUST_PRESSED(0, SafeInputExit) && (now - m.EnterTime) > SafeExitGraceMs)
		{
			SafeRequestStage(m, SafeStageExit);
		}
		else if (PAD::IS_CONTROL_JUST_PRESSED(0, SafeInputOpen))
		{
			SafeRequestStage(m, SafeStageOpen);
		}
		else if (IS_DISABLED_CONTROL_JUST_PRESSED(0, SafeInputCorrect))
		{
			m.Score++;
			SafeRequestStage(m, SafeStageCorrect);
		}
		else if (PAD::IS_CONTROL_JUST_PRESSED(0, SafeInputFail))
		{
			m.Step++;
			SafeRequestStage(m, SafeStageWrong);
		}
		else
		{
			const int turn = SafeReadTurn();
			const size_t wanted = (turn > 0) ? SafeStageTurnRight : (turn < 0) ? SafeStageTurnLeft : SafeStageIdle;
			if (wanted != stageIndex)
				SafeRequestStage(m, wanted);
		}
	}

	static bool StageDone_Safe(InteractableInstance& inst, size_t stageIndex)
	{
		const bool isHub = stageIndex == SafeStageIdle || stageIndex == SafeStageTurnRight || stageIndex == SafeStageTurnLeft;
		if (isHub)
			return (inst.Mini.Flags & SafeFlagLeave) != 0;

		return IsStageFinished(inst, inst.Def->Stages[stageIndex]);
	}

	static size_t GetNextStage_Safe(InteractableInstance& inst, size_t currentStage)
	{
		MiniGameState& m = inst.Mini;

		switch (currentStage)
		{
		case SafeStageEnter:
			return SafeStageIdle;

		case SafeStageIdle:
		case SafeStageTurnRight:
		case SafeStageTurnLeft:
			m.Flags &= ~SafeFlagLeave;
			return m.NextStage;

		case SafeStageCorrect:
		case SafeStageWrong:
			return SafeStageIdle;

		case SafeStageOpen:
			m.Flags |= SafeFlagSolved;
			return inst.Def->Stages.size();

		default:
			return inst.Def->Stages.size();
		}
	}

	static void ResolveParticipants_Safe(InteractableInstance& inst, size_t stageIndex, std::vector<SceneParticipant>& participants)
	{
		if (stageIndex != SafeStageCorrect && stageIndex != SafeStageWrong)
			return;

		int count = (stageIndex == SafeStageCorrect) ? inst.Mini.Score : inst.Mini.Step;
		if (count < 1) count = 1;
		const int n = ((count - 1) % SafeClipVariants) + 1;

		const std::string clip = ((stageIndex == SafeStageCorrect) ? "dial_turn_succeed_" : "dial_turn_fail_") + std::to_string(n);

		for (auto& p : participants)
		{
			if (p.Target == AnimTarget::Player)
				p.ClipName = clip;
		}
	}

	static void CustomCleanup_Safe(InteractableInstance& inst)
	{
		if (inst.Mini.Flags & SafeFlagSolved)
			inst.bCleanupDone = true;
	}

	//4F Heist Safe Cracking
	enum HeistSafeStage : size_t
	{
		HeistStageEnter, HeistStageIdle, HeistStageTurnRight, HeistStageTurnLeft,
		HeistStageBonds, HeistStageCylinder, HeistStageFail, HeistStageOpen, HeistStageExit
	};
	enum HeistSafeFlags { HeistFlagBond = 8, HeistFlagCylinder = 16 };

	static const size_t HeistSlotBond = 1;
	static const size_t HeistSlotCylinder = 2;
	static const bool HeistOpensDoorAfterSuccess = true;

	static const int HeistInputBonds = INPUT_ATTACK;
	static const int HeistInputCylinder = INPUT_AIM;

	static_assert((size_t)HeistStageIdle == (size_t)SafeStageIdle
		&& (size_t)HeistStageTurnRight == (size_t)SafeStageTurnRight
		&& (size_t)HeistStageTurnLeft == (size_t)SafeStageTurnLeft, "heist safe hub stages must match the first safe's");

	static void SpawnHeistSafeItem(InteractableInstance& inst, size_t slot)
	{
		for (size_t s : { HeistSlotBond, HeistSlotCylinder })
		{
			if (s < inst.ExtraEnts.size() && inst.ExtraEnts[s].handle.Exists())
				EntityManagement::DeleteEntity(inst.ExtraEnts[s]);
		}

		if (slot >= inst.ExtraEnts.size())
			return;

		const ExtraPropDef& def = inst.Def->ExtraProps[slot];
		SpoonerEntity e = EntityManagement::AddProp(def.PropModel, def.Label);
		ApplyPlayerInteriorRoom(e);
		if (e.handle.Exists())
		{
			e.handle.SetIsCollisionEnabled(false);
			e.handle.SetPosition(inst.AnchorPos);
			e.handle.SetRotation(inst.AnchorRot);
			EntityManagement::RemoveEntityFromDb(e);
		}
		inst.ExtraEnts[slot] = e;
	}

	static void OnStageStart_HeistSafe(InteractableInstance& inst, size_t stageIndex)
	{
		MiniGameState& m = inst.Mini;

		switch (stageIndex)
		{
		case HeistStageEnter:
			m = MiniGameState();
			CalibrateSceneOrigin(inst, "enter_safe");
			m.EnterTime = GET_GAME_TIMER();
			break;

		case HeistStageIdle:
			if (!(m.Flags & SafeFlagHelpShown))
			{
				Game::CustomHelpText::ShowTimedText(
					"~INPUT_MOVE_LR~ Turn dial.~n~~INPUT_ATTACK~ Take bonds.~n~~INPUT_AIM~ Take cylinder.~n~~INPUT_VEH_DUCK~ Fail.~n~~INPUT_CONTEXT~ Exit interactable.", 10000);
				m.Flags |= SafeFlagHelpShown;
			}
			break;

		case HeistStageOpen:
			if (m.Flags & HeistFlagBond)
				SpawnHeistSafeItem(inst, HeistSlotBond);
			else if (m.Flags & HeistFlagCylinder)
				SpawnHeistSafeItem(inst, HeistSlotCylinder);
			break;
		}
	}

	static void OnStageTick_HeistSafe(InteractableInstance& inst, size_t stageIndex)
	{
		DISABLE_CONTROL_ACTION(0, INPUT_MOVE_LR, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_ATTACK, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_AIM, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_LIGHT, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_HEAVY, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_ALTERNATE, TRUE);

		const bool isHub = stageIndex == HeistStageIdle || stageIndex == HeistStageTurnRight || stageIndex == HeistStageTurnLeft;
		MiniGameState& m = inst.Mini;
		if (!isHub || (m.Flags & SafeFlagLeave))
			return;

		const DWORD now = GET_GAME_TIMER();

		if (PAD::IS_CONTROL_JUST_PRESSED(0, SafeInputExit) && (now - m.EnterTime) > SafeExitGraceMs)
		{
			SafeRequestStage(m, HeistStageExit);
		}
		else if (IS_DISABLED_CONTROL_JUST_PRESSED(0, HeistInputBonds))
		{
			m.Flags = (m.Flags & ~HeistFlagCylinder) | HeistFlagBond;
			SafeRequestStage(m, HeistStageOpen);
		}
		else if (IS_DISABLED_CONTROL_JUST_PRESSED(0, HeistInputCylinder))
		{
			m.Flags = (m.Flags & ~HeistFlagBond) | HeistFlagCylinder;
			SafeRequestStage(m, HeistStageOpen);
		}
		else if (PAD::IS_CONTROL_JUST_PRESSED(0, SafeInputFail))
		{
			SafeRequestStage(m, HeistStageFail);
		}
		else
		{
			const int turn = SafeReadTurn();
			const size_t wanted = (turn > 0) ? HeistStageTurnRight : (turn < 0) ? HeistStageTurnLeft : HeistStageIdle;
			if (wanted != stageIndex)
				SafeRequestStage(m, wanted);
		}
	}

	static size_t GetNextStage_HeistSafe(InteractableInstance& inst, size_t currentStage)
	{
		MiniGameState& m = inst.Mini;

		switch (currentStage)
		{
		case HeistStageEnter:
			return HeistStageIdle;

		case HeistStageIdle:
		case HeistStageTurnRight:
		case HeistStageTurnLeft:
			m.Flags &= ~SafeFlagLeave;
			return m.NextStage;

		case HeistStageOpen:
			if (m.Flags & HeistFlagBond)
				return HeistStageBonds;
			else if (m.Flags & HeistFlagCylinder)
				return HeistStageCylinder;

			m.Flags |= SafeFlagSolved;
			return inst.Def->Stages.size();

		case HeistStageBonds:
		case HeistStageCylinder:
			m.Flags |= SafeFlagSolved;
			return inst.Def->Stages.size();

		case HeistStageFail:
			return HeistStageIdle;

		default:
			return inst.Def->Stages.size();
		}
	}

	static void ResolveParticipants_HeistSafe(InteractableInstance& inst, size_t stageIndex, std::vector<SceneParticipant>& participants)
	{
		if (stageIndex != HeistStageOpen)
			return;

		if (inst.Mini.Flags & HeistFlagBond)
			participants.push_back({ AnimTarget::ExtraProp, "door_open_cash_bond", (int)HeistSlotBond });
		else if (inst.Mini.Flags & HeistFlagCylinder)
			participants.push_back({ AnimTarget::ExtraProp, "door_open_file_cylinder", (int)HeistSlotCylinder });
	}

	static Stage MakeHeistSafeStage(const std::string& action, int timeoutMs, bool looped)
	{
		Stage stage = Stage(timeoutMs)
			.PlayerClip((action + "_player").c_str())
			.PrimaryPropClip((action + "_safe").c_str())
			.ExtraPropClip(0, (action + "_bag").c_str())
			.Facial((action + "_player_facial").c_str())
			.CamAnim((action + "_cam").c_str());

		if (looped)
			stage.LoopsUntilDone();

		return stage;
	}

	//4G. Painting Controls

	enum PaintingStage : size_t
	{
		PtStageEnter,
		PtStageIdleTL,
		PtStageCutRight,
		PtStageIdleTR,
		PtStageCutDownA,
		PtStageIdleBR,
		PtStageCutLeft,
		PtStageIdleTL2,
		PtStageCutDownB,
		PtStageSuccess,
		PtStageExitTL,
		PtStageReenterTL,
		PtStageCount
	};
	enum PaintingFlags { PtFlagLeave = 1 };

	static const int   PaintingInputRight = INPUT_MOVE_RIGHT_ONLY;
	static const int   PaintingInputDown = INPUT_MOVE_DOWN_ONLY;
	static const int   PaintingInputLeft = INPUT_MOVE_LEFT_ONLY;
	static const int   PaintingInputExit = INPUT_CONTEXT;
	static const DWORD PaintingExitGraceMs = 500;
	static const int   PaintingHintMs = 10000;
	static const int   PaintingStageTimeoutMs = 30000;
	static const char* const PaintingEnterCamSuffix = "re";

	struct PaintingCorner
	{
		size_t IdleStage;
		int CutInput;
		size_t CutStage;
		size_t ExitStage;
		const char* Hint;
	};

	static const PaintingCorner vPaintingCorners[] =
	{
		{ PtStageIdleTL, PaintingInputRight, PtStageCutRight, PtStageExitTL,
			"~INPUT_CONTEXT~ to end interactable.~n~Press ~INPUT_MOVE_RIGHT_ONLY~ to cut right." },
		{ PtStageIdleTR, PaintingInputDown,  PtStageCutDownA, PtStageCount,
			"Press ~INPUT_MOVE_DOWN_ONLY~ to cut down." },
		{ PtStageIdleBR, PaintingInputLeft,  PtStageCutLeft,  PtStageCount,
			"Press ~INPUT_MOVE_LEFT_ONLY~ to cut left." },
		{ PtStageIdleTL2, PaintingInputDown, PtStageCutDownB, PtStageCount,
			"Press ~INPUT_MOVE_DOWN_ONLY~ to cut down." },
	};

	static const PaintingCorner* FindPaintingCorner(size_t stageIndex)
	{
		for (const auto& c : vPaintingCorners)
		{
			if (c.IdleStage == stageIndex)
				return &c;
		}
		return nullptr;
	}

	static void PaintingRequestStage(MiniGameState& m, size_t stage)
	{
		m.NextStage = stage;
		m.Flags |= PtFlagLeave;
	}

	static void OnStageStart_Painting(InteractableInstance& inst, size_t stageIndex)
	{
		if (stageIndex == PtStageEnter || stageIndex == PtStageReenterTL)
		{
			inst.Mini = MiniGameState();
			inst.bAnchorLocked = true;
			return;
		}

		if (const PaintingCorner* corner = FindPaintingCorner(stageIndex))
			Game::CustomHelpText::ShowTimedText(corner->Hint, PaintingHintMs);
	}

	static void OnStageTick_Painting(InteractableInstance& inst, size_t stageIndex)
	{
		DISABLE_CONTROL_ACTION(0, INPUT_MOVE_LR, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MOVE_UD, TRUE);
		DISABLE_CONTROL_ACTION(0, PaintingInputRight, TRUE);
		DISABLE_CONTROL_ACTION(0, PaintingInputDown, TRUE);
		DISABLE_CONTROL_ACTION(0, PaintingInputLeft, TRUE);

		const PaintingCorner* corner = FindPaintingCorner(stageIndex);
		MiniGameState& m = inst.Mini;
		if (!corner || (m.Flags & PtFlagLeave))
			return;

		if (corner->ExitStage != PtStageCount
			&& PAD::IS_CONTROL_JUST_PRESSED(0, PaintingInputExit)
			&& (GET_GAME_TIMER() - inst.ActivationTime) > PaintingExitGraceMs)
		{
			PaintingRequestStage(m, corner->ExitStage);
		}
		else if (IS_DISABLED_CONTROL_JUST_PRESSED(0, corner->CutInput))
		{
			PaintingRequestStage(m, corner->CutStage);
		}
	}

	static bool StageDone_Painting(InteractableInstance& inst, size_t stageIndex)
	{
		if (FindPaintingCorner(stageIndex))
			return (inst.Mini.Flags & PtFlagLeave) != 0;

		return IsStageFinished(inst, inst.Def->Stages[stageIndex]);
	}

	static size_t GetNextStage_Painting(InteractableInstance& inst, size_t currentStage)
	{
		MiniGameState& m = inst.Mini;

		switch (currentStage)
		{
		case PtStageEnter:
		case PtStageReenterTL:
			return PtStageIdleTL;

		case PtStageIdleTL:
		case PtStageIdleTR:
		case PtStageIdleBR:
		case PtStageIdleTL2:
			m.Flags &= ~PtFlagLeave;
			return m.NextStage;

		case PtStageCutRight: return PtStageIdleTR;
		case PtStageCutDownA: return PtStageIdleBR;
		case PtStageCutLeft:  return PtStageIdleTL2;
		case PtStageCutDownB: return PtStageSuccess;

		default:
			return inst.Def->Stages.size();
		}
	}

	static void CustomCleanup_Painting(InteractableInstance& inst)
	{
		switch (inst.CurrentStage)
		{
		case PtStageExitTL:  inst.ResumeStage = PtStageReenterTL; break;
		case PtStageSuccess: inst.bCleanupDone = true;            break;
		}
	}

	//4H.Electric Box Controls

	enum ElectricBoxStage : size_t { EbStageEnter, EbStageLoop, EbStageExit };
	enum ElectricBoxFlags { EbFlagLeave = 1 };

	static const int   ElectricBoxInputExit = INPUT_ATTACK;
	static const DWORD ElectricBoxExitGraceMs = 500;

	static void OnStageStart_ElectricBox(InteractableInstance& inst, size_t stageIndex)
	{
		if (stageIndex == EbStageEnter)
			inst.Mini = MiniGameState();
		else if (stageIndex == EbStageLoop)
			Game::CustomHelpText::ShowTimedText("~INPUT_ATTACK~ to end interactable.", 10000);
	}

	static void OnStageTick_ElectricBox(InteractableInstance& inst, size_t stageIndex)
	{
		DISABLE_CONTROL_ACTION(0, INPUT_ATTACK, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_LIGHT, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_HEAVY, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_ALTERNATE, TRUE);

		if (stageIndex != EbStageLoop || (inst.Mini.Flags & EbFlagLeave))
			return;

		if (IS_DISABLED_CONTROL_JUST_PRESSED(0, ElectricBoxInputExit)
			&& (GET_GAME_TIMER() - inst.ActivationTime) > ElectricBoxExitGraceMs)
		{
			inst.Mini.Flags |= EbFlagLeave;
		}
	}

	static bool StageDone_ElectricBox(InteractableInstance& inst, size_t stageIndex)
	{
		if (stageIndex == EbStageLoop)
			return (inst.Mini.Flags & EbFlagLeave) != 0;

		return IsStageFinished(inst, inst.Def->Stages[stageIndex]);
	}

//4I. Lockbox
	static const int LockboxCount = 4;
	static const char* const LockboxDicts[LockboxCount] =
	{
		"anim@scripted@cbr5@ig3_drill_box@pattern_01@lockbox_01@male@",
		"anim@scripted@cbr5@ig3_drill_box@pattern_01@lockbox_02@male@",
		"anim@scripted@cbr5@ig3_drill_box@pattern_01@lockbox_03@male@",
		"anim@scripted@cbr5@ig3_drill_box@pattern_01@lockbox_04@male@",
	};

	enum LockboxStage : size_t
	{
		LbStageEnter, LbStageIdle, LbStageAction, LbStageTransToIdle,
		LbStageReward, LbStageKeycard, LbStageNoReward, LbStageExit
	};
	enum LockboxSlot { LbSlotBag, LbSlotDrill, LbSlotMoneyBag, LbSlotKeycard };
	enum LockboxFlags { LbFlagLeave = 1 };
	enum LockboxOutcome { LbOutcomeNone, LbOutcomeReward, LbOutcomeKeycard, LbOutcomeNothing };

	static const int   LockboxInputDrill = INPUT_ATTACK;
	static const int   LockboxInputExit = INPUT_CONTEXT;
	static const int   LockboxInputReward = INPUT_MOVE_LEFT_ONLY;
	static const int   LockboxInputKeycard = INPUT_MOVE_RIGHT_ONLY;
	static const int   LockboxInputNothing = INPUT_JUMP;
	static const DWORD LockboxExitGraceMs = 500;
	static const bool  LockboxTrace = false;
	static const size_t LockboxNextBoxStage = LbStageIdle;

	static const char* const LockboxCabinetSuffix = "_ch_prop_ch_sec_cabinet_01abc";
	static const char* const LockboxDrillSuffix = "_ch_prop_vault_drill_01a";
	static const char* const LockboxBagSuffix = "_p_m_bag_var22_arm_s";
	static const char* const LockboxCamSuffix = "_cam";

	static int GetLockboxOutcome(const InteractableInstance& inst, int box)
	{
		return (inst.Mini.Score >> (box * 2)) & 3;
	}

	static void SetLockboxOutcome(InteractableInstance& inst, int box, int outcome)
	{
		inst.Mini.Score &= ~(3 << (box * 2));
		inst.Mini.Score |= (outcome & 3) << (box * 2);
	}

	static int FirstUnopenedLockbox(const InteractableInstance& inst)
	{
		for (int i = 0; i < LockboxCount; i++)
		{
			if (GetLockboxOutcome(inst, i) == LbOutcomeNone)
				return i;
		}
		return -1;
	}

	static void LockboxRequestStage(MiniGameState& m, size_t stage)
	{
		m.NextStage = stage;
		m.Flags |= LbFlagLeave;
	}

	static void DrawLockboxTrace(const InteractableInstance& inst, size_t stageIndex)
	{
		if (!LockboxTrace)
			return;

		std::string line = "Lockbox " + std::to_string(inst.Mini.Step + 1) + "/" + std::to_string(LockboxCount)
			+ "  stage " + std::to_string((int)stageIndex)
			+ "  phase " + std::to_string(inst.SyncedScene != -1 ? GET_SYNCHRONIZED_SCENE_PHASE(inst.SyncedScene) : -1.0f)
			+ "  outcomes";
		for (int i = 0; i < LockboxCount; i++)
			line += " " + std::to_string(GetLockboxOutcome(inst, i));

		Game::Print::SetupDraw(GTAfont::Impact, Vector2(0.35f, 0.35f), true, false, true);
		Game::Print::drawstring(line, 0.5f, 0.05f);
	}

	static Stage MakeLockboxStage(const std::string& action, int timeoutMs, bool looped)
	{
		Stage stage = Stage(timeoutMs)
			.PlayerClip(action.c_str())
			.PrimaryPropClip((action + LockboxCabinetSuffix).c_str())
			.ExtraPropClip(LbSlotBag, (action + LockboxBagSuffix).c_str())
			.ExtraPropClip(LbSlotDrill, (action + LockboxDrillSuffix).c_str())
			.CamAnim((action + LockboxCamSuffix).c_str());

		if (looped)
			stage.LoopsUntilDone();

		return stage;
	}

	static void SpawnLockboxPersistentProps(InteractableInstance& inst)
	{
		for (const char* dict : LockboxDicts)
			RequireAnimDict(inst, dict);
	}

	static void SpawnLockboxRewardProp(InteractableInstance& inst, size_t slot)
	{
		if (slot >= inst.ExtraEnts.size() || slot >= inst.Def->ExtraProps.size())
			return;

		if (inst.ExtraEnts[slot].handle.Exists())
			EntityManagement::DeleteEntity(inst.ExtraEnts[slot]);

		const ExtraPropDef& def = inst.Def->ExtraProps[slot];
		SpoonerEntity e = EntityManagement::AddProp(def.PropModel, def.Label);
		ApplyPlayerInteriorRoom(e);
		if (e.handle.Exists())
		{
			e.handle.SetIsCollisionEnabled(false);
			EntityManagement::AttachEntity(e, inst.Ent.handle, 0, Vector3(), Vector3());
			EntityManagement::RemoveEntityFromDb(e);
		}
		inst.ExtraEnts[slot] = e;
	}

	static void DeleteLockboxRewardProp(InteractableInstance& inst, size_t slot)
	{
		if (slot < inst.ExtraEnts.size() && inst.ExtraEnts[slot].handle.Exists())
			EntityManagement::DeleteEntity(inst.ExtraEnts[slot]);
	}

	static void OnStageStart_Lockbox(InteractableInstance& inst, size_t stageIndex)
	{
		MiniGameState& m = inst.Mini;

		int box = m.Step;
		if (box < 0) box = 0;
		if (box > LockboxCount - 1) box = LockboxCount - 1;
		inst.ActiveAnimDict = LockboxDicts[box];

		if (stageIndex == LbStageEnter)
		{
			m.Flags &= ~LbFlagLeave;
			inst.bAnchorLocked = true;
		}
		else if (stageIndex == LbStageReward)
		{
			SpawnLockboxRewardProp(inst, (size_t)LbSlotMoneyBag);
		}
		else if (stageIndex == LbStageKeycard)
		{
			SpawnLockboxRewardProp(inst, (size_t)LbSlotKeycard);
		}
	}

	static void OnStageTick_Lockbox(InteractableInstance& inst, size_t stageIndex)
	{
		DISABLE_CONTROL_ACTION(0, LockboxInputDrill, TRUE);
		DISABLE_CONTROL_ACTION(0, LockboxInputReward, TRUE);
		DISABLE_CONTROL_ACTION(0, LockboxInputKeycard, TRUE);
		DISABLE_CONTROL_ACTION(0, LockboxInputNothing, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MOVE_LR, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_LIGHT, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_HEAVY, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_ALTERNATE, TRUE);

		DrawLockboxTrace(inst, stageIndex);

		const bool isHub = stageIndex == LbStageIdle || stageIndex == LbStageAction;
		MiniGameState& m = inst.Mini;
		if (!isHub || (m.Flags & LbFlagLeave))
			return;

		const bool holding = IS_DISABLED_CONTROL_PRESSED(0, LockboxInputDrill) != 0;

		if (stageIndex == LbStageIdle)
		{
			if (holding)
			{
				LockboxRequestStage(m, LbStageAction);
			}
			else if (PAD::IS_CONTROL_JUST_PRESSED(0, LockboxInputExit)
				&& (GET_GAME_TIMER() - inst.ActivationTime) > LockboxExitGraceMs)
			{
				LockboxRequestStage(m, LbStageExit);
			}
			return;
		}

		if (IS_DISABLED_CONTROL_JUST_PRESSED(0, LockboxInputReward))
			LockboxRequestStage(m, LbStageReward);
		else if (IS_DISABLED_CONTROL_JUST_PRESSED(0, LockboxInputKeycard))
			LockboxRequestStage(m, LbStageKeycard);
		else if (IS_DISABLED_CONTROL_JUST_PRESSED(0, LockboxInputNothing))
			LockboxRequestStage(m, LbStageNoReward);
		else if (!holding)
			LockboxRequestStage(m, LbStageIdle);
	}

	static bool StageDone_Lockbox(InteractableInstance& inst, size_t stageIndex)
	{
		if (stageIndex == LbStageIdle || stageIndex == LbStageAction)
			return (inst.Mini.Flags & LbFlagLeave) != 0;

		return IsStageFinished(inst, inst.Def->Stages[stageIndex]);
	}

	static size_t GetNextStage_Lockbox(InteractableInstance& inst, size_t currentStage)
	{
		MiniGameState& m = inst.Mini;

		switch (currentStage)
		{
		case LbStageEnter:
		case LbStageTransToIdle:
			return LbStageIdle;

		case LbStageIdle:
		case LbStageAction:
			m.Flags &= ~LbFlagLeave;
			return m.NextStage;

		case LbStageReward:
		case LbStageKeycard:
		case LbStageNoReward:
		{
			const int outcome = (currentStage == LbStageReward) ? LbOutcomeReward
				: (currentStage == LbStageKeycard) ? LbOutcomeKeycard
				: LbOutcomeNothing;
			SetLockboxOutcome(inst, m.Step, outcome);

			DeleteLockboxRewardProp(inst, (size_t)LbSlotMoneyBag);
			DeleteLockboxRewardProp(inst, (size_t)LbSlotKeycard);

			const int next = FirstUnopenedLockbox(inst);
			if (next < 0)
				return inst.Def->Stages.size();

			m.Step = next;
			return LockboxNextBoxStage;
		}

		default:
			return inst.Def->Stages.size();
		}
	}

	static void CustomCleanup_Lockbox(InteractableInstance& inst)
	{
		inst.Mini.Flags &= ~LbFlagLeave;

		if (FirstUnopenedLockbox(inst) < 0)
			inst.bCleanupDone = true;
	}

	static const char* GetHint_Lockbox(InteractableInstance& inst, size_t stageIndex)
	{
		switch (stageIndex)
		{
		case LbStageAction:
			return "~INPUT_MOVE_LEFT_ONLY~ Reward~n~~INPUT_MOVE_RIGHT_ONLY~ Keycard~n~~INPUT_JUMP~ Nothing";

		case LbStageEnter:
		case LbStageIdle:
		case LbStageTransToIdle:
			return "Hold ~INPUT_ATTACK~ to drill into the lockers.~n~~INPUT_CONTEXT~ to stop drilling the lockers.";

		default:
			return nullptr;
		}
	}

	//4J. Trolley Interactable
	enum TrolleyStage : size_t { LtStageIntro, LtStageGrab, LtStageExit };
	enum TrolleySlot { LtSlotBag, LtSlotItem };

	static const float TrolleyBaseRate = 1.0f;
	static const float TrolleyFastRate = 1.4f;

	static const float TrolleyItemBoxScale = 1.0f;
	static const float TrolleyBoxScale = 1.0f;
	static const float TrolleyBagBoxScale = 0.4f;
	static const bool  TrolleyDrawBoxes = false; //Not needed anymore but kept in case something fucks up again.

	struct TrolleyItem
	{
		Hash Model;
		const char* Hint;
		Vector3 HandOffset;
		Vector3 HandRotation;
	};

	static const std::vector<TrolleyItem> vTrolleyItems =
	{
		{ ItemCash,     "Hold ~INPUT_ATTACK~ to quickly grab cash.",     Vector3(), Vector3() },
		{ ItemGold,     "Hold ~INPUT_ATTACK~ to quickly grab gold.",     Vector3(), Vector3() },
		{ ItemDiamonds, "Hold ~INPUT_ATTACK~ to quickly grab diamonds.", Vector3(), Vector3() },
	};

	static const TrolleyItem* FindTrolleyItem(Hash model)
	{
		for (const auto& item : vTrolleyItems)
		{
			if (item.Model == model)
				return &item;
		}
		return nullptr;
	}

	struct HitBox
	{
		Vector3 Center;
		Vector3 Axis[3];
		float Half[3];
	};

	static float Dot3(const Vector3& a, const Vector3& b)
	{
		return a.x * b.x + a.y * b.y + a.z * b.z;
	}

	static bool NormalizeAxis(Vector3& v)
	{
		const float len = sqrtf(Dot3(v, v));
		if (len < 0.0001f)
			return false;
		v.x /= len;
		v.y /= len;
		v.z /= len;
		return true;
	}

	static bool MakeHitBox(const GTAentity& e, float scale, HitBox& out)
	{
		if (!e.Exists())
			return false;

		out.Center = e.GetPosition();
		out.Axis[0] = e.RightVector();
		out.Axis[1] = e.ForwardVector();
		out.Axis[2] = e.UpVector();
		for (int i = 0; i < 3; i++)
		{
			if (!NormalizeAxis(out.Axis[i]))
				return false;
		}

		Vector3 d1, d2;
		e.ModelDimensions(d1, d2);
		out.Half[0] = fmaxf(fabsf(d1.x), fabsf(d2.x)) * scale;
		out.Half[1] = fmaxf(fabsf(d1.y), fabsf(d2.y)) * scale;
		out.Half[2] = fmaxf(fabsf(d1.z), fabsf(d2.z)) * scale;
		return true;
	}

	static bool HitBoxesOverlap(const HitBox& A, const HitBox& B)
	{
		const float* a = A.Half;
		const float* b = B.Half;

		float R[3][3], AbsR[3][3];

		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 3; j++)
			{
				R[i][j] = Dot3(A.Axis[i], B.Axis[j]);
				AbsR[i][j] = fabsf(R[i][j]) + 0.00001f;
			}
		}

		const Vector3 d = B.Center - A.Center;
		const float t[3] = {
			Dot3(d, A.Axis[0]),
			Dot3(d, A.Axis[1]),
			Dot3(d, A.Axis[2])
		};

		for (int i = 0; i < 3; i++)
		{
			if (fabsf(t[i]) > a[i] +
				b[0] * AbsR[i][0] +
				b[1] * AbsR[i][1] +
				b[2] * AbsR[i][2])
				return false;
		}

		for (int j = 0; j < 3; j++)
		{
			const float ra =
				a[0] * AbsR[0][j] +
				a[1] * AbsR[1][j] +
				a[2] * AbsR[2][j];

			const float distance =
				t[0] * R[0][j] +
				t[1] * R[1][j] +
				t[2] * R[2][j];

			if (fabsf(distance) > ra + b[j])
				return false;
		}

		for (int i = 0; i < 3; i++)
		{
			const int i1 = (i + 1) % 3;
			const int i2 = (i + 2) % 3;

			for (int j = 0; j < 3; j++)
			{
				const int j1 = (j + 1) % 3;
				const int j2 = (j + 2) % 3;

				const float ra =
					a[i1] * AbsR[i2][j] +
					a[i2] * AbsR[i1][j];

				const float rb =
					b[j1] * AbsR[i][j2] +
					b[j2] * AbsR[i][j1];

				const float distance =
					t[i2] * R[i1][j] -
					t[i1] * R[i2][j];

				if (fabsf(distance) > ra + rb)
					return false;
			}
		}

		return true;
	}

	static void DrawHitBox(const HitBox& box, RGBA colour)
	{
		Vector3 c[8];
		for (int i = 0; i < 8; i++)
		{
			const float sx = (i & 1) ? 1.0f : -1.0f;
			const float sy = (i & 2) ? 1.0f : -1.0f;
			const float sz = (i & 4) ? 1.0f : -1.0f;
			c[i] = box.Center
				+ box.Axis[0] * (box.Half[0] * sx)
				+ box.Axis[1] * (box.Half[1] * sy)
				+ box.Axis[2] * (box.Half[2] * sz);
		}

		static const int edges[12][2] =
		{
			{ 0,1 },{ 2,3 },{ 4,5 },{ 6,7 },
			{ 0,2 },{ 1,3 },{ 4,6 },{ 5,7 },
			{ 0,4 },{ 1,5 },{ 2,6 },{ 3,7 }
		};
		for (const auto& e : edges)
			World::DrawLine(c[e[0]], c[e[1]], colour);
	}

	static void SetTrolleyItemVisible(InteractableInstance& inst, bool visible)
	{
		if (inst.ExtraEnts.size() <= (size_t)LtSlotItem)
			return;

		SpoonerEntity& item = inst.ExtraEnts[LtSlotItem];
		if (item.handle.Exists() && item.handle.IsVisible() != visible)
			item.handle.SetVisible(visible);
	}

	static void UpdateTrolleyItem(InteractableInstance& inst)
	{
		if (inst.ExtraEnts.size() <= (size_t)LtSlotItem || !inst.ExtraEnts[LtSlotItem].handle.Exists())
			return;

		HitBox itemBox;
		if (!MakeHitBox(inst.ExtraEnts[LtSlotItem].handle, TrolleyItemBoxScale, itemBox))
			return;

		HitBox trolleyBox, bagBox;
		const bool haveTrolley = MakeHitBox(inst.Ent.handle, TrolleyBoxScale, trolleyBox);
		const bool haveBag = MakeHitBox(inst.ExtraEnts[LtSlotBag].handle, TrolleyBagBoxScale, bagBox);

		const bool touchingTrolley = haveTrolley && HitBoxesOverlap(itemBox, trolleyBox);
		const bool touchingBag = haveBag && HitBoxesOverlap(itemBox, bagBox);

		if (touchingTrolley && !touchingBag)
			SetTrolleyItemVisible(inst, true);
		else if (touchingBag && !touchingTrolley)
			SetTrolleyItemVisible(inst, false);

		if (TrolleyDrawBoxes)
		{
			DrawHitBox(itemBox, RGBA(255, 255, 0, 255));
			if (haveTrolley) DrawHitBox(trolleyBox, RGBA(0, 255, 0, 255));
			if (haveBag) DrawHitBox(bagBox, RGBA(0, 128, 255, 255));

			std::string line = std::string("trolley ") + (touchingTrolley ? "1" : "0")
				+ "  bag " + (touchingBag ? "1" : "0")
				+ "  item " + (inst.ExtraEnts[LtSlotItem].handle.IsVisible() ? "shown" : "hidden");
			Game::Print::SetupDraw(GTAfont::Impact, Vector2(0.35f, 0.35f), true, false, true);
			Game::Print::drawstring(line, 0.5f, 0.05f);
		}
	}

	static void OnStageStart_Trolley(InteractableInstance& inst, size_t /*stageIndex*/)
	{
		SetTrolleyItemVisible(inst, false);
	}

	static void OnStageTick_GrabSpeed(InteractableInstance& inst, size_t stageIndex)
	{
		DISABLE_CONTROL_ACTION(0, INPUT_ATTACK, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_LIGHT, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_HEAVY, TRUE);
		DISABLE_CONTROL_ACTION(0, INPUT_MELEE_ATTACK_ALTERNATE, TRUE);

		if (stageIndex != LtStageGrab || inst.SyncedScene == -1)
			return;

		const bool fast = IS_DISABLED_CONTROL_PRESSED(0, INPUT_ATTACK) != 0;
		SET_SYNCHRONIZED_SCENE_RATE(inst.SyncedScene, fast ? TrolleyFastRate : TrolleyBaseRate);
	}

	static void OnStageTick_Trolley(InteractableInstance& inst, size_t stageIndex)
	{
		OnStageTick_GrabSpeed(inst, stageIndex);

		if (stageIndex == LtStageGrab)
			UpdateTrolleyItem(inst);
	}

	static const char* GetHint_Trolley(InteractableInstance& inst, size_t stageIndex)
	{
		if (stageIndex != LtStageGrab)
			return nullptr;

		if (inst.Def->ExtraProps.size() > (size_t)LtSlotItem)
		{
			if (const TrolleyItem* item = FindTrolleyItem(inst.Def->ExtraProps[LtSlotItem].PropModel))
				return item->Hint;
		}
		return "Hold ~INPUT_ATTACK~ to grab faster.";
	}

//4K. Laumdry Machime
	static const char* const LaundryDict = "anim@scripted@cbr1@ig1_washmach_grab_cash@male@";
	enum LaundrySlot { LmSlotBag, LmSlotMoney };

	static Stage MakeLaundryStage(int timeoutMs, const std::string& action)
	{
		Stage stage = Stage(timeoutMs)
			.PlayerClip(action.c_str())
			.Facial((action + "_facial").c_str())
			.ExtraPropClip(LmSlotBag, (action + "_bag").c_str())
			.PrimaryPropClip((action + "_dryer").c_str())
			.ExtraPropClip(LmSlotMoney, (action + "_dryermoney").c_str());
		return stage;
	}

	static const char* GetHint_Laundry(InteractableInstance&, size_t stageIndex)
	{
		return stageIndex == LtStageGrab ? "Hold ~INPUT_ATTACK~ to quickly grab cash." : nullptr;
	}

	//4L. Climb Out of Crate
	static void OnStageTick_ClimbOutofCrate(InteractableInstance& inst, size_t stageIndex)
	{
		if (inst.Ent.handle.Exists() &&
			stageIndex < inst.Def->Stages.size() &&
			std::string(CurrentAnimDict(inst)) == "anim@scripted@cbr6@ig1_climb_out_box@male@" &&
			inst.Def->Stages[stageIndex].CamClip.empty())
		{
			SET_GAMEPLAY_CAM_IGNORE_ENTITY_COLLISION_THIS_UPDATE(inst.Ent.handle.Handle());
		}

		OnStageTick_ElectricBox(inst, stageIndex);
	}

	//4M. Cash Register
	static void OnStageStart_RobTill(InteractableInstance& inst, size_t stageIndex)
	{
		if (stageIndex != 0)
			return;

		inst.bPrimaryBaseValid = false;

		if (CalibrateSceneOrigin(inst, "till_start_loop_till", "mp_am_hold_up") && inst.bSceneBaseValid)
		{
			inst.PrimaryBasePos = inst.SceneBasePos;
			inst.PrimaryBaseYaw = inst.SceneBaseYaw;
			inst.bPrimaryBaseValid = true;
			inst.bSceneBaseValid = false;
		}
	}

	// ========================================================================
	//  5. DEFINITIONS
	//     Adding a new grab stack is one line in vInteractables, e.g.
	//         MakeGrabStack("Grab Diamonds", DiamondStack, GrabGoldDict, "grab_gold"),
	// ========================================================================
	static const char* const GrabCashDict = "anim@scripted@player@mission@tun_table_grab@cash@";
	static const char* const GrabGoldDict = "anim@scripted@player@mission@tun_table_grab@gold@";

	static Interactable MakeGrabStack(const char* label, Hash stackModel, const char* animDict, const char* stackClip)
	{
		return Interactable(label, stackModel)
			.AnimDict(animDict)
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddStage(Stage(6000)
				.ExtraPropClip(0, "enter_bag")
				.PlayerClip("enter")
				.Facial("enter_facial"))
			.AddStage(Stage(30000)
				.PrimaryPropClip(stackClip)
				.ExtraPropClip(0, "grab_bag")
				.PlayerClip("grab")
				.Facial("grab_facial"))
			.AddStage(Stage(6000)
				.ExtraPropClip(0, "exit_bag")
				.PlayerClip("exit")
				.Facial("exit_facial"))
			.DeletePropsWhenDone()
			.StandOffset(0.0f, -0.85f, 0.10f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene();
	}

	static Interactable MakeGrabClipboard(const char* label, Hash model)
	{
		return Interactable("Grab Clipboard", ClipboardSchedule)
			.AnimDict("anim@heists@prison_heiststation@")
			.AddExtraProp(ExtraProp("Grabbed Clipboard", ClipboardSchedule2)
				.AttachToPlayer(AttachBone::LeftWrist)
				.SpawnedByHook())
			.AddStage(Stage(30000)
				.PrimaryPropClip("pickup_bus_schedule_schedule")
				.PlayerClip("pickup_bus_schedule")
				.CamAnim("pickup_bus_schedule_cam"))
			.DeletePropsWhenDone()
			.StandOffset(0.0f, 0.0f, 0.10f)
			.InteractRange(1.0f)
			.SlideToMark(8.0f, -1.20f)
			.PrimaryPropIgnoresSceneOrigin()
			.UnarmedDuringScene()
			.KeepPlayerWhereTheyStand()
			.PlayerUsesTaskPlayAnim()
			.OnStageStart(&OnStageStart_Clipboard);
	}

	static Interactable MakePullHardDrive1()
	{
		return Interactable("Pull Hard Drive (With Bag)", ServerCleanStack)
			.AnimDict("anim@scripted@player@mission@tun_bunk_ig1_hdd_server@male@")
			.AddExtraProp(ExtraProp("Server Drive", ServerDrive)
				.AttachToPrimaryProp(Vector3(0.0f, -0.2700f, 0.9000f))
				.SpawnsAtPlacement()
				.PinnedUntilActivated()
				.DeleteWhenDone())
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddStage(Stage(30000)
				.PlayerClip("action")
				.ExtraPropClip(0, "action_drive")
				.ExtraPropClip(1, "action_bag")
				.Facial("action_facial")
				.Blend(16.0f, -16.0f))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -1.0f, 1.0f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.SceneOrigin(0.0f, -0.3f, 0.7f)
			.PrimaryPropIgnoresSceneOrigin()
			.PlayerAlsoPlaysEntityAnim()
			.UnarmedDuringScene()
			.OnSpawn(&SpawnContainerPersistentProps);
		// Big thanks to HKH for the help on this one!
	}

	static Interactable MakePullHardDrive2()
	{
		return Interactable("Pull Hard Drive", ServerCleanStack)
			.AnimDict("anim@scripted@player@fix_club_ig1_hdd_remove@male@")
			.AddExtraProp(ExtraProp("Server Drive", ServerDrive)
				.AttachToPrimaryProp(Vector3(0.0f, -0.2700f, 0.9000f))
				.SpawnsAtPlacement()
				.PinnedUntilActivated()
				.DeleteWhenDone())
			.AddStage(Stage(30000)
				.PlayerClip("action")
				.PrimaryPropClip("action_server")
				.ExtraPropClip(0, "action_drive")
				.Facial("action_facial")
				.Blend(16.0f, -16.0f))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -1.0f, 1.0f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.SceneOrigin(0.0f, -0.3f, 0.8f)
			.PrimaryPropIgnoresSceneOrigin()
			.PlayerAlsoPlaysEntityAnim()
			.UnarmedDuringScene()
			.OnSpawn(&SpawnContainerPersistentProps);
	}

	static Interactable MakeOpenContainer(const char* label, Hash closedModel, Hash openedModel, const char* animDict)
	{
		return Interactable(label, closedModel)
			.AddExtraProp(ExtraProp("Opened Container", openedModel)
				.AttachToPrimaryProp()
				.StartsHidden()
				.KeepWhenDone())
			.AnimDict(animDict)
			.AddStage(Stage(6000)
				.PlayerClip("action")
				.PrimaryPropClip("action_container")
				.Facial("action_facial"))
			.KeepPropsWhenDone()
			.AddEndState(EndState::Primary().Alpha(0).Collision(CollisionState::Off))
			.AddEndState(EndState::Extra(0).Alpha(255).Collision(CollisionState::On).Visibility(VisibilityState::Shown))
			.StandOffset(0.0f, -3.90f, 1.25f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene();
	}

	// Extra slots: 0 Bag, 1 Grinder, 2 Lock, 3 Collision proxy.
	static Interactable MakeAngleGrinderContainer()
	{
		return Interactable("Open Container (Angle Grinder)", TrContainer01a)
			.RandomPrimaryModel({ TrContainer01a, TrContainer01b, TrContainer01c, TrContainer01d, TrContainer01e,
								  TrContainer01f, TrContainer01g, TrContainer01h, TrContainer01i })
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddExtraProp(ExtraProp("Angle Grinder", TrGrinder01a).AttachToPlayer(AttachBone::LeftWrist))
			.AddExtraProp(ExtraProp("Lock", TrLock01a)
				.AttachToPrimaryProp(Vector3(0.0f, -1.8130f, 1.2000f))
				.SpawnsAtPlacement()
				.KeepWhenDone()
				.PinnedUntilActivated())
			.AddExtraProp(ExtraProp("Container Collision", TrContCollision)
				.AttachToPrimaryProp()
				.StartsHidden()
				.SpawnsAtPlacement()
				.KeepWhenDone())
			.AnimDict("anim@scripted@player@mission@tunf_train_ig1_container_p1@male@")
			.AddStage(Stage(30000)
				.PlayerClip("action")
				.PrimaryPropClip("action_container")
				.ExtraPropClip(0, "action_bag")
				.ExtraPropClip(1, "action_angle_grinder")
				.ExtraPropClip(2, "action_lock"))
			.KeepPropsWhenDone()
			.AddEndState(EndState::Primary().Alpha(255).Collision(CollisionState::Off).Visibility(VisibilityState::Shown))
			.AddEndState(EndState::Extra(3).Alpha(0).Collision(CollisionState::On).Visibility(VisibilityState::Hidden))
			.StandOffset(0.0f, -2.35f, 1.0f)
			.InteractRange(0.50f)
			.OnSpawn(&SpawnContainerPersistentProps)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene()
			.OnSpawn(&SpawnContainerPersistentProps);
	}

	static Interactable MakeElectricBox(const char* label, Hash model)
	{
		return Interactable(label, model)
			.AnimDict("anim@scripted@heist@ig9_control_tower@male@")
			.AddStage(Stage(6000).PlayerClip("enter").PrimaryPropClip("enter_electric_box"))
			.AddStage(Stage(NoTimeout).PlayerClip("loop").PrimaryPropClip("loop_electric_box").Facial("loop_facial").LoopsUntilDone())
			.AddStage(Stage(6000).PlayerClip("exit").PrimaryPropClip("exit_electric_box"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -1.0f, 1.25f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene()
			.OnStageStart(&OnStageStart_ElectricBox)
			.OnStageTick(&OnStageTick_ElectricBox)
			.StageEndsWhen(&StageDone_ElectricBox);
	}

	static Interactable MakeLever(const char* label, Hash model, float standZ)
	{
		return Interactable(label, model)
			.AnimDict("anim@scripted@heist@ig2_hand_lever@male@")
			.AddStage(Stage(6000).PlayerClip("enter").PrimaryPropClip("enter_lever").Facial("enter_male_facial"))
			.AddStage(Stage(6000).PlayerClip("exit").PrimaryPropClip("exit_lever").Facial("exit_male_facial"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.65f, standZ)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene();
	}

	static Interactable MakeLever5()
	{
		return Interactable("Flip Lever 5 (Disable Antenna)", Lever5AntennaOff)
			.AnimDict("anim@scripted@heist@ig2_hand_lever@male@antena@")
			.AddExtraProp(ExtraProp("Antenna", Lever5AntennaOn)
				.StartsHidden()
				.AttachToPrimaryProp()
				.KeepWhenDone())
			.AddStage(Stage(6000).PlayerClip("enter").PrimaryPropClip("enter_antena"))
			.AddEndState(EndState::Primary().Alpha(0).Collision(CollisionState::On))
			.AddEndState(EndState::Extra(0).Alpha(255).Collision(CollisionState::Off).Visibility(VisibilityState::Shown))
			.AddStage(Stage(6000).PlayerClip("exit").ExtraPropClip(0, "exit_antena"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.65f, 1.0f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene();
	}

	static Interactable MakePowerBox(const char* label, Hash model)
	{
		return Interactable(label, model)
			.AnimDict("anim@gangops@hanger@fuse_box@")
			.AddStage(Stage(6000).PlayerClip("switch_on").PrimaryPropClip("switch_on_box"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.85f, 0.0f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene();
	}

	static Stage MakeOverheatStage(int n)
	{
		const std::string base = "overheat_react_0" + std::to_string(n);
		return Stage(6000)
			.PlayerClip(base.c_str())
			.PrimaryPropClip((base + "_glass_display").c_str())
			.ExtraPropClip(1, (base + "_cutter").c_str())
			.ExtraPropClip(0, (base + "_bag").c_str())
			.Facial((base + "_facial").c_str())
			.CamAnim((base + "_cam").c_str());
	}

	static const char* const StealPaintingDict = "anim_heist@hs3f@ig11_steal_painting@male@";
	struct StealPaintingLayout
	{
		const char* PrimarySuffix;
		int BagSlot;
		int PaintingSlot;
	};

	static const StealPaintingLayout StealPaintingOnWall = { "ch_prop_vault_painting_01a", 0, -1 };
	static const StealPaintingLayout StealPaintingInCase = { "ch_prop_ch_sec_cabinet_02a", 0, 1 };

	static Stage MakeStealPaintingStage(const std::string& version, const char* action,
		const StealPaintingLayout& layout = StealPaintingOnWall,
		int timeoutMs = 30000, bool looped = false, const std::string& camSuffix = std::string())
	{
		const std::string base = version + "_" + action;

		Stage stage = Stage(timeoutMs)
			.PlayerClip(base.c_str())
			.PrimaryPropClip((base + "_" + layout.PrimarySuffix).c_str())
			.ExtraPropClip(layout.BagSlot, (base + "_hei_p_m_bag_var22_arm_s").c_str())
			.PlayerWeaponClip((base + "_w_me_switchblade").c_str())
			.PauseOnEnd();

		if (layout.PaintingSlot >= 0)
			stage.ExtraPropClip(layout.PaintingSlot, (base + "_ch_prop_vault_painting_01a").c_str());

		if (looped)
			stage.LoopsUntilDone();

		if (!camSuffix.empty())
			stage.CamAnim((base + camSuffix).c_str());

		return stage;
	}

	static std::vector<InteractableStage> MakePaintingStages(const std::string& version, const StealPaintingLayout& layout)
	{
		const std::string enterCam = std::string("_cam_") + PaintingEnterCamSuffix;
		const std::string successCam = (version == "ver_01") ? "_cam_re1" : "_cam";

		auto timed = [&](const char* action, const std::string& cam)
			{ return MakeStealPaintingStage(version, action, layout, PaintingStageTimeoutMs, false, cam).Build(); };
		auto idle = [&](const char* action)
			{ return MakeStealPaintingStage(version, action, layout, NoTimeout, true, "_cam").Build(); };

		std::vector<InteractableStage> stages;
		stages.push_back(timed("top_left_enter", enterCam));
		stages.push_back(idle("cutting_top_left_idle"));
		stages.push_back(timed("cutting_top_left_to_right", "_cam"));
		stages.push_back(idle("cutting_top_right_idle"));
		stages.push_back(timed("cutting_right_top_to_bottom", "_cam"));
		stages.push_back(idle("cutting_bottom_right_idle"));
		stages.push_back(timed("cutting_bottom_right_to_left", "_cam"));
		stages.push_back(idle("cutting_top_left_idle"));
		stages.push_back(timed("cutting_left_top_to_bottom", "_cam"));
		stages.push_back(timed("with_painting_exit", successCam));
		stages.push_back(timed("top_left_exit", "_cam"));
		stages.push_back(timed("top_left_re-enter", enterCam));
		return stages;
	}

	static Interactable& AddPaintingControls(Interactable& i)
	{
		return i.Repeatable()
			.OnStageStart(&OnStageStart_Painting)
			.OnStageTick(&OnStageTick_Painting)
			.StageEndsWhen(&StageDone_Painting)
			.PickNextStage(&GetNextStage_Painting)
			.OnCleanup(&CustomCleanup_Painting);
	}

	//0 Bag, 1 Cutter, 2 Display Case (Opened), 3 Glass Piece, 4 Treasure (Display), 5 Treasure (Item).
	static Interactable MakeDisplayCase()
	{
		return Interactable("Cut Open Display Case", DisplayCase1)
			.AnimDict("anim@scripted@heist@ig16_glass_cut@male@")
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddExtraProp(ExtraProp("Plasma Cutter", PlasmaCutter)
				.AttachToPlayer(AttachBone::RightWrist)
				.SpawnedByHook()
				.KeepWhenDone())
			.AddExtraProp(ExtraProp("Display Case (Opened)", DisplayCase2)
				.AttachToPrimaryProp().StartsHidden().KeepWhenDone().PinnedUntilActivated().SpawnedByHook())
			.AddExtraProp(ExtraProp("Glass Piece", DisplayCase3)
				.AttachToPlayer(AttachBone::RightWrist).SpawnedByHook())
			.AddExtraProp(ExtraProp("Treasure (Display)", PericoTarget1B)
				.AttachToPrimaryProp().KeepWhenDone().PinnedUntilActivated().SpawnedByHook())
			.AddExtraProp(ExtraProp("Treasure (Item)", PericoTarget1A)
				.AttachToPrimaryProp().KeepWhenDone().PinnedUntilActivated().SpawnedByHook())
			.AddStage(Stage(6000)
				.PlayerClip("enter")
				.PrimaryPropClip("enter_glass_display")
				.ExtraPropClip(1, "enter_cutter")
				.ExtraPropClip(0, "enter_bag")
				.Facial("enter_facial")
				.CamAnim("enter_cam"))
			.AddStage(Stage(NoTimeout)
				.PlayerClip("idle")
				.PrimaryPropClip("idle_glass_display")
				.ExtraPropClip(1, "idle_cutter")
				.ExtraPropClip(0, "idle_bag")
				.Facial("idle_facial")
				.CamAnim("idle_cam")
				.LoopsUntilDone())
			.AddStage(Stage(NoTimeout)
				.PlayerClip("cutting_loop")
				.PrimaryPropClip("cutting_loop_glass_display")
				.ExtraPropClip(1, "cutting_loop_cutter")
				.ExtraPropClip(0, "cutting_loop_bag")
				.Facial("cutting_loop_facial")
				.CamAnim("cutting_loop_cam")
				.LoopsUntilDone())
			.AddStage(MakeOverheatStage(1))
			.AddStage(MakeOverheatStage(2))
			.AddStage(MakeOverheatStage(3))
			.AddStage(Stage(10000)
				.PlayerClip("success")
				.ExtraPropClip(1, "success_cutter")
				.ExtraPropClip(0, "success_bag")
				.ExtraPropClip(2, "success_glass_display_cut")
				.ExtraPropClip(3, "success_glass_piece")
				.Facial("success_facial")
				.CamAnim("success_cam"))
			.AddStage(Stage(10000)
				.PlayerClip("exit")
				.PrimaryPropClip("exit_glass_display")
				.ExtraPropClip(1, "exit_cutter")
				.ExtraPropClip(0, "exit_bag")
				.Facial("exit_facial")
				.CamAnim("exit_cam"))
			.AddStage(Stage(10000)
				.PlayerClip("enter_alt")
				.PrimaryPropClip("enter_alt_glass_display")
				.ExtraPropClip(1, "enter_alt_cutter")
				.ExtraPropClip(0, "enter_alt_bag")
				.Facial("enter_alt_facial")
				.CamAnim("enter_alt_cam"))
			.KeepPropsWhenDone()
			.Repeatable()
			.StandOffset(0.0f, -1.0f, 1.0f)
			.InteractRange(0.50f)
			.OnSpawn(&SpawnDisplayCasePersistentProps)
			.OnStageStart(&OnStageStart_DisplayCase)
			.PickNextStage(&GetNextStage_DisplayCase)
			.StageEndsWhen(&StageDone_DisplayCase)
			.OnCleanup(&CustomCleanup_DisplayCase)
			.OnStageTick(&OnStageTick_DisplayCase)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene();
	}

	static Interactable MakeLaptop()
	{
		return Interactable("Use Laptop", Laptop)
			.AnimDict("anim@amb@warehouse@laptop@")
			.AddStage(Stage(6000).PlayerClip("enter"))
			.AddStage(Stage(NoTimeout).PlayerClip("idle_a").LoopsUntilInteract())
			.AddStage(Stage(6000).PlayerClip("exit"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -1.0f, 0.0f)
			.InteractRange(0.50f)
			.Repeatable()
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene();
	}

	static Interactable MakeGuitar()
	{
		return Interactable("Play Guitar", GuitarStand)
			.AddExtraProp(ExtraProp("Held Guitar", Guitar)
				.AttachToPlayer(AttachBone::LeftWrist)
				.SpawnedByHook())
			.AnimDict("amb@world_human_musician@guitar@male@base")
			.AddStage(Stage(NoTimeout)
				.PlayerClip("base")
				.LoopsUntilInteract()
				.PlayerUsesTaskPlayAnim(PlayAnimFlag_Loop))
			.KeepPropsWhenDone()
			.AddEndState(EndState::Primary().Alpha(255).Collision(CollisionState::On).Visibility(VisibilityState::Shown))
			.StandOffset(0.0f, -0.65f, 0.70f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene()
			.OnStageStart(&OnStageStart_Guitar)
			.Repeatable()
			.KeepPlayerWhereTheyStand()
			.PlayerUsesTaskPlayAnim();
	}

	// Fix Breaker. Stage 0 is built like the Angle Grinder container's single stage: the box rides the player's
	// held scene and nothing touches it afterwards. The end state keeps the fusebox's collision ON.
	static Interactable MakeBreaker(const char* label, SpawnPersistentPropsFn spawnFn)
	{
		return Interactable(label, FuseBox)
			.AddExtraProps(MakeBreakerFuseExtras())
			.AnimDict(BreakerAnimDict)
			.AddStages(MakeBreakerStages())
			.KeepPropsWhenDone()
			.AddEndState(EndState::Primary().Alpha(255).Collision(CollisionState::On).Visibility(VisibilityState::Shown))
			.StandOffset(0.0f, -1.0f, 1.0f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene()
			.Repeatable()
			.OnSpawn(spawnFn)
			.OnStageStart(&OnStageStart_Breaker)
			.PickNextStage(&GetNextStage_Breaker)
			.OnCleanup(&CustomCleanup_Breaker)
			.ResolveParticipants(&ResolveParticipants_Breaker)
			.OnIdleTick(&OnIdleTick_Breaker);
	}

	static Interactable MakeStealPainting1()
	{
		return AddPaintingControls(Interactable("Steal Painting (Diamond Casino) 1", PaintingDiamondCasino01a)
			.RandomPrimaryModel({ PaintingDiamondCasino01a, PaintingDiamondCasino01b, PaintingDiamondCasino01c,
								  PaintingDiamondCasino01d, PaintingDiamondCasino01e, PaintingDiamondCasino01f,
								  PaintingDiamondCasino01g, PaintingDiamondCasino01h, PaintingDiamondCasino01i })
			.AnimDict(StealPaintingDict)
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddStages(MakePaintingStages("ver_01", StealPaintingOnWall))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.55f, 0.20f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.SceneOrigin(0.0f, 0.0f, -1.0f)
			.PlayerAlsoPlaysEntityAnim()
			.EquipDuringScene(WEAPON_SWITCHBLADE));
	}

	static Interactable MakeStealPainting2()
	{
		return AddPaintingControls(Interactable("Steal Painting (Diamond Casino) 2", PaintingCase)
			.AnimDict(StealPaintingDict)
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddExtraProp(ExtraProp("Painting", PaintingDiamondCasino01a)
				.RandomExtraModel({ PaintingDiamondCasino01a, PaintingDiamondCasino01b, PaintingDiamondCasino01c,
									PaintingDiamondCasino01d, PaintingDiamondCasino01e, PaintingDiamondCasino01f,
									PaintingDiamondCasino01g, PaintingDiamondCasino01h, PaintingDiamondCasino01i })
				.AttachToPrimaryProp(Vector3(0.0f, 0.5700f, 1.1800f))
				.SpawnsAtPlacement()
				.KeepWhenDone())
			.AddStages(MakePaintingStages("ver_02", StealPaintingInCase))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.55f, 1.20f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.EquipDuringScene(WEAPON_SWITCHBLADE)
			.OnSpawn(&SpawnContainerPersistentProps));
	}

	static Interactable MakeStealPainting3()
	{
		return AddPaintingControls(Interactable("Steal Painting (Cayo Perico) 1", PaintingCayoPerico01a)
			.RandomPrimaryModel({ PaintingCayoPerico01a, PaintingCayoPerico01b, PaintingCayoPerico01c,
								  PaintingCayoPerico01d, PaintingCayoPerico01e, PaintingCayoPerico01f,
								  PaintingCayoPerico01g, PaintingCayoPerico01h })
			.AnimDict(StealPaintingDict)
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddStages(MakePaintingStages("ver_01", StealPaintingOnWall))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.55f, 0.20f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.SceneOrigin(0.0f, 0.0f, -1.0f)
			.PlayerAlsoPlaysEntityAnim()
			.EquipDuringScene(WEAPON_SWITCHBLADE));
	}

	static Interactable MakeStealPainting4()
	{
		return AddPaintingControls(Interactable("Steal Painting (Cayo Perico) 2", PaintingCase)
			.AnimDict(StealPaintingDict)
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddExtraProp(ExtraProp("Painting", PaintingCayoPerico01a)
				.RandomExtraModel({ PaintingCayoPerico01a, PaintingCayoPerico01b, PaintingCayoPerico01c,
									PaintingCayoPerico01d, PaintingCayoPerico01e, PaintingCayoPerico01f,
									PaintingCayoPerico01g, PaintingCayoPerico01h })
				.AttachToPrimaryProp(Vector3(0.0f, 0.5700f, 1.1800f))
				.SpawnsAtPlacement()
				.KeepWhenDone())
			.AddStages(MakePaintingStages("ver_02", StealPaintingInCase))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.55f, 1.20f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.EquipDuringScene(WEAPON_SWITCHBLADE)
			.OnSpawn(&SpawnContainerPersistentProps));
	}

	static Interactable MakeStealPainting5()
	{
		return AddPaintingControls(Interactable("Steal Painting (Bottom Dollar Bounties) 1", PaintingBottomDollar01a)
			.RandomPrimaryModel({ PaintingBottomDollar01a, PaintingBottomDollar01b, PaintingBottomDollar01c,
								  PaintingBottomDollar01d })
			.AnimDict(StealPaintingDict)
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddStages(MakePaintingStages("ver_01", StealPaintingOnWall))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.55f, 0.20f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.SceneOrigin(0.0f, 0.0f, -1.0f)
			.PlayerAlsoPlaysEntityAnim()
			.EquipDuringScene(WEAPON_SWITCHBLADE));
	}

	static Interactable MakeStealPainting6()
	{
		return AddPaintingControls(Interactable("Steal Painting (Bottom Dollar Bounties) 2", PaintingCase)
			.AnimDict(StealPaintingDict)
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddExtraProp(ExtraProp("Painting", PaintingBottomDollar01a)
				.RandomExtraModel({ PaintingBottomDollar01a, PaintingBottomDollar01b, PaintingBottomDollar01c,
									PaintingBottomDollar01d })
				.AttachToPrimaryProp(Vector3(0.0f, 0.5700f, 1.1800f))
				.SpawnsAtPlacement()
				.KeepWhenDone())
			.AddStages(MakePaintingStages("ver_02", StealPaintingInCase))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.55f, 1.20f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.EquipDuringScene(WEAPON_SWITCHBLADE)
			.OnSpawn(&SpawnContainerPersistentProps));
	}

	static Interactable MakeGrabFromTrolley(const char* label, Hash trolleyModel, Hash itemModel)
	{
		const TrolleyItem* item = FindTrolleyItem(itemModel);
		const Vector3 handOffset = item ? item->HandOffset : Vector3();
		const Vector3 handRotation = item ? item->HandRotation : Vector3();

		return Interactable(label, trolleyModel)
			.AnimDict("anim@heists@ornate_bank@grab_cash")
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddExtraProp(ExtraProp("Grabbed Item", itemModel)
				.AttachToPlayer(AttachBone::LeftWrist)
				.StartsHidden())
			.AddStage(Stage(6000)
				.ExtraPropClip(LtSlotBag, "bag_intro")
				.PlayerClip("intro"))
			.AddStage(Stage(90000)
				.PrimaryPropClip("cart_cash_dissapear")
				.ExtraPropClip(LtSlotBag, "bag_grab")
				.PlayerClip("grab"))
			.AddStage(Stage(6000)
				.ExtraPropClip(LtSlotBag, "bag_exit")
				.PlayerClip("exit"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, 0.85f, 0.65f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene()
			.OnStageStart(&OnStageStart_Trolley)
			.OnStageTick(&OnStageTick_Trolley)
			.HintFor(&GetHint_Trolley);
	}

	static Interactable MakeSmashOpenJewelCabinet()
	{
		return Interactable("Smash Open Jewel Cabinet", JewelCabinet)
			.AnimDict("anim@scripted@kortz@ig10_meth_smash_glass@male@")
			.AddExtraProp(ExtraProp("Extra Glass", JewelCabGlass).SpawnedByHook().KeepWhenDone())
			.AddExtraProp(ExtraProp("Glass", JewelCabStart1).SpawnedByHook())
			.AddExtraProp(ExtraProp("Smashed Glass", JewelCabEnd1).StartsHidden().SpawnedByHook().KeepWhenDone())
			.AddExtraProp(ExtraProp("Root", JewelCabRoot1).StartsHidden().SpawnedByHook())
			.AddExtraProp(ExtraProp("Root B", JewelCabRootB1).StartsHidden().SpawnedByHook())
			.AddStage(Stage(30000)
				.PlayerClip("smash_case_a")
				.Facial("smash_case_a_facial")
				.CamAnim("smash_case_a_cam"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.80f, 0.55f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.SceneOrigin(0.0f, 0.0f, -0.6f)
			.OnSpawn(&SpawnJewelCabinetGroup)
			.OnStageTick(&OnStageTick_JewelCabinet)
			.OnCleanup(&CustomCleanup_JewelCabinet);
	}

	static Interactable MakeVendingMachine1()
	{
		return Interactable("Drink Ecola Can", VendingMachineEcola)
			.AnimDict("mini@sprunk")
			.AddStage(Stage(60000)
				.PlayerClip("plyr_buy_drink_pt1"))
			.AddExtraProp(ExtraProp("Soda Can", SodaCanEcola)
				.AttachToPlayer(AttachBone::RightWrist))
			.AddEndState(EndState::Extra(0).Collision(CollisionState::On))
			.AddStage(Stage(60000)
				.PlayerClip("plyr_buy_drink_pt2"))
			.AddStage(Stage(60000)
				.PlayerClip("plyr_buy_drink_pt3")
				.DetachExtraProp(0))
			.StandOffset(0.0f, -0.85f, 0.15f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.SceneOrigin(0.0f, -1.0f, 0.01f)
			.KeepPropsWhenDone()
			.Repeatable();
	}

	static Interactable MakeVendingMachine2()
	{
		return Interactable("Drink Sprunk Can", VendingMachineSprunk)
			.AnimDict("mini@sprunk")
			.AddStage(Stage(60000)
				.PlayerClip("plyr_buy_drink_pt1"))
			.AddExtraProp(ExtraProp("Soda Can", SodaCanSprunk)
				.AttachToPlayer(AttachBone::RightWrist))
			.AddStage(Stage(60000)
				.PlayerClip("plyr_buy_drink_pt2"))
			.AddStage(Stage(60000)
				.PlayerClip("plyr_buy_drink_pt3")
				.DetachExtraProp(0))
			.StandOffset(0.0f, -0.85f, 0.15f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.SceneOrigin(0.0f, -1.0f, 0.01f)
			.KeepPropsWhenDone()
			.Repeatable();
	}

	static Interactable MakeVendingMachine3()
	{
		return Interactable("Drink Junk Can", VendingMachineJunk)
			.AnimDict("mini@sprunk")
			.AddStage(Stage(60000)
				.PlayerClip("plyr_buy_drink_pt1"))
			.AddExtraProp(ExtraProp("Soda Can", SodaCanJunk)
				.AttachToPlayer(AttachBone::RightWrist))
			.AddStage(Stage(60000)
				.PlayerClip("plyr_buy_drink_pt2"))
			.AddStage(Stage(60000)
				.PlayerClip("plyr_buy_drink_pt3")
				.DetachExtraProp(0))
			.AddEndState(EndState::Extra(0).Collision(CollisionState::On))
			.StandOffset(0.0f, -0.85f, 1.0f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.SceneOrigin(0.0f, -1.0f, 1.0f)
			.KeepPropsWhenDone()
			.Repeatable();
	}

	static Interactable MakeFillDogBowl()
	{
		return Interactable("Fill Dog Bowl", DogBowlEmpty)
			.AnimDict("anim@scripted@tycoon@bt1@ig5_dog_food_v2@male@")
			.AddExtraProp(ExtraProp("Full Dog Bowl", DogBowlFull)
				.AttachToPrimaryProp()
				.KeepWhenDone())
			.AddExtraProp(ExtraProp("Food Can", DogFoodCan)
				.AttachToPlayer(AttachBone::RightWrist)
				.KeepWhenDone())
			.AddExtraProp(ExtraProp("Food Can", DogFoodCanEmpty)
				.AttachToPlayer(AttachBone::RightWrist)
				.KeepWhenDone())
			.AddStage(Stage(60000)
				.PlayerClip("dog_food_male_player")
				.Facial("dog_food_male_player_facial")
				.ExtraPropClip(1, "dog_food_male_foodcan")
				.ExtraPropClip(0, "dog_food_male_full_bowl")
				.PrimaryPropClip("dog_food_male_empty_bowl")
				.ExtraPropClip(2, "dog_food_male_foodcan_empty"))
			.StandOffset(0.0f, 0.85f, 1.0f)
			.InteractRange(0.50f)
			.KeepPropsWhenDone()
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene();
	}

	static Interactable MakeDigUpSand1()
	{
		return Interactable("Dig Up Sand 1", Sand1a)
			.AnimDict("anim@scripted@player@freemode@cash_dig@heeled@")
			.AddExtraProp(ExtraProp("Dug Sand", Sand1b)
				.AttachToPrimaryProp()
				.KeepWhenDone())
			.AddExtraProp(ExtraProp("Ammobox", SandAmmoBox)
				.AttachToPrimaryProp()
				.KeepWhenDone())
			.AddExtraProp(ExtraProp("Cash Bag", SandCashBag)
				.AttachToPrimaryProp())
			.AddExtraProp(ExtraProp("Cash Bag", SandCashBag)
				.AttachToPrimaryProp())
			.AddExtraProp(ExtraProp("Cash Bag", SandCashBag)
				.AttachToPrimaryProp())
			.AddStage(Stage(60000)
				.PlayerClip("action")
				.Facial("action_facial")
				.CamAnim("action_cam")
				.PrimaryPropClip("action_sand_pile")
				.ExtraPropClip(0, "action_sand_dug")
				.ExtraPropClip(1, "action_ammo_box")
				.ExtraPropClip(2, "action_cash_bag_01")
				.ExtraPropClip(3, "action_cash_bag_02")
				.ExtraPropClip(4, "action_cash_bag_03"))
			.AddEndState(EndState::Primary().Alpha(0).Collision(CollisionState::Off))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, 0.0f, 1.10f)
			.InteractRange(1.30f)
			.SlideToMark(8.0f, -1.0f);
	}

	static Interactable MakeDigUpSand2()
	{
		return Interactable("Dig Up Sand 2", Sand2a)
			.AnimDict("anim@scripted@player@freemode@cash_dig@heeled@")
			.AddExtraProp(ExtraProp("Dug Sand", Sand2b)
				.AttachToPrimaryProp(Vector3(0.0f, 0.0f, 0.0f))
				.KeepWhenDone())
			.AddExtraProp(ExtraProp("Ammobox", SandAmmoBox)
				.AttachToPrimaryProp()
				.KeepWhenDone())
			.AddExtraProp(ExtraProp("Cash Bag", SandCashBag)
				.AttachToPrimaryProp())
			.AddExtraProp(ExtraProp("Cash Bag", SandCashBag)
				.AttachToPrimaryProp())
			.AddExtraProp(ExtraProp("Cash Bag", SandCashBag)
				.AttachToPrimaryProp())
			.AddStage(Stage(60000)
				.PlayerClip("action")
				.Facial("action_facial")
				.CamAnim("action_cam")
				.PrimaryPropClip("action_sand_pile")
				.ExtraPropClip(0, "action_sand_dug")
				.ExtraPropClip(1, "action_ammo_box")
				.ExtraPropClip(2, "action_cash_bag_01")
				.ExtraPropClip(3, "action_cash_bag_02")
				.ExtraPropClip(4, "action_cash_bag_03"))
			.AddEndState(EndState::Primary().Alpha(0).Collision(CollisionState::Off))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, 0.0f, 1.10f)
			.InteractRange(1.30f)
			.SlideToMark(8.0f, -1.0f);
	}

	static Interactable MakeTreasureChest1()
	{
		return Interactable("Open Treasure Chest Land", TreasureChest)
			.AnimDict("anim@scripted@heist@ig20_chest_land@male@")
			.AddExtraProp(ExtraProp("Coinpile", TreasureChestCoinpile)
				.AttachToPrimaryProp())
			.AddExtraProp(ExtraProp("Coin", TreasureChestCoin)
				.AttachToPlayer(AttachBone::RightWrist))
			.AddStage(Stage(60000)
				.PrimaryPropClip("action_chest")
				.PlayerClip("action_male")
				.ExtraPropClip(0, "action_coinpile")
				.ExtraPropClip(1, "action_coin")
				.Facial("action_male_facial")
				.CamAnim("action_cam"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.85f, 1.10f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f);
	}

	static Interactable MakeTreasureChest2()
	{
		return Interactable("Open Treasure Chest Underwater", TreasureChest)
			.AnimDict("anim@scripted@heist@ig21_chest_underwater@male@")
			.AddExtraProp(ExtraProp("Coinpile", TreasureChestCoinpile)
				.AttachToPrimaryProp())
			.AddExtraProp(ExtraProp("Coin", TreasureChestCoin)
				.AttachToPlayer(AttachBone::RightWrist))
			.AddStage(Stage(60000)
				.PrimaryPropClip("action_chest")
				.PlayerClip("action_male")
				.ExtraPropClip(0, "action_goldpile")
				.ExtraPropClip(1, "action_goldcoin")
				.Facial("action_male_facial")
				.CamAnim("action_cam"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.85f, 1.15f)
			.InteractRange(1.00f)
			.SlideToMark(8.0f, -1.0f);
	}

	static Interactable MakeCrackSafe()
	{
		return Interactable("Crack Safe", SafeProp)
			.AnimDict("mini@safe_cracking")
			.AddStage(Stage(6000).PlayerClip("step_into"))
			.AddStage(Stage(NoTimeout).PlayerClip("idle_base").LoopsUntilDone())
			.AddStage(Stage(NoTimeout).PlayerClip("dial_turn_clock_normal").LoopsUntilDone())
			.AddStage(Stage(NoTimeout).PlayerClip("dial_turn_anti_normal").LoopsUntilDone())
			.AddStage(Stage(6000).PlayerClip("dial_turn_succeed_1"))
			.AddStage(Stage(6000).PlayerClip("dial_turn_fail_1"))
			.AddStage(Stage(10000).PlayerClip("door_open_succeed_stand").PrimaryPropClip("door_open_succeed_stand_safe"))
			.AddStage(Stage(6000).PlayerClip("step_out"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.90f, 0.20f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene()
			.Repeatable()
			.OnStageStart(&OnStageStart_Safe)
			.OnStageTick(&OnStageTick_Safe)
			.StageEndsWhen(&StageDone_Safe)
			.PickNextStage(&GetNextStage_Safe)
			.ResolveParticipants(&ResolveParticipants_Safe)
			.OnCleanup(&CustomCleanup_Safe);
	}

	static Interactable MakeCrackSafe2()
	{
		return Interactable("Crack Safe 2", SafePropBlack)
			.AnimDict("mini@safe_cracking")
			.AddStage(Stage(6000).PlayerClip("step_into"))
			.AddStage(Stage(NoTimeout).PlayerClip("idle_base").LoopsUntilDone())
			.AddStage(Stage(NoTimeout).PlayerClip("dial_turn_clock_normal").LoopsUntilDone())
			.AddStage(Stage(NoTimeout).PlayerClip("dial_turn_anti_normal").LoopsUntilDone())
			.AddStage(Stage(6000).PlayerClip("dial_turn_succeed_1"))
			.AddStage(Stage(6000).PlayerClip("dial_turn_fail_1"))
			.AddStage(Stage(10000).PlayerClip("door_open_succeed_stand").PrimaryPropClip("door_open_succeed_stand_safe"))
			.AddStage(Stage(6000).PlayerClip("step_out"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.90f, 0.20f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene()
			.Repeatable()
			.OnStageStart(&OnStageStart_Safe)
			.OnStageTick(&OnStageTick_Safe)
			.StageEndsWhen(&StageDone_Safe)
			.PickNextStage(&GetNextStage_Safe)
			.ResolveParticipants(&ResolveParticipants_Safe)
			.OnCleanup(&CustomCleanup_Safe);
	}

	static Interactable MakeCrackSafe3()
	{
		return Interactable("Crack Safe 3", SafePropGold)
			.AnimDict("mini@safe_cracking")
			.AddStage(Stage(6000).PlayerClip("step_into"))
			.AddStage(Stage(NoTimeout).PlayerClip("idle_base").LoopsUntilDone())
			.AddStage(Stage(NoTimeout).PlayerClip("dial_turn_clock_normal").LoopsUntilDone())
			.AddStage(Stage(NoTimeout).PlayerClip("dial_turn_anti_normal").LoopsUntilDone())
			.AddStage(Stage(6000).PlayerClip("dial_turn_succeed_1"))
			.AddStage(Stage(6000).PlayerClip("dial_turn_fail_1"))
			.AddStage(Stage(10000).PlayerClip("door_open_succeed_stand").PrimaryPropClip("door_open_succeed_stand_safe"))
			.AddStage(Stage(6000).PlayerClip("step_out"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.90f, 0.20f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene()
			.Repeatable()
			.OnStageStart(&OnStageStart_Safe)
			.OnStageTick(&OnStageTick_Safe)
			.StageEndsWhen(&StageDone_Safe)
			.PickNextStage(&GetNextStage_Safe)
			.ResolveParticipants(&ResolveParticipants_Safe)
			.OnCleanup(&CustomCleanup_Safe);
	}

	static Interactable MakeCrackHeistSafe1()
	{
		return Interactable("Crack Safe (Cayo Perico)", HeistSafeCayoPerico)
			.AnimDict("anim@scripted@heist@ig15_safe_crack@male@")
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddExtraProp(ExtraProp("Cash Bond", HeistCashBond).SpawnedByHook())
			.AddExtraProp(ExtraProp("File Cylinder", HeistFileCylinder).SpawnedByHook())
			.AddStage(MakeHeistSafeStage("enter", 8000, false))
			.AddStage(MakeHeistSafeStage("idle", NoTimeout, true))
			.AddStage(MakeHeistSafeStage("input_safe_code_right", NoTimeout, true))
			.AddStage(MakeHeistSafeStage("input_safe_code_left", NoTimeout, true))
			.AddStage(MakeHeistSafeStage("success_with_stack_bonds", 20000, false)
				.ExtraPropClip(HeistSlotBond, "success_with_stack_bonds_cash_bond"))
			.AddStage(MakeHeistSafeStage("success_with_metal_cylinder", 20000, false)
				.ExtraPropClip(HeistSlotCylinder, "success_with_metal_cylinder_file_cylinder"))
			.AddStage(MakeHeistSafeStage("fail", 10000, false))
			.AddStage(MakeHeistSafeStage("door_open", 20000, false))
			.AddStage(MakeHeistSafeStage("exit", 8000, false))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.90f, 1.0f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene()
			.Repeatable()
			.OnStageStart(&OnStageStart_HeistSafe)
			.OnStageTick(&OnStageTick_HeistSafe)
			.StageEndsWhen(&StageDone_Safe)
			.PickNextStage(&GetNextStage_HeistSafe)
			.ResolveParticipants(&ResolveParticipants_HeistSafe)
			.OnCleanup(&CustomCleanup_Safe);
	}

	static Interactable MakeCrackHeistSafe2()
	{
		return Interactable("Crack Safe (Drug Wars)", HeistSafeDrugWars)
			.AnimDict("anim@scripted@heist@ig15_safe_crack@male@")
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddExtraProp(ExtraProp("Cash Bond", HeistCashBond).SpawnedByHook())
			.AddExtraProp(ExtraProp("File Cylinder", HeistFileCylinder).SpawnedByHook())
			.AddStage(MakeHeistSafeStage("enter", 8000, false))
			.AddStage(MakeHeistSafeStage("idle", NoTimeout, true))
			.AddStage(MakeHeistSafeStage("input_safe_code_right", NoTimeout, true))
			.AddStage(MakeHeistSafeStage("input_safe_code_left", NoTimeout, true))
			.AddStage(MakeHeistSafeStage("success_with_stack_bonds", 20000, false)
				.ExtraPropClip(HeistSlotBond, "success_with_stack_bonds_cash_bond"))
			.AddStage(MakeHeistSafeStage("success_with_metal_cylinder", 20000, false)
				.ExtraPropClip(HeistSlotCylinder, "success_with_metal_cylinder_file_cylinder"))
			.AddStage(MakeHeistSafeStage("fail", 10000, false))
			.AddStage(MakeHeistSafeStage("door_open", 20000, false))
			.AddStage(MakeHeistSafeStage("exit", 8000, false))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.90f, 1.0f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene()
			.Repeatable()
			.OnStageStart(&OnStageStart_HeistSafe)
			.OnStageTick(&OnStageTick_HeistSafe)
			.StageEndsWhen(&StageDone_Safe)
			.PickNextStage(&GetNextStage_HeistSafe)
			.ResolveParticipants(&ResolveParticipants_HeistSafe)
			.OnCleanup(&CustomCleanup_Safe);
	}

	static Interactable MakeLockboxPattern1()
	{
		return Interactable("Break Into Lockbox (Pattern 1)", SecCabinet1a)
			.RandomPrimaryModel({ SecCabinet1a, SecCabinet1b, SecCabinet1c })
			.AnimDict(LockboxDicts[0])
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddExtraProp(ExtraProp("Vault Drill", LockboxDrill).AttachToPlayer(AttachBone::RightWrist))
			.AddExtraProp(ExtraProp("Money Bag", LockboxMoneyBag).SpawnedByHook())
			.AddExtraProp(ExtraProp("Keycard", LockboxKeycard).SpawnedByHook())
			.AddStage(MakeLockboxStage("enter", 10000, false)
				.CamAnim("enter_cam"))
			.AddStage(MakeLockboxStage("idle", NoTimeout, true)
				.CamAnim("idle_cam"))
			.AddStage(MakeLockboxStage("action", NoTimeout, true)
				.CamAnim("action_cam"))
			.AddStage(MakeLockboxStage("trans_to_idle", 10000, false)
				.CamAnim("trans_to_idle_cam"))
			.AddStage(MakeLockboxStage("reward", 20000, false)
				.ExtraPropClip(LbSlotMoneyBag, "reward_ch_prop_ch_moneybag_01a")
				.CamAnim("reward_cam"))
			.AddStage(MakeLockboxStage("reward_keycard", 20000, false)
				.ExtraPropClip(LbSlotKeycard, "reward_keycard_prop_m32_cbkeycard_01")
				.Facial("reward_keycard_facial")
				.CamAnim("reward_cam"))
			.AddStage(MakeLockboxStage("no_reward", 20000, false)
				.CamAnim("no_reward_cam"))
			.AddStage(MakeLockboxStage("exit", 10000, false)
				.CamAnim("exit_cam"))
			.KeepPropsWhenDone()
			.Repeatable()
			.StandOffset(0.0f, -0.45f, 1.05f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene()
			.OnSpawn(&SpawnLockboxPersistentProps)
			.OnStageStart(&OnStageStart_Lockbox)
			.OnStageTick(&OnStageTick_Lockbox)
			.StageEndsWhen(&StageDone_Lockbox)
			.PickNextStage(&GetNextStage_Lockbox)
			.OnCleanup(&CustomCleanup_Lockbox)
			.HintFor(&GetHint_Lockbox);
	}

	static Interactable MakeTakeMoneyFromLaundry()
	{
		return Interactable("Take Money From Laundry Machine", LaundryDryer)
			.AnimDict(LaundryDict)
			.AddExtraProp(ExtraProp("Duffel Bag", BagFallback).MatchWornBag().AttachToPlayer())
			.AddExtraProp(ExtraProp("Dryer Money", LaundryDryerMoney)
				.AttachToPrimaryProp(Vector3(0.0f, -0.2200f, 0.7000f))
				.SpawnsAtPlacement()
				.DeleteWhenDone())
			.AddStage(MakeLaundryStage(6000, "enter"))
			.AddStage(MakeLaundryStage(90000, "grab"))
			.AddStage(MakeLaundryStage(6000, "exit"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -1.20f, 1.0f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.20f)
			.UnarmedDuringScene()
			.OnSpawn(&SpawnContainerPersistentProps)
			.OnStageTick(&OnStageTick_GrabSpeed)
			.HintFor(&GetHint_Laundry);
	}

	static Interactable MakeRobCashRegister()
	{
		return Interactable("Rob Cash Register", CashRegister)
			.AnimDict("oddjobs@shop_robbery@rob_till")
			.AddStage(Stage(6000)
				.PlayerClip("enter")
				.PrimaryPropClip("till_start_loop_till", "mp_am_hold_up"))
			.AddStage(Stage(60000)
				.PlayerClip("loop")
				.PrimaryPropClip("till_end_loop_till", "mp_am_hold_up"))
			.AddStage(Stage(6000).PlayerClip("exit"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.60f, 0.0f)
			.InteractRange(0.40f)
			.SlideToMark(8.0f, -0.70f)
			.PrimaryPropIgnoresSceneOrigin()
			.SceneOrigin(0.0f, -0.60f, -0.10f)
			.UnarmedDuringScene()
			.OnStageStart(&OnStageStart_RobTill);
	}

	static Interactable MakeHackRadar()
	{
		return Interactable("Hack Radar", MilitaryRadar)
			.AnimDict("anim@scripted@cayo_v2@ig1_hack_radar@male@")
			.AddStage(Stage(6000).PlayerClip("enter_open").PrimaryPropClip("enter_open_radar"))
			.AddStage(Stage(NoTimeout).PlayerClip("hack_loop").PrimaryPropClip("hack_loop_radar").LoopsUntilDone())
			.AddStage(Stage(6000).PlayerClip("hack_exit").PrimaryPropClip("hack_exit_radar"))
			.KeepPropsWhenDone()
			.StandOffset(1.20f, -0.25f, 1.25f)
			.InteractRange(0.50f)
			.SlideToMark(8.0f, -1.0f)
			.UnarmedDuringScene()
			.OnStageStart(&OnStageStart_ElectricBox)
			.OnStageTick(&OnStageTick_ElectricBox)
			.StageEndsWhen(&StageDone_ElectricBox);
	}

	static Interactable MakeClimbOutofCrate1()
	{
		return Interactable("Climb Out of Crate 1", BigCrate)
			.AnimDict("anim@scripted@cbr6@ig1_climb_out_box@male@")
			.AddStage(Stage(1).PlayerClip("action"))
			.AddStage(Stage(NoTimeout).PlayerClip("cower_loop", "mp_am_hold_up").LoopsUntilDone())
			.AddStage(Stage(90000).PlayerClip("action")
				.PrimaryPropClip("action_crate")
				.CamAnim("action_cam")
				.Facial("action_facial"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.60f, 1.25f)
			.InteractRange(0.50f)
			.UnarmedDuringScene()
			.OnStageStart(&OnStageStart_ElectricBox)
			.OnStageTick(&OnStageTick_ClimbOutofCrate)
			.StageEndsWhen(&StageDone_ElectricBox);
	}

	static Interactable MakeClimbOutofCrate2()
	{
		return Interactable("Climb Out of Crate 2", BigCrateCluckinBell)
			.AnimDict("anim@scripted@cbr6@ig1_climb_out_box@male@")
			.AddStage(Stage(1).PlayerClip("action"))
			.AddStage(Stage(NoTimeout).PlayerClip("cower_loop", "mp_am_hold_up").LoopsUntilDone())
			.AddStage(Stage(90000).PlayerClip("action")
				.PrimaryPropClip("action_crate")
				.CamAnim("action_cam")
				.Facial("action_facial"))
			.KeepPropsWhenDone()
			.StandOffset(0.0f, -0.60f, 1.25f)
			.InteractRange(0.50f)
			.UnarmedDuringScene()
			.OnStageStart(&OnStageStart_ElectricBox)
			.OnStageTick(&OnStageTick_ClimbOutofCrate)
			.StageEndsWhen(&StageDone_ElectricBox);
	}



	std::vector<InteractableDefinition> vInteractables =
	{
		MakeGrabStack("Grab Cash",       CashStack,      GrabCashDict, "grab_cash"),
		MakeGrabStack("Grab Weed",       WeedStack,      GrabCashDict, "grab_cash"),
		MakeGrabStack("Grab Gold",       GoldStack,      GrabGoldDict, "grab_gold"),
		MakeGrabStack("Grab Cocaine",    CokeStack,      GrabCashDict, "grab_cash"),
		MakeGrabStack("Grab Books",      BookStack,      GrabGoldDict, "grab_gold"),
		MakeGrabStack("Grab Servers",    ServerStack,    GrabGoldDict, "grab_gold"),
		MakeGrabStack("Grab Hard Drives", HarddriveStack, GrabGoldDict, "grab_gold"),

		MakeOpenContainer("Open Container",          ContainerClosed,     ContainerOpened,     "anim@scripted@freemode@ig1_open_container@no_tools@male@"),
		MakeAngleGrinderContainer(),
		MakeOpenContainer("Open Container (Keypad)", Container_MW_Closed, Container_MW_Opened, "anim@scripted@freemode@ig1_open_container@male@"),

		MakeElectricBox("Use Electric Box 1", ElectricBox1),
		MakeElectricBox("Use Electric Box 2", ElectricBox2),

		MakeLever("Flip Lever 1", Lever1,  0.0f),
		MakeLever("Flip Lever 2", Lever2,  0.0f),
		MakeLever("Flip Lever 3", Lever3, -0.15f),
		MakeLever5(),

		MakePowerBox("Flip Lever 4", PowerBox),

		MakeDisplayCase(),
		MakeLaptop(),
		MakeGuitar(),

		MakeBreaker("Fix Breaker (Pre-Opened)", &SpawnBreaker_PreOpened),
		MakeBreaker("Fix Breaker",  &SpawnBreaker_AllBlown),

		MakeGrabClipboard("Grab Clipboard", ClipboardSchedule),

		MakePullHardDrive1(),
		MakePullHardDrive2(),

		MakeStealPainting1(),
		MakeStealPainting2(),
		MakeStealPainting3(),
		MakeStealPainting4(),
		MakeStealPainting5(),
		MakeStealPainting6(),

		MakeGrabFromTrolley("Grab Diamonds From Trolley",              TrolleyDiamond,           ItemDiamonds),
		MakeGrabFromTrolley("Grab Cash From Trolley",                  TrolleyCash,              ItemCash),
		MakeGrabFromTrolley("Grab Cash From Trolley (Diamond Casino)", TrolleyCashDiamondCasino, ItemCash),
		MakeGrabFromTrolley("Grab Gold From Trolley",				TrolleyGold,              ItemGold),
		MakeGrabFromTrolley("Grab Gold From Trolley (Diamond Casino)", TrolleyGoldDiamondCasino, ItemGold),

		MakeSmashOpenJewelCabinet(),

		MakeVendingMachine1(),
		MakeVendingMachine2(),
		MakeVendingMachine3(),

		MakeFillDogBowl(),

		MakeDigUpSand1(),
		MakeDigUpSand2(),

		MakeTreasureChest1(),
		MakeTreasureChest2(),

		MakeCrackSafe(),
		MakeCrackSafe2(),
		MakeCrackSafe3(),
		MakeCrackHeistSafe1(),
		MakeCrackHeistSafe2(),

		MakeLockboxPattern1(),

		MakeTakeMoneyFromLaundry(),

		MakeRobCashRegister(),

		MakeHackRadar(),

		MakeClimbOutofCrate1(),
		MakeClimbOutofCrate2(),
	};

	std::vector<InteractableInstance> vActiveInteractables;

	// ========================================================================
	//  6. ENGINE
	// ========================================================================
	SpoonerEntity SpawnInteractable(const InteractableDefinition& def)
	{
		Hash modelToSpawn = def.PropModel;
		if (!def.PropModelVariants.empty())
		{
			int idx = rand() % (int)def.PropModelVariants.size();
			modelToSpawn = def.PropModelVariants[idx];
		}

		SpoonerEntity ent = EntityManagement::AddProp(modelToSpawn, def.Label);
		ApplyPlayerInteriorRoom(ent);
		if (!ent.handle.Exists())
			return SpoonerEntity();

		InteractableInstance inst;
		inst.Ent = ent;
		inst.Def = &def;
		inst.AnchorPos = ent.handle.GetPosition();
		inst.AnchorRot = ent.handle.GetRotation();
		inst.ExtraRuntime.resize(def.ExtraProps.size());

		if (def.SpawnPersistentProps != nullptr)
		{
			def.SpawnPersistentProps(inst);
		}

		vActiveInteractables.push_back(inst);
		return ent;
	}

	static bool IsStageFinished(const InteractableInstance& inst, const InteractableStage& stage)
	{
		DWORD elapsed = GET_GAME_TIMER() - inst.ActivationTime;
		bool timedOut = stage.MaxDurationMs > 0 && elapsed >= (DWORD)stage.MaxDurationMs;

		if (inst.Def->PlayerAnim == PlayerAnimMethod::TaskPlayAnim)
		{
			if (timedOut)
				return true;
			if (elapsed < 500)
				return false;

			for (auto& p : stage.Participants)
			{
				if (p.Target == AnimTarget::Player)
					return !IS_ENTITY_PLAYING_ANIM(PLAYER_PED_ID(), ParticipantDict(inst, p), p.ClipName.c_str(), 3);
			}
			return true;
		}

		bool sceneFinished = (inst.SyncedScene == -1) || GET_SYNCHRONIZED_SCENE_PHASE(inst.SyncedScene) >= 0.99f;
		return sceneFinished || timedOut;
	}

	static void StartStage(InteractableInstance& inst, size_t stageIndex)
	{
		if (inst.Def->OnStageStart)
			inst.Def->OnStageStart(inst, stageIndex);

		const InteractableStage& stage = inst.Def->Stages[stageIndex];

		for (int extraIndex : stage.DetachExtraProps)
		{
			if (extraIndex < 0 ||
				static_cast<size_t>(extraIndex) >= inst.ExtraEnts.size())
				continue;

			SpoonerEntity& extraEnt = inst.ExtraEnts[extraIndex];

			if (!extraEnt.handle.Exists())
				continue;

			ENTITY::DETACH_ENTITY(extraEnt.handle.Handle(), true, true);

			if (EntityManagement::GetEntityIndexInDb(extraEnt.handle) < 0)
			{
				EntityManagement::AddEntityToDb(extraEnt, true);
			}
		}

		std::vector<SceneParticipant> participants = stage.Participants;
		if (inst.Def->ResolveParticipants)
			inst.Def->ResolveParticipants(inst, stageIndex, participants);

		GTAped myPed = PLAYER_PED_ID();

		if (inst.Def->RepositionPlayer && inst.Def->Approach == ApproachMethod::Teleport)
		{
			Vector3 standPos = GetInteractPosition(inst);
			myPed.SetPosition(standPos);
			myPed.SetHeading(inst.AnchorRot.z + inst.Def->PlayerHeadingOffset);
		}

		const bool playerUsesTaskPlayAnim = inst.Def->PlayerAnim == PlayerAnimMethod::TaskPlayAnim;
		const bool stageHasProps = std::any_of(participants.begin(), participants.end(),
			[](const SceneParticipant& p) { return p.Target != AnimTarget::Player; });
		const bool needsScene = !playerUsesTaskPlayAnim || stageHasProps;

		const bool propsGetOwnScene = stageHasProps && !playerUsesTaskPlayAnim && !stage.PauseOnEnd;

		inst.ActivationTime = GET_GAME_TIMER();
		inst.SyncedScene = -1;

		int playerScene = -1;
		int propScene = -1;
		int primaryScene = -1;

		if (needsScene)
		{
			const bool firstSceneHolds = playerUsesTaskPlayAnim ? stage.PauseOnEnd : true;
			playerScene = CreateScene(inst, stage, firstSceneHolds);
			propScene = playerScene;

			if (playerScene != -1 && propsGetOwnScene)
				propScene = CreateScene(inst, stage, false);

			primaryScene = propScene;
			if (playerScene != -1 && inst.Def->PrimaryPropKeepsOwnOrigin)
				primaryScene = CreatePrimaryScene(inst, stage);

			inst.SyncedScene = playerScene;

			if (playerScene == -1 || propScene == -1 || primaryScene == -1)
			{
				Game::Print::PrintBottomCentre("~r~Error:~s~ Failed to create synced scene.");
				return;
			}
		}

		if (stage.LoopUntilInteract)
		{
			Game::CustomHelpText::ShowTimedText(oss_ << "Press ~INPUT_CONTEXT~ again to stop.", 4000);
			SET_AUDIO_FLAG("IsDirectorModeActive", true);
		}

		if (!stage.FacialClip.empty())
		{
			PED::PLAY_FACIAL_ANIM(myPed.Handle(), stage.FacialClip.c_str(), CurrentAnimDict(inst));
		}

		PlayStageCam(inst, stage);

		for (auto& p : participants)
		{
			if (p.Target == AnimTarget::Player)
			{
				myPed.SetCanRagdoll(false);
				SET_PED_RAGDOLL_ON_COLLISION(myPed.Handle(), false);
				inst.bRagdollDisabled = true;

				if (playerUsesTaskPlayAnim)
				{
					TASK_PLAY_ANIM(
						myPed.Handle(),
						ParticipantDict(inst, p), p.ClipName.c_str(),
						stage.BlendIn, stage.BlendOut,
						stage.PlayAnim.DurationMs, stage.PlayAnim.Flag, stage.PlayAnim.PlaybackRate,
						stage.PlayAnim.LockPos, stage.PlayAnim.LockPos, stage.PlayAnim.LockPos
					);
				}
				else
				{
					TASK::TASK_SYNCHRONIZED_SCENE(
						myPed.Handle(), playerScene,
						ParticipantDict(inst, p), p.ClipName.c_str(),
						stage.BlendIn, stage.BlendOut,
						stage.Flags, stage.RagdollBlockingFlags, stage.MoverBlendDelta, stage.IkFlags
					);

					if (inst.Def->PlayerAlsoPlaysEntityAnim)
					{
						ENTITY::PLAY_SYNCHRONIZED_ENTITY_ANIM(
							myPed.Handle(), playerScene,
							p.ClipName.c_str(), ParticipantDict(inst, p),
							stage.BlendIn, stage.BlendOut, stage.PropFlags, stage.PlaybackRate
						);
					}
				}
			}
			else if (p.Target == AnimTarget::PlayerWeapon)
			{
				PlayWeaponParticipant(inst, p, propScene, stage);
			}
			else
			{
				PlayPropParticipant(inst, p, (p.Target == AnimTarget::PrimaryProp) ? primaryScene : propScene, stage);
			}
		}
	}

	static const char* FirstPlayerClip(const InteractableDefinition& def)
	{
		for (auto& st : def.Stages)
			for (auto& p : st.Participants)
				if (p.Target == AnimTarget::Player)
					return p.ClipName.c_str();
		return nullptr;
	}

	static void GetApproachTarget(const InteractableInstance& inst, Vector3& outPos, float& outHeading)
	{
		outPos = GetInteractPosition(inst);
		outHeading = inst.AnchorRot.z + inst.Def->PlayerHeadingOffset;

		if (inst.Def->Approach == ApproachMethod::SlideToClipStart)
		{
			const char* clip = FirstPlayerClip(*inst.Def);
			if (clip)
			{
				const char* dict = inst.Def->AnimDict.c_str();
				const Vector3 o = GetSceneOrigin(inst);
				const Vector3& r = inst.AnchorRot;
				const float yaw = r.z + inst.Def->SceneHeadingOffset;

				outPos = PED::GET_ANIM_INITIAL_OFFSET_POSITION(dict, clip, o.x, o.y, o.z, r.x, r.y, yaw, 0.0f, 2);
				outHeading = PED::GET_ANIM_INITIAL_OFFSET_ROTATION(dict, clip, o.x, o.y, o.z, r.x, r.y, yaw, 0.0f, 2).z;
			}
		}

		outPos.z += inst.Def->ApproachZOffset;
	}

	static void StartApproach(InteractableInstance& inst)
	{
		GTAped myPed = PLAYER_PED_ID();

		Vector3 mark;
		float heading;
		GetApproachTarget(inst, mark, heading);

		ScrHandle seq = 0;
		OPEN_SEQUENCE_TASK(&seq);
		TASK::TASK_PED_SLIDE_TO_COORD(0, mark.x, mark.y, mark.z, heading, inst.Def->ApproachSpeed);
		CLOSE_SEQUENCE_TASK(seq);
		TASK_PERFORM_SEQUENCE(myPed.Handle(), seq);
		CLEAR_SEQUENCE_TASK(&seq);

		inst.bActivated = true;
		inst.Phase = InteractPhase::Approaching;
		inst.ApproachStartTime = GET_GAME_TIMER();
	}

	static void BeginScenePlayback(InteractableInstance& inst)
	{
		GTAped myPed = PLAYER_PED_ID();
		int rootBone = myPed.GetBoneIndex(Bone::SKEL_ROOT);

		bool needsBagDetection = std::any_of(inst.Def->ExtraProps.begin(), inst.Def->ExtraProps.end(),
			[](const ExtraPropDef& d) { return d.MatchWornComponent; });

		WornBagInfo wornBag;
		if (needsBagDetection)
		{
			wornBag = DetectWornBag(myPed);
			inst.WornBagSlot = wornBag.Slot;
			inst.WornBagDrawable = wornBag.DrawableId;
			inst.WornBagTexture = wornBag.TextureId;

			if (wornBag.Found)
			{
				PED::SET_PED_COMPONENT_VARIATION(myPed.Handle(), wornBag.Slot, 0, 0, 0);
			}
		}

		if (inst.ExtraEnts.size() != inst.Def->ExtraProps.size())
		{
			inst.ExtraEnts.resize(inst.Def->ExtraProps.size());
			inst.ExtraRuntime.resize(inst.Def->ExtraProps.size());
		}

		for (size_t i = 0; i < inst.Def->ExtraProps.size(); i++)
		{
			const auto& extraDef = inst.Def->ExtraProps[i];
			if (extraDef.SpawnAtPlacement || extraDef.ManualSpawn)
				continue;

			Hash modelToSpawn = extraDef.MatchWornComponent
				? ResolveWornBagModel(wornBag, extraDef.PropModel)
				: PickExtraModel(inst, i);

			SpoonerEntity extraEnt = EntityManagement::AddProp(modelToSpawn, extraDef.Label);
			ApplyPlayerInteriorRoom(extraEnt);
			if (extraEnt.handle.Exists())
			{
				extraEnt.handle.SetIsCollisionEnabled(false);

				if (extraDef.StartInvisible)
				{
					extraEnt.handle.SetVisible(false);
				}

				GTAentity attachTarget = (extraDef.AttachTarget == ExtraPropAttachTarget::PrimaryProp)
					? inst.Ent.handle
					: (GTAentity)myPed;

				int attachBone = (extraDef.AttachTarget == ExtraPropAttachTarget::PrimaryProp)
					? extraDef.PrimaryAttachBone
					: ResolveAttachBoneIndex(myPed, extraDef.BoneOverride, rootBone);

				EntityManagement::AttachEntity(extraEnt, attachTarget, attachBone, extraDef.AttachOffset, extraDef.AttachRotation);
				EntityManagement::RemoveEntityFromDb(extraEnt);
				ApplyExtraDynamic(extraEnt, extraDef);
			}
			inst.ExtraEnts[i] = extraEnt;
		}

		size_t startStage = (inst.ResumeStage < inst.Def->Stages.size()) ? inst.ResumeStage : 0;
		inst.CurrentStage = startStage;
		StartStage(inst, startStage);
		inst.bActivated = true;
		inst.Phase = InteractPhase::Playing;
	}

	static void ActivateInteractable(InteractableInstance& inst)
	{
		bool primaryAnimates = false;
		for (auto& st : inst.Def->Stages)
			for (auto& p : st.Participants)
				if (p.Target == AnimTarget::PrimaryProp) { primaryAnimates = true; break; }

		if (primaryAnimates)
			inst.Ent.handle.FreezePosition(false);

		if (!LoadAnimDicts(CollectAnimDicts(inst)))
		{
			Game::Print::PrintBottomCentre("~r~Error:~s~ Anim dict failed to load.");
			return;
		}

		GTAped myPed = PLAYER_PED_ID();

		const Hash sceneWeapon = (inst.Def->SceneWeapon != 0)
			? inst.Def->SceneWeapon
			: (inst.Def->UnarmedDuringScene ? (Hash)WEAPON_UNARMED : 0);

		if (sceneWeapon != 0 && !inst.bWeaponHolstered)
		{
			Hash current = 0;
			GET_CURRENT_PED_WEAPON(myPed.Handle(), &current, true);
			inst.PreviousWeapon = current;

			if (sceneWeapon != WEAPON_UNARMED)
				GIVE_WEAPON_TO_PED(myPed.Handle(), sceneWeapon, 1, true, false);

			SET_CURRENT_PED_WEAPON(myPed.Handle(), sceneWeapon, true);
			inst.bWeaponHolstered = true;

			if (inst.Def->SceneWeapon != 0)
			{
				int weaponWait = 0;
				while (!GTAentity(GET_CURRENT_PED_WEAPON_ENTITY_INDEX(myPed.Handle(), 0)).Exists() && weaponWait++ < 60)
					WAIT(0);
			}
		}

		if (inst.Def->Approach != ApproachMethod::Teleport)
		{
			StartApproach(inst);
			return;
		}

		BeginScenePlayback(inst);
	}

	void Tick()
	{
		if (vActiveInteractables.empty())
			return;

		GTAped myPed = PLAYER_PED_ID();
		Vector3 myPos = myPed.GetPosition();
		bool bAnyInstanceDead = false;

		bool bAnySequenceRunning = false;
		for (const auto& other : vActiveInteractables)
		{
			if (other.bActivated && !other.bCleanupDone)
			{
				bAnySequenceRunning = true;
				break;
			}
		}

		for (auto& inst : vActiveInteractables)
		{
			if (!inst.Ent.handle.Exists())
			{
				StopStageCam(inst);
				for (auto& extraEnt : inst.ExtraEnts)
				{
					if (extraEnt.handle.Exists())
						EntityManagement::DeleteEntity(extraEnt);
				}
				inst.ExtraEnts.clear();
				bAnyInstanceDead = true;
				continue;
			}

			if (inst.SceneCam != 0 && inst.Phase == InteractPhase::Idle)
				StopStageCam(inst);

			if (inst.bCleanupDone)
				continue;

			if (inst.bActivated)
			{
				if (inst.Phase == InteractPhase::Approaching)
				{
					const DWORD elapsed = GET_GAME_TIMER() - inst.ApproachStartTime;
					const bool arrived = elapsed > 100 && GET_SEQUENCE_PROGRESS(myPed.Handle()) == -1;

					if (arrived || elapsed > (DWORD)inst.Def->ApproachTimeoutMs)
					{
						if (!arrived)
						{
							Vector3 mark;
							float heading;
							GetApproachTarget(inst, mark, heading);
							mark.z -= inst.Def->ApproachZOffset;
							CLEAR_PED_TASKS_IMMEDIATELY(myPed.Handle());
							StopStageCam(inst);
							myPed.SetPosition(mark);
							myPed.SetHeading(heading);
						}
						BeginScenePlayback(inst);
					}
					continue;
				}
				if (inst.Def->OnStageTick)
					inst.Def->OnStageTick(inst, inst.CurrentStage);

				const InteractableStage& stage = inst.Def->Stages[inst.CurrentStage];
				const char* hint = inst.Def->GetHint ? inst.Def->GetHint(inst, inst.CurrentStage) : nullptr;
				if (!hint && stage.LoopUntilInteract)
					hint = "Press ~INPUT_CONTEXT~ again to stop.";
				if (hint)
					Game::CustomHelpText::ShowHeld(hint);

				bool stageShouldEnd;
				if (inst.Def->StageDone)
				{
					stageShouldEnd = inst.Def->StageDone(inst, inst.CurrentStage);
				}
				else if (stage.LoopUntilInteract)
				{
					bool pastGracePeriod = (GET_GAME_TIMER() - inst.ActivationTime) > 500;
					stageShouldEnd = pastGracePeriod && PAD::IS_CONTROL_JUST_PRESSED(0, INPUT_CONTEXT);
					if (stageShouldEnd)
						SET_AUDIO_FLAG("IsDirectorModeActive", false);
				}
				else
				{
					stageShouldEnd = IsStageFinished(inst, stage);
				}

				if (stageShouldEnd)
				{
					size_t nextStage = inst.Def->GetNextStage
						? inst.Def->GetNextStage(inst, inst.CurrentStage)
						: inst.CurrentStage + 1;

					if (nextStage < inst.Def->Stages.size())
					{
						inst.CurrentStage = nextStage;
						StartStage(inst, nextStage);
					}
					else
					{
						CLEAR_PED_TASKS_IMMEDIATELY(myPed.Handle());

						if (inst.bRagdollDisabled)
						{
							myPed.SetCanRagdoll(true);
							SET_PED_RAGDOLL_ON_COLLISION(myPed.Handle(), true);
							inst.bRagdollDisabled = false;
						}

						if (inst.bWeaponHolstered)
						{
							SET_CURRENT_PED_WEAPON(myPed.Handle(), inst.PreviousWeapon, true);
							inst.bWeaponHolstered = false;
						}

						if (inst.WornBagSlot != -1)
						{
							int targetDrawable = inst.WornBagDrawable;

							if (inst.Def->PlayerBagStateAfter != BagOpenState::NoChange)
							{
								for (auto& pair : vBagDrawablePairs)
								{
									if (pair.Slot == inst.WornBagSlot &&
										(pair.ClosedDrawableId == inst.WornBagDrawable || pair.OpenedDrawableId == inst.WornBagDrawable))
									{
										targetDrawable = (inst.Def->PlayerBagStateAfter == BagOpenState::Opened)
											? pair.OpenedDrawableId
											: pair.ClosedDrawableId;
										break;
									}
								}
							}

							PED::SET_PED_COMPONENT_VARIATION(myPed.Handle(), inst.WornBagSlot, targetDrawable, inst.WornBagTexture, 0);
						}

						if (inst.Def->DeletePropsOnComplete)
						{
							EntityManagement::DeleteEntity(inst.Ent);
							for (auto& extraEnt : inst.ExtraEnts)
							{
								if (extraEnt.handle.Exists())
									EntityManagement::DeleteEntity(extraEnt);
							}
							inst.ExtraEnts.clear();
						}
						else
						{
							for (auto& finalState : inst.Def->FinalPropStates)
							{
								SpoonerEntity& targetEnt = (finalState.Target == AnimTarget::PrimaryProp)
									? inst.Ent
									: inst.ExtraEnts[finalState.ExtraPropIndex];

								if (targetEnt.handle.Exists())
								{
									targetEnt.handle.SetAlpha(finalState.Alpha);
									targetEnt.handle.SetIsCollisionEnabled(finalState.CollisionEnabled);
									targetEnt.handle.SetVisible(finalState.Visible);
								}
							}

							if (EntityManagement::GetEntityIndexInDb(inst.Ent.handle) < 0)
							{
								EntityManagement::AddEntityToDb(inst.Ent, true);
							}

							for (size_t i = 0; i < inst.Def->ExtraProps.size(); i++)
							{
								if (inst.Def->ExtraProps[i].DeleteOnComplete &&
									i < inst.ExtraEnts.size() && inst.ExtraEnts[i].handle.Exists())
								{
									EntityManagement::DeleteEntity(inst.ExtraEnts[i]);
								}
							}
						}

						if (inst.Def->CustomCleanup)
							inst.Def->CustomCleanup(inst);
							#error trolled lmao
						inst.Phase = InteractPhase::Idle;

						if (inst.Def->Repeatable)
						{
							inst.bActivated = false;
							inst.CurrentStage = 0;
						}
						else
						{
							inst.bCleanupDone = true;
						}
					}
				}

				continue;
			}

			if (inst.Def->OnIdleTick)
				inst.Def->OnIdleTick(inst);

			if (!inst.bAnchorLocked)
			{
				inst.AnchorPos = inst.Ent.handle.GetPosition();
				inst.AnchorRot = inst.Ent.handle.GetRotation();
			}

			for (size_t i = 0; i < inst.Def->ExtraProps.size() && i < inst.ExtraEnts.size(); i++)
			{
				if (!inst.Def->ExtraProps[i].FreezeAtSpawn)
					continue;

				SpoonerEntity& extraEnt = inst.ExtraEnts[i];
				if (!extraEnt.handle.Exists())
					continue;

				ExtraPropRuntime& runtime = inst.ExtraRuntime[i];
				if (!runtime.Captured)
				{
					runtime.FrozenPos = extraEnt.handle.GetPosition();
					runtime.FrozenRot = extraEnt.handle.GetRotation();
					runtime.Captured = true;
				}
				else
				{
					extraEnt.handle.SetPosition(runtime.FrozenPos);
					extraEnt.handle.SetRotation(runtime.FrozenRot);
				}
			}

			const Vector3 entPos = GetInteractPosition(inst);
			const float range = inst.Def->InteractRange;
			const float dx = myPos.x - entPos.x;
			const float dy = myPos.y - entPos.y;
			const float dz = myPos.z - entPos.z;

			if ((dx * dx + dy * dy + dz * dz) <= range * range)
			{
				if (!bAnySequenceRunning)
					Game::CustomHelpText::ShowHeld("Press ~INPUT_CONTEXT~ to interact.");

				if (PAD::IS_CONTROL_JUST_PRESSED(0, INPUT_CONTEXT))
				{
					ActivateInteractable(inst);
				}
			}
			else
			{
				inst.bHasPlayedInteractSound = false;
			}
		}

		if (bAnyInstanceDead)
		{
			vActiveInteractables.erase(
				std::remove_if(vActiveInteractables.begin(), vActiveInteractables.end(),
					[](const InteractableInstance& i) { return !i.Ent.handle.Exists(); }),
				vActiveInteractables.end()
			);
		}
	}
}