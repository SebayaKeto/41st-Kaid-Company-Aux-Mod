// ---- Display ----
class RscText;
class BUZZ_Reinsert_CentredText: RscText
{
	style=2;
};
class RscTitles
{
	class BUZZ_Reinsert_HUD
	{
		idd=-1;
		duration=1e+011;
		fadeIn=0;
		fadeOut=0;
		movingEnable=0;
		onLoad="uiNamespace setVariable ['BUZZ_Reinsert_display', _this select 0]";
		controls[]={};
	};
};

// ---- Movable in Options > Game > Layout ----
// Default: left edge, just above the left info panel.
#define BUZZ_GRID_W "(((safezoneW / safezoneH) min 1.2) / 40)"
#define BUZZ_GRID_H "((((safezoneW / safezoneH) min 1.2) / 1.2) / 25)"
class CfgUIGrids
{
	class IGUI
	{
		class Presets
		{
			class Arma3
			{
				class Variables
				{
					BUZZ_Reinsert_hud[]=
					{
						{
							"safezoneX + (((safezoneW / safezoneH) min 1.2) / 40)",
							"safezoneY max (safezoneY + safezoneH - 32.5 * ((((safezoneW / safezoneH) min 1.2) / 1.2) / 25))",
							"10 * (((safezoneW / safezoneH) min 1.2) / 40)",
							"11.2 * ((((safezoneW / safezoneH) min 1.2) / 1.2) / 25)"
						},
						BUZZ_GRID_W,
						BUZZ_GRID_H
					};
				};
			};
		};
		class Variables
		{
			class BUZZ_Reinsert_hud
			{
				displayName="LAAT/i Reinsert Display";
				description="Shows LAAT/i pilots who is waiting for a reinsert.";
				preview="#(argb,8,8,3)color(0,0,0,0.4)";
				saveToProfile[]={0,1};
			};
		};
	};
};
