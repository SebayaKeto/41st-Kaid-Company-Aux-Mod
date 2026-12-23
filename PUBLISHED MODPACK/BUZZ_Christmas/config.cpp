// ---- Patches ----
class CfgPatches
{
	class BUZZ_Christmas
	{
		name="BUZZ Christmas Loot Crates";
		author="41st";
		units[]=
		{
			"BUZZ_Christmas_Present_Green",
			"BUZZ_Christmas_Present_Red",
			"BUZZ_Christmas_Present_Yellow"
		};
		weapons[]={};
		requiredVersion=2.10;
		requiredAddons[]=
		{
			"cba_main",
			"cba_xeh",
			"ace_common",
			"ace_interaction",
			"ace_interact_menu",
			"3AS_Prop_Chirstmas"
		};
	};
};

// ---- Functions ----
class CfgFunctions
{
	class BUZZ_Christmas
	{
		tag="BUZZ_Christmas";
		class Crates
		{
			file="\BUZZ_Christmas\functions";
			class postInit {};
			class getAmmo {};
			class getLoot {};
			class roll {};
			class serverOpen {};
			class serverClaim {};
			class serverRelease {};
			class claim {};
			class give {};
			class openDialog {};
			class makeCard {};
			class requestOpen {};
			class spin {};
			class spinFrame {};
			class award {};
			class snow {};
			class stopEffects {};
		};
	};
};
class Extended_PostInit_EventHandlers
{
	class BUZZ_Christmas
	{
		init="call BUZZ_Christmas_fnc_postInit";
	};
};

// ---- Sounds ----
class CfgSounds
{
	sounds[]={};
	class BUZZ_Christmas_Tick
	{
		name="";
		sound[]={"\BUZZ_Christmas\sounds\tick.ogg",1,1};
		titles[]={};
	};
	class BUZZ_Christmas_Start
	{
		name="";
		sound[]={"\BUZZ_Christmas\sounds\start.ogg",1,1};
		titles[]={};
	};
	class BUZZ_Christmas_Win
	{
		name="";
		sound[]={"\BUZZ_Christmas\sounds\win.ogg",1,1};
		titles[]={};
	};
	class BUZZ_Christmas_WinBig
	{
		name="";
		sound[]={"\BUZZ_Christmas\sounds\win_big.ogg",1,1};
		titles[]={};
	};
};

// ---- Presents ----
#define PRESENT_ACTIONS \
		class ACE_Actions \
		{ \
			class ACE_MainActions \
			{ \
				displayName="Christmas Present"; \
				selection=""; \
				distance=4; \
				condition="true"; \
				class BUZZ_Christmas_Open \
				{ \
					displayName="Open Present"; \
					icon="\BUZZ_Christmas\data\snowflake_ca.paa"; \
					distance=4; \
					condition="true"; \
					statement="[BUZZ_Christmas_fnc_openDialog, [_target]] call CBA_fnc_execNextFrame"; \
				}; \
			}; \
		};

class CfgEditorCategories
{
	class BUZZ_Christmas
	{
		displayName="41st Christmas";
	};
};
class CfgEditorSubcategories
{
	class BUZZ_Christmas_Presents
	{
		displayName="Loot Presents";
	};
};
class CBA_Extended_EventHandlers_base;
class CfgVehicles
{
	class 3AS_Present_Green;
	class BUZZ_Christmas_Present_Green: 3AS_Present_Green
	{
		author="41st";
		scope=2;
		scopeCurator=2;
		displayName="Christmas Present (Green)";
		BUZZ_Christmas_crateId="Present_Green";
		editorCategory="BUZZ_Christmas";
		editorSubcategory="BUZZ_Christmas_Presents";
		class EventHandlers
		{
			class CBA_Extended_EventHandlers: CBA_Extended_EventHandlers_base {};
		};
		PRESENT_ACTIONS
	};
	class 3AS_Present;
	class BUZZ_Christmas_Present_Red: 3AS_Present
	{
		author="41st";
		scope=2;
		scopeCurator=2;
		displayName="Christmas Present (Red)";
		BUZZ_Christmas_crateId="Present_Red";
		editorCategory="BUZZ_Christmas";
		editorSubcategory="BUZZ_Christmas_Presents";
		class EventHandlers
		{
			class CBA_Extended_EventHandlers: CBA_Extended_EventHandlers_base {};
		};
		PRESENT_ACTIONS
	};
	class 3AS_Present_Yellow;
	class BUZZ_Christmas_Present_Yellow: 3AS_Present_Yellow
	{
		author="41st";
		scope=2;
		scopeCurator=2;
		displayName="Christmas Present (Yellow)";
		BUZZ_Christmas_crateId="Present_Yellow";
		editorCategory="BUZZ_Christmas";
		editorSubcategory="BUZZ_Christmas_Presents";
		class EventHandlers
		{
			class CBA_Extended_EventHandlers: CBA_Extended_EventHandlers_base {};
		};
		PRESENT_ACTIONS
	};
};

#include "loot.hpp"
#include "ammo.hpp"
#include "dialog.hpp"
