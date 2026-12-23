class CfgBUZZReinsert
{
	// Vehicles whose pilots see the display. The LAAT/C shares the LAAT/i base class.
	laatiClasses[]={"FST_laat_Base","3AS_laat_Base"};
	notLaatiClasses[]={"3AS_LAAT_Cargo_Base"};

	// Flat version, used when Picture-in-Picture is off or the helmet has no entry in models.hpp.
	// Which part of each helmet's texture to show.
	// Class name = the helmet's .p3d file name (or a CfgWeapons parent class).
	// crop[] = {left, top, width, height} as fractions of the texture.
	// face = 1: the crop looks like the front of the helmet, so it is shown alone.
	// face = 0: the crop is a painted panel, shown beside the inventory icon.
	// Helmets that are not listed show their inventory icon.
	class Helmets
	{
		class CloneHelmetP2
		{
			crop[]={0.22,0.065,0.56,0.33};
			face=1;
		};
		class CloneHelmetP2MC: CloneHelmetP2 {};
		class JLTS_CloneHelmetP2MC: CloneHelmetP2 {};
		class CloneHelmetARC
		{
			crop[]={0.22,0.065,0.56,0.295};
			face=1;
		};
		class CloneHelmetBARC
		{
			crop[]={0.22,0.1,0.56,0.33};
			face=1;
		};
		class 3AS_Clone_Standard_P1
		{
			crop[]={0.12,0.73,0.76,0.27};
			face=1;
		};
		class CloneHelmetAB
		{
			crop[]={0.19,0.45,0.34,0.34};
			face=0;
		};
		class ls_cloneHelmet_phase1_pilot
		{
			crop[]={0.2,0.22,0.18,0.34};
			face=0;
		};
		class ls_helmet_clone_atrtDriver
		{
			crop[]={0.65,0.64,0.34,0.36};
			face=0;
		};
		class 3AS_Clone_ATRT
		{
			crop[]={0.1,0.25,0.63,0.27};
			face=0;
		};
		class ls_gar_arf_helmet
		{
			crop[]={0.02,0.27,0.28,0.44};
			face=0;
		};
		class 3AS_Clonetrooper_Environmental_Helmet
		{
			crop[]={0.19,0.58,0.4,0.4};
			face=0;
		};
		class ls_helmet_clone_scout
		{
			crop[]={0.22,0.27,0.22,0.25};
			face=0;
		};
		class FST_Commando_Helmet_Base
		{
			crop[]={0.42,0.38,0.4,0.46};
			face=1;
		};
		class SEA_Helmet_GM_Base
		{
			crop[]={0,0.48,0.5,0.5};
			face=0;
		};
	};
};
