// ---- Helmet models for the 3D display ----
// Class name = BUZZ_Reinsert_Model_ + the helmet's .p3d file name.
// hiddenSelections[] must match the helmet's own config so its textures line up.
// Included inside CfgVehicles.
class NonStrategic;
class BUZZ_Reinsert_Model_Base: NonStrategic
{
	author="41st";
	scope=1;
	scopeCurator=0;
	displayName="";
	model="\A3\Weapons_F\empty.p3d";
	reversed=0;
	destrType="DestructNo";
	hiddenSelections[]={};
	hiddenSelectionsTextures[]={};
};

class BUZZ_Reinsert_Model_CloneHelmetP2: BUZZ_Reinsert_Model_Base
{
	model="\MRC\JLTS\characters\CloneArmor\CloneHelmetP2.p3d";
	hiddenSelections[]={"camo1"};
};
class BUZZ_Reinsert_Model_CloneHelmetAB: BUZZ_Reinsert_Model_Base
{
	model="\MRC\JLTS\characters\CloneArmor\CloneHelmetAB.p3d";
	hiddenSelections[]={"camo1"};
};
class BUZZ_Reinsert_Model_CloneHelmetARC: BUZZ_Reinsert_Model_Base
{
	model="\MRC\JLTS\characters\CloneArmor2\CloneHelmetARC.p3d";
	hiddenSelections[]={"camo1"};
};
class BUZZ_Reinsert_Model_CloneHelmetBARC: BUZZ_Reinsert_Model_Base
{
	model="\MRC\JLTS\characters\CloneArmor2\CloneHelmetBARC.p3d";
	hiddenSelections[]={"camo1"};
};
class BUZZ_Reinsert_Model_3AS_Clone_ATRT: BUZZ_Reinsert_Model_Base
{
	model="\3AS\3AS_Characters\Clones\Headgear\3AS_Clone_ATRT.p3d";
	hiddenSelections[]={"camo"};
};
class BUZZ_Reinsert_Model_3AS_Clone_Standard_P1: BUZZ_Reinsert_Model_Base
{
	model="\3AS\3AS_Characters\Clones\Headgear\3AS_Clone_Standard_P1.p3d";
	hiddenSelections[]={"camo"};
};
class BUZZ_Reinsert_Model_ARF_Helmet: BUZZ_Reinsert_Model_Base
{
	model="\FST_212th_Armor\Data\Helmets\ARF_Helmet.p3d";
	hiddenSelections[]={"camo"};
};
class BUZZ_Reinsert_Model_ls_cloneHelmet_phase1_pilot: BUZZ_Reinsert_Model_Base
{
	model="\ls\core\addons\characters_clone_legacy\helmets\phase1Pilot\ls_cloneHelmet_phase1_pilot.p3d";
	hiddenSelections[]={"camo1","camo2","visor"};
};
class BUZZ_Reinsert_Model_ls_gar_arf_helmet: BUZZ_Reinsert_Model_Base
{
	model="\ls\core\addons\characters_clone_legacy\helmets\arf\ls_gar_arf_helmet.p3d";
	hiddenSelections[]={"camo1","camo2","visor"};
};
class BUZZ_Reinsert_Model_ls_helmet_clone_atrtDriver: BUZZ_Reinsert_Model_Base
{
	model="\ls\core\addons\characters_clone\helmets\atrtDriver\ls_helmet_clone_atrtDriver.p3d";
	hiddenSelections[]={"helmet","visor"};
};
class BUZZ_Reinsert_Model_3AS_Clonetrooper_Environmental_Helmet: BUZZ_Reinsert_Model_Base
{
	model="\3AS\3AS_Republic_Characters\Headgear\3AS_Clonetrooper_Environmental_Helmet.p3d";
	hiddenSelections[]={"helmet","visor"};
};
class BUZZ_Reinsert_Model_ls_helmet_clone_scout: BUZZ_Reinsert_Model_Base
{
	model="\ls\core\addons\characters_clone\helmets\scout\ls_helmet_clone_scout.p3d";
	hiddenSelections[]={"camo1","visor"};
};
class BUZZ_Reinsert_Model_FST_ScoutHelmet: BUZZ_Reinsert_Model_Base
{
	model="\41st_Armor\Data\Helmets\FST_ScoutHelmet.p3d";
	hiddenSelections[]={"camo1","visor"};
};
class BUZZ_Reinsert_Model_SEA_Helmet_GM_Base: BUZZ_Reinsert_Model_Base
{
	model="\JLTS_AE_GM\SEA_Helmet_GM_Base.p3d";
	hiddenSelections[]={"camo1","visor"};
};
class BUZZ_Reinsert_Model_3AS_Clone_Pilot_P2: BUZZ_Reinsert_Model_Base
{
	model="\3AS\3AS_Characters\Clones\Headgear\3AS_Clone_Pilot_P2.p3d";
	hiddenSelections[]={"camo","camo1","camo2","camo3","camo4","camo5"};
};
