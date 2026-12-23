// ---- Patches ----
class CfgPatches
{
	class BUZZ_Reinsert
	{
		name="BUZZ Reinsert Terminal";
		author="41st";
		units[]={"BUZZ_Reinsert_Terminal"};
		weapons[]={};
		requiredVersion=2.12;
		requiredAddons[]=
		{
			"A3_Ui_F",
			"cba_main",
			"cba_xeh",
			"cba_settings",
			"cba_keybinding",
			"3AS_Prop_Terminals"
		};
	};
};

// ---- Functions ----
class CfgFunctions
{
	class BUZZ_Reinsert
	{
		tag="BUZZ_Reinsert";
		class Terminal
		{
			file="\BUZZ_Reinsert\functions";
			class preInitXEH {};
			class postInitXEH {};
			class initTerminal {};
			class isLaati {};
			class isPilot {};
			class isWaiting {};
			class request {};
			class serverRequest {};
			class serverTick {};
			class helmetArt {};
			class hudTick {};
			class hudDraw {};
			class restartZeus {};
			class stageShow {};
			class stageRefresh {};
			class stageClear {};
			class test {};
		};
	};
};

class Extended_PreInit_EventHandlers
{
	class BUZZ_Reinsert
	{
		init="call BUZZ_Reinsert_fnc_preInitXEH";
	};
};
class Extended_PostInit_EventHandlers
{
	class BUZZ_Reinsert
	{
		init="call BUZZ_Reinsert_fnc_postInitXEH";
	};
};
class Extended_InitPost_EventHandlers
{
	class BUZZ_Reinsert_Terminal
	{
		class BUZZ_Reinsert
		{
			clientInit="_this call BUZZ_Reinsert_fnc_initTerminal";
		};
	};
};

// ---- Sounds ----
class CfgSounds
{
	class BUZZ_Reinsert_Chime
	{
		name="";
		sound[]={"\BUZZ_Reinsert\sounds\chime.ogg",1,1};
		titles[]={};
	};
};

// ---- Terminal ----
class CfgEditorCategories
{
	class BUZZ_Reinsert
	{
		displayName="[41st] Reinsert Terminal";
	};
};
class CfgEditorSubcategories
{
	class BUZZ_Reinsert_Terminals
	{
		displayName="Terminals";
	};
};

class CBA_Extended_EventHandlers_base;
class CfgVehicles
{
	class 3AS_Terminal_Console_Prop;
	class BUZZ_Reinsert_Terminal: 3AS_Terminal_Console_Prop
	{
		author="41st";
		scope=2;
		scopeCurator=2;
		displayName="Reinsert Terminal";
		editorCategory="BUZZ_Reinsert";
		editorSubcategory="BUZZ_Reinsert_Terminals";
		class EventHandlers
		{
			class CBA_Extended_EventHandlers: CBA_Extended_EventHandlers_base {};
		};
		class ACE_Actions
		{
			class ACE_MainActions
			{
				displayName="Reinsert Terminal";
				selection="";
				distance=4;
				condition="true";
				class BUZZ_Reinsert_Request
				{
					displayName="Request Reinsert";
					distance=4;
					condition="!([_player] call BUZZ_Reinsert_fnc_isWaiting)";
					statement="[_player, true, _target] call BUZZ_Reinsert_fnc_request";
				};
				class BUZZ_Reinsert_Cancel
				{
					displayName="Cancel Reinsert Request";
					distance=4;
					condition="[_player] call BUZZ_Reinsert_fnc_isWaiting";
					statement="[_player, false, _target] call BUZZ_Reinsert_fnc_request";
				};
			};
		};
	};

	#include "models.hpp"
};

#include "helmets.hpp"
#include "hud.hpp"
