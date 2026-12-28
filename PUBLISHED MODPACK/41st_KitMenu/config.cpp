#define _ARMA_
class RscFrame
{
    access = 0;
    type = 0;
    style = 64;
    idc = -1;
    shadow = 0;
    colorText[] = {1,1,1,1};
    colorBackground[] = {0,0,0,0};
    font = "TahomaB";
    sizeEx = 0.02;
    text = "";
};
class WBK_RscActiveText
{
    access = 0;
    type = 11;
    style = 48 + 2;
    color[] = {1,1,1,1}; 
    colorActive[] = {1,1,1,1};
    colorDisabled[] = {1,1,1,1};
    font = "TahomaB";
    sizeEx = 0.04;
    soundEnter[] = {"",0.09,1};
    soundPush[] = {"",0.09,1};
    soundClick[] = {"",0.09,1};
    soundEscape[] = {"",0.09,1};
    default = 0;
    text = "";
    shadow = 0;
};
class CfgPatches
{
	class WBK_KitArsenal
	{
		units[] =
		{
			"FST_Module_SpawnKitLocker_Current",
			"FST_Module_SpawnKitLocker_Snow",
			"FST_Module_SpawnKitLocker_P1",
			"FST_Module_SpawnKitLocker_Radiation",
			"FST_Module_SpawnKitLocker_Whiteout"
		};

		weapons[] = {};
		requiredVersion = 0.1;

		requiredAddons[] =
		{
			"A3_Modules_F",
			"A3_Modules_F_Curator",
			"cba_xeh"
		};
	};
};
class WBK_RscListBox
{
	deletable = 0;
	fade = 0;
	access = 0;
	type = 5;
	rowHeight = 0;
	colorText[] = {1,1,1,1};
	colorDisabled[] = {1,1,1,0.25};
	colorScrollbar[] = {1,0,0,0};
	colorSelect[] = {0,0,0,1};
	colorSelect2[] = {0,0,0,1};
	colorSelectBackground[] = {0.95,0.95,0.95,1};
	colorSelectBackground2[] = {1,1,1,0.5};
	colorBackground[] = {0,0,0,0.3};
	soundSelect[] = {"\A3\ui_f\data\sound\RscListbox\soundSelect",0,1};
	autoScrollSpeed = -1;
	autoScrollDelay = 5;
	autoScrollRewind = 0;
	arrowEmpty = "#(argb,8,8,3)color(1,1,1,1)";
	arrowFull = "#(argb,8,8,3)color(1,1,1,1)";
	colorPicture[] = {1,1,1,1};
	colorPictureSelected[] = {1,1,1,1};
	colorPictureDisabled[] = {1,1,1,0.25};
	colorPictureRight[] = {1,1,1,1};
	colorPictureRightSelected[] = {1,1,1,1};
	colorPictureRightDisabled[] = {1,1,1,0.25};
	colorTextRight[] = {1,1,1,1};
	colorSelectRight[] = {0,0,0,1};
	colorSelect2Right[] = {0,0,0,1};
	tooltipColorText[] = {1,1,1,1};
	tooltipColorBox[] = {1,1,1,1};
	tooltipColorShade[] = {0,0,0,0.65};
	class ListScrollBar
	{
		color[] = {0, 0, 0, 0.5};
		autoScrollEnabled = 1;
		width = 0.012;
		shadow = 0;
		thumb = "\A3\ui_f\data\gui\cfg\scrollbar\thumb_ca.paa";
		arrowEmpty = "";
		arrowFull = "";
		border = "";
	};
	x = 0;
	y = 0;
	w = 0.3;
	h = 0.3;
	style = 16;
	font = "TahomaB";
	sizeEx = "(((((safezoneW / safezoneH) min 1.2) / 1.2) / 25) * 1)";
	shadow = 0;
	colorShadow[] = {0,0,0,0.5};
	period = 1.2;
	maxHistoryDelay = 1;
};
class WBK_Box
{
	type = 0;
	idc = -1;
	style = 2;
	shadow = 2;
	colorBackground[] = {0,0,0,0.5};
	colorText[] = {1,1,1,0.9};
	font = "PuristaLight";
	sizeEx = 0.03;
	text = "";
};
class WBK_RscButton
{
	deletable = 0;
	fade = 0;
	access = 0;
	type = 1;
	text = "";
	colorText[] = {1,1,1,1};
	colorDisabled[] = {1,1,1,0.25};
	colorBackground[] = {0,0,0,0.5};
	colorBackgroundDisabled[] = {0,0,0,0.5};
	colorBackgroundActive[] = {0,0,0,1};
	colorFocused[] = {0,0,0,1};
	colorShadow[] = {0,0,0,0};
	colorBorder[] = {0,0,0,1};
	soundEnter[] = {"\A3\ui_f\data\sound\RscButton\soundEnter",0.09,1};
	soundPush[] = {"\A3\ui_f\data\sound\RscButton\soundPush",0.09,1};
	soundClick[] = {"\A3\ui_f\data\sound\RscButton\soundClick",0.09,1};
	soundEscape[] = {"\A3\ui_f\data\sound\RscButton\soundEscape",0.09,1};
	idc = -1;
	style = 2;
	x = 0;
	y = 0;
	w = 0.095589;
	h = 0.039216;
	shadow = 2;
	font = "RobotoCondensed";
	sizeEx = "GUI_TEXT_SIZE_MEDIUM";
	url = "";
	offsetX = 0;
	offsetY = 0;
	offsetPressedX = 0;
	offsetPressedY = 0;
	borderSize = 0;
};
class FST_CustomVariantSelector
{
    idd = 4200;
    movingEnable = false;
    enableSimulation = true;
    onLoad = "uiNamespace setVariable ['FST_CustomVariantSelector_Display', _this select 0];";

    class controls
    {
		class Panel: WBK_Box
		{
			idc = -1;
			x = 0.30 * safezoneW + safezoneX;
			y = 0.20 * safezoneH + safezoneY;
			w = 0.40 * safezoneW;
			h = 0.60 * safezoneH;
			colorBackground[] = {0,0,0,0.5};
			font = "PuristaMedium";
		};
        class Title: WBK_Box
        {
            idc = -1;
            text = "Select Custom Variant";
            x = 0.30 * safezoneW + safezoneX;
            y = 0.20 * safezoneH + safezoneY;
            w = 0.40 * safezoneW;
            h = 0.044 * safezoneH;
            colorText[] = {1,1,1,1};
            colorBackground[] = {0,0,0,0.5};
            font = "PuristaMedium";
            sizeEx = "0.023 / (getResolution select 5)";
        };
		class VariantList: WBK_RscListBox
		{
			idc = 4201;
			x = 0.305 * safezoneW + safezoneX;
			y = 0.255 * safezoneH + safezoneY;
			w = 0.39 * safezoneW;
			h = 0.47 * safezoneH;
			colorBackground[] = {0,0,0,0.5};
			colorText[] = {1,1,1,1};
			colorSelect[] = {0,0,0,1};
			colorSelectBackground[] = {0.95,0.95,0.95,1};
			font = "PuristaMedium";
			sizeEx = "0.023 / (getResolution select 5)";
			style = 0;
			onLBDblClick = "[] call FST_fnc_confirmCustomVariant;";
		};
        class SelectButton: WBK_RscButton
        {
            idc = 4202;
            text = "Select";
            x = 0.305 * safezoneW + safezoneX;
            y = 0.735 * safezoneH + safezoneY;
            w = 0.19 * safezoneW;
            h = 0.044 * safezoneH;
            action = "[] call FST_fnc_confirmCustomVariant;";
            font = "PuristaMedium";
            sizeEx = "0.023 / (getResolution select 5)";
            colorText[] = {1,1,1,1};
            colorBackground[]        = {0,0,0,1};
            colorBackgroundActive[]  = {0.15,0.15,0.2,1};
            colorBackgroundDisabled[]= {0,0,0,0.5};
            colorFocused[]           = {0.15,0.15,0.2,1};
            colorBorder[]            = {0,0,0,1};
            colorShadow[]            = {0,0,0,0};
        };
        class CancelButton: WBK_RscButton
        {
            idc = 4203;
            text = "Cancel";
            x = 0.505 * safezoneW + safezoneX;
            y = 0.735 * safezoneH + safezoneY;
            w = 0.19 * safezoneW;
            h = 0.044 * safezoneH;
            action = "closeDialog 0;";
            font = "PuristaMedium";
            sizeEx = "0.023 / (getResolution select 5)";
            colorText[] = {1,1,1,1};
            colorBackground[]        = {0,0,0,1};
            colorBackgroundActive[]  = {0.15,0.15,0.2,1};
            colorBackgroundDisabled[]= {0,0,0,0.5};
            colorFocused[]           = {0.15,0.15,0.2,1};
            colorBorder[]            = {0,0,0,1};
            colorShadow[]            = {0,0,0,0};
        };
    };
};
class WBK_KITArsenalAlike
{
	idd = 2000;
	movingenable = false;
	onLoad = "[] spawn {call FST_KitMenuUpdateKits;};";
	class controls
	{
		class frame_1: WBK_Box
		{
			idc = 1800;
			x = "-0.325 * safezoneW + safezoneX";
			y = "-0.00599999 * safezoneH + safezoneY";
			w = "1.52109 * safezoneW";
			h = "0.066 * safezoneH";
			colorText[] = {1,1,1,1};
			colorBackground[] = {0,0,0,0.8};
			font = "PuristaMedium";
			onLBSelChanged = "";
			onLBDblClick = "";
		};
		class frame_2: WBK_Box
		{
			idc = 1801;
			x = "-0.227031 * safezoneW + safezoneX";
			y = "0.94 * safezoneH + safezoneY";
			w = "1.52109 * safezoneW";
			h = "0.066 * safezoneH";
			colorText[] = {1,1,1,1};
			colorBackground[] = {0,0,0,0.8};
			font = "PuristaMedium";
			onLBSelChanged = "";
			onLBDblClick = "";
		};
		class SwitchButtonPic: WBK_RscActiveText
		{
			idc = 1603;
			style = 48;
			text = "\41st_KitMenu\data\P2_base_helmet.paa";
			x = "0.0101562 * safezoneW + safezoneX + (0.159844 * safezoneW) / 2 - (0.062 * safezoneH) / 2";
			y = "0.065 * safezoneH + safezoneY";
			w = "0.062 * safezoneH";
			h = "0.080 * safezoneH";
			tooltip = "Switch Kit Category";
			onMouseButtonDown = "call FST_ToggleKitCategory;";
			onMouseEnter = "(_this select 0) ctrlSetPosition [ctrlPosition (_this select 0) select 0, ctrlPosition (_this select 0) select 1, 0.072 * safezoneH, 0.093 * safezoneH]; (_this select 0) ctrlCommit 0.07;";
			onMouseExit  = "(_this select 0) ctrlSetPosition [ctrlPosition (_this select 0) select 0, ctrlPosition (_this select 0) select 1, 0.062 * safezoneH, 0.080 * safezoneH]; (_this select 0) ctrlCommit 0.07;";
		};
		class RscListbox_1500: WBK_RscListBox
		{
			idc = 1732;
			x = "0.0101562 * safezoneW + safezoneX";
			y = "0.160 * safezoneH + safezoneY";
			w = "0.159844 * safezoneW";
			h = "0.750 * safezoneH";
			colorText[] = {1,1,1,1};
			colorBackground[] = {0,0,0,0.5};
			font = "PuristaMedium";
			onLBSelChanged = "_this call Wbk_AssignKit";
			onLBDblClick = "";
		};
		class RscListbox_1501: WBK_RscListBox
		{
			idc = 1731;
			x = "0.185469 * safezoneW + safezoneX";
			y = "0.148 * safezoneH + safezoneY";
			w = "0.159844 * safezoneW";
			h = "0.781 * safezoneH";
			colorText[] = {1,1,1,1};
			colorBackground[] = {0,0,0,0.5};
			font = "PuristaMedium";
			onLBSelChanged = "_this call Wbk_AssignAditionalGear";
			onLBDblClick = "";
		};
		class variations_of_a_kit: WBK_Box
		{
			idc = 1000;
			text = "Additional weapons and equipment";
			x = "0.180312 * safezoneW + safezoneX";
			y = "0.093 * safezoneH + safezoneY";
			w = "0.170156 * safezoneW";
			h = "0.044 * safezoneH";
			colorText[] = {1,1,1,1};
			colorBackground[] = {0,0,0,0.5};
			font = "PuristaMedium";
			sizeEx = "0.023 / (getResolution select 5)";
		};
		class insideofa_of_a_kit: WBK_Box
		{
			idc = 1300;
			text = "Current loadout and traits";
			x = "0.649532 * safezoneW + safezoneX";
			y = "0.181 * safezoneH + safezoneY";
			w = "0.257813 * safezoneW";
			h = "0.044 * safezoneH";
			colorText[] = {1,1,1,1};
			colorBackground[] = {0,0,0,0.5};
			font = "PuristaMedium";
			sizeEx = "0.023 / (getResolution select 5)";
		};
		class Listbox_StuffOfAPlayer: WBK_RscListBox
		{
			idc = 1733;
			x = "0.654688 * safezoneW + safezoneX";
			y = "0.236 * safezoneH + safezoneY";
			w = "0.2475 * safezoneW";
			h = "0.627 * safezoneH";
			colorText[] = {1,1,1,1};
			colorBackground[] = {0,0,0,0.5};
			font = "PuristaMedium";
			onLBSelChanged = "";
			onLBDblClick = "";
		};
		class CustomsMenuButton
		{
			idc = 1600;
			type = 1;
			style = 2;
			text = "Limited arsenal";
			font = "PuristaMedium";
			sizeEx = "0.023 / (getResolution select 5)";
			x = "0.454 * safezoneW + safezoneX";
			y = "0.85 * safezoneH + safezoneY";
			w = "0.15 * safezoneW";
			h = "0.04 * safezoneH";
			action = "createDialog 'FST_CustomsOverlay';";
			colorText[] = {1, 1, 1, 1};
			colorDisabled[] = {0.5, 0.5, 0.5, 1};
			colorBackground[]        = {0, 0, 0, 1};
			colorBackgroundActive[]  = {0.15, 0.15, 0.2, 1};
			colorBackgroundDisabled[]= {0, 0, 0, 0.5};
			colorFocused[]           = {0.15, 0.15, 0.2, 1};
			colorShadow[]            = {0, 0, 0, 0};
			colorBorder[]            = {0, 0, 0, 1};
			soundEnter[]  = {"\A3\ui_f\data\sound\RscButton\soundEnter", 0.09, 1};
			soundPush[]   = {"\A3\ui_f\data\sound\RscButton\soundPush", 0.09, 1};
			soundClick[]  = {"\A3\ui_f\data\sound\RscButton\soundClick", 0.09, 1};
			soundEscape[] = {"\A3\ui_f\data\sound\RscButton\soundEscape", 0.09, 1};
			offsetX = 0;
			offsetY = 0;
			offsetPressedX = 0;
			offsetPressedY = 0;
			borderSize = 0;
		};
		class Frame_Preset_Woodland: RscFrame
		{
			idc = 2610;
			colorText[] = {1,1,1,1};
			w = "0.042 * safezoneH + (3 * pixelW)";
			h = "0.042 * safezoneH + (3 * pixelH)";
			x = "((0.454 * safezoneW + safezoneX) + (0.15 * safezoneW)/2 - ((5 * (0.042 * safezoneH)) + (4 * (0.007 * safezoneW)))/2) - (1.5 * pixelW)";
			y = "(0.85 * safezoneH + safezoneY) - (0.042 * safezoneH) - (0.012 * safezoneH) - (1.5 * pixelH)";
		};
		class Frame_Preset_Desert: RscFrame
		{
			idc = 2611;
			colorText[] = {1,1,1,1};
			w = "0.042 * safezoneH + (3 * pixelW)";
			h = "0.042 * safezoneH + (3 * pixelH)";
			x = "((0.454 * safezoneW + safezoneX) + (0.15 * safezoneW)/2 - ((5 * (0.042 * safezoneH)) + (4 * (0.007 * safezoneW)))/2) + 1 * ((0.042 * safezoneH) + (0.007 * safezoneW)) - (1.5 * pixelW)";
			y = "(0.85 * safezoneH + safezoneY) - (0.042 * safezoneH) - (0.012 * safezoneH) - (1.5 * pixelH)";
		};
		class Frame_Preset_Urban: RscFrame
		{
			idc = 2612;
			colorText[] = {1,1,1,1};
			w = "0.042 * safezoneH + (3 * pixelW)";
			h = "0.042 * safezoneH + (3 * pixelH)";
			x = "((0.454 * safezoneW + safezoneX) + (0.15 * safezoneW)/2 - ((5 * (0.042 * safezoneH)) + (4 * (0.007 * safezoneW)))/2) + 2 * ((0.042 * safezoneH) + (0.007 * safezoneW)) - (1.5 * pixelW)";
			y = "(0.85 * safezoneH + safezoneY) - (0.042 * safezoneH) - (0.012 * safezoneH) - (1.5 * pixelH)";
		};
		class Frame_Preset_Midnight: RscFrame
		{
			idc = 2613;
			colorText[] = {1,1,1,1};
			w = "0.042 * safezoneH + (3 * pixelW)";
			h = "0.042 * safezoneH + (3 * pixelH)";
			x = "((0.454 * safezoneW + safezoneX) + (0.15 * safezoneW)/2 - ((5 * (0.042 * safezoneH)) + (4 * (0.007 * safezoneW)))/2) + 3 * ((0.042 * safezoneH) + (0.007 * safezoneW)) - (1.5 * pixelW)";
			y = "(0.85 * safezoneH + safezoneY) - (0.042 * safezoneH) - (0.012 * safezoneH) - (1.5 * pixelH)";
		};
		class Frame_Jumppack: RscFrame
		{
			idc = 2614;
			colorText[] = {1,1,1,1};
			w = "0.042 * safezoneH + (3 * pixelW)";
			h = "0.042 * safezoneH + (3 * pixelH)";
			x = "((0.454 * safezoneW + safezoneX) + (0.15 * safezoneW)/2 - ((5 * (0.042 * safezoneH)) + (4 * (0.007 * safezoneW)))/2) + 4 * ((0.042 * safezoneH) + (0.007 * safezoneW)) - (1.5 * pixelW)";
			y = "(0.85 * safezoneH + safezoneY) - (0.042 * safezoneH) - (0.012 * safezoneH) - (1.5 * pixelH)";
		};

		class Btn_Preset_Woodland: WBK_RscActiveText
		{
			idc = 1610;
			style = 48; text = "\41st_KitMenu\data\Woodland.paa"; tooltip = "Woodland";
			w = "0.042 * safezoneH"; h = "0.042 * safezoneH";
			x = "((0.454 * safezoneW + safezoneX) + (0.15 * safezoneW)/2 - ((5 * (0.042 * safezoneH)) + (4 * (0.007 * safezoneW)))/2) + 0 * ((0.042 * safezoneH) + (0.007 * safezoneW))";
			y = "(0.85 * safezoneH + safezoneY) - (0.042 * safezoneH) - (0.012 * safezoneH)";
			color[] = {1,1,1,1}; colorActive[] = {1,1,1,1}; colorDisabled[] = {1,1,1,1};
			onMouseButtonDown = "['Woodland'] call FST_ApplyCamoPreset;";
		};
		class Btn_Preset_Desert: WBK_RscActiveText
		{
			idc = 1611;
			style = 48; text = "\41st_KitMenu\data\Desert.paa"; tooltip = "Desert";
			w = "0.042 * safezoneH"; h = "0.042 * safezoneH";
			x = "((0.454 * safezoneW + safezoneX) + (0.15 * safezoneW)/2 - ((5 * (0.042 * safezoneH)) + (4 * (0.007 * safezoneW)))/2) + 1 * ((0.042 * safezoneH) + (0.007 * safezoneW))";
			y = "(0.85 * safezoneH + safezoneY) - (0.042 * safezoneH) - (0.012 * safezoneH)";
			color[] = {1,1,1,1}; colorActive[] = {1,1,1,1}; colorDisabled[] = {1,1,1,1};
			onMouseButtonDown = "['Desert'] call FST_ApplyCamoPreset;";
		};
		class Btn_Preset_Urban: WBK_RscActiveText
		{
			idc = 1612;
			style = 48; text = "\41st_KitMenu\data\Urban.paa"; tooltip = "Urban";
			w = "0.042 * safezoneH"; h = "0.042 * safezoneH";
			x = "((0.454 * safezoneW + safezoneX) + (0.15 * safezoneW)/2 - ((5 * (0.042 * safezoneH)) + (4 * (0.007 * safezoneW)))/2) + 2 * ((0.042 * safezoneH) + (0.007 * safezoneW))";
			y = "(0.85 * safezoneH + safezoneY) - (0.042 * safezoneH) - (0.012 * safezoneH)";
			color[] = {1,1,1,1}; colorActive[] = {1,1,1,1}; colorDisabled[] = {1,1,1,1};
			onMouseButtonDown = "['Urban'] call FST_ApplyCamoPreset;";
		};
		class Btn_Preset_Midnight: WBK_RscActiveText
		{
			idc = 1613;
			style = 48; text = "\41st_KitMenu\data\Midnight.paa"; tooltip = "Midnight";
			w = "0.042 * safezoneH"; h = "0.042 * safezoneH";
			x = "((0.454 * safezoneW + safezoneX) + (0.15 * safezoneW)/2 - ((5 * (0.042 * safezoneH)) + (4 * (0.007 * safezoneW)))/2) + 3 * ((0.042 * safezoneH) + (0.007 * safezoneW))";
			y = "(0.85 * safezoneH + safezoneY) - (0.042 * safezoneH) - (0.012 * safezoneH)";
			color[] = {1,1,1,1}; colorActive[] = {1,1,1,1}; colorDisabled[] = {1,1,1,1};
			onMouseButtonDown = "['Midnight'] call FST_ApplyCamoPreset;";
		};
			class Btn_Jumppack: WBK_RscActiveText
			{
				idc = 1614;
				style = 48;
				text = "\41st_KitMenu\data\jumppack.paa";
				tooltip = "Toggle Jumppack";
				w = "0.042 * safezoneH"; 
				h = "0.042 * safezoneH";
				x = "((0.454 * safezoneW + safezoneX) + (0.15 * safezoneW)/2 - ((5 * (0.042 * safezoneH)) + (4 * (0.007 * safezoneW)))/2) + 4 * ((0.042 * safezoneH) + (0.007 * safezoneW))";
				y = "(0.85 * safezoneH + safezoneY) - (0.042 * safezoneH) - (0.012 * safezoneH)";
				color[] = {1,1,1,1}; 
				colorActive[] = {1,1,1,1}; 
				colorDisabled[] = {1,1,1,1};
				onMouseButtonDown = "[] call FST_fnc_toggleJumppack;";
			};
	};
};
class FST_CustomsCategoryButton: WBK_RscButton
{
	type = 1;
	style = 2;

	font = "PuristaMedium";
	sizeEx = "0.018 / (getResolution select 5)";

	colorText[] = {1,1,1,1};
	colorDisabled[] = {0.5,0.5,0.5,1};

	colorBackground[] = {0,0,0,0.75};
	colorBackgroundActive[] = {0.15,0.15,0.2,1};
	colorBackgroundDisabled[] = {0,0,0,0.5};
	colorFocused[] = {0.15,0.15,0.2,1};

	colorShadow[] = {0,0,0,0};
	colorBorder[] = {0,0,0,1};

	offsetX = 0;
	offsetY = 0;
	offsetPressedX = 0;
	offsetPressedY = 0;
	borderSize = 0;
};
class FST_CustomsOverlay
{
	idd = 4100;
	movingEnable = false;
	enableSimulation = true;
	onLoad = "[] spawn { uiSleep 0.1; call compile preprocessFileLineNumbers '\41st_KitMenu\helmet_overlay_onLoad.sqf'; };";

	onUnload = "uiNamespace setVariable ['FST_HelmetOverlay_Display', displayNull];";
	class controlsBackground
	{
		class ClickCatcher
		{
			idc = 4101;
			type = 0;
			style = 0;
			x = safeZoneX;
			y = safeZoneY;
			w = safeZoneW;
			h = safeZoneH;
			colorBackground[] = {0,0,0,0.01};
			colorText[] = {0,0,0,0};
			font = "TahomaB";
			sizeEx = 0;
			text = "";
			onMouseButtonDown = "closeDialog 0;";
		};
	};

	class controls
	{
		class FST_Btn_Helmets: FST_CustomsCategoryButton
		{
			idc = 4201;
			text = "Helmets";
			x = "(0.30 * safezoneW + safezoneX) + 0 * ( ((0.40 * safezoneW) - (5 * (0.006 * safezoneW))) / 6 + (0.006 * safezoneW) )";
			y = "0.20 * safezoneH + safezoneY";
			w = "((0.40 * safezoneW) - (5 * (0.006 * safezoneW))) / 6";
			h = "0.035 * safezoneH";
			tooltip = "Show helmets";
		};
		class FST_Btn_NVGs: FST_CustomsCategoryButton
		{
			idc = 4206;
			text = "NVGs";
			x = "(0.30 * safezoneW + safezoneX) + 1 * ( ((0.40 * safezoneW) - (5 * (0.006 * safezoneW))) / 6 + (0.006 * safezoneW) )";
			y = "0.20 * safezoneH + safezoneY";
			w = "((0.40 * safezoneW) - (5 * (0.006 * safezoneW))) / 6";
			h = "0.035 * safezoneH";
			tooltip = "Show night vision";
		};
		class FST_Btn_Facewear: FST_CustomsCategoryButton
		{
			idc = 4202;
			text = "Facewear";
			x = "(0.30 * safezoneW + safezoneX) + 2 * ( ((0.40 * safezoneW) - (5 * (0.006 * safezoneW))) / 6 + (0.006 * safezoneW) )";
			y = "0.20 * safezoneH + safezoneY";
			w = "((0.40 * safezoneW) - (5 * (0.006 * safezoneW))) / 6";
			h = "0.035 * safezoneH";
			tooltip = "Show masks & goggles";
		};
		class FST_Btn_Vests: FST_CustomsCategoryButton
		{
			idc = 4203;
			text = "Vests";
			x = "(0.30 * safezoneW + safezoneX) + 3 * ( ((0.40 * safezoneW) - (5 * (0.006 * safezoneW))) / 6 + (0.006 * safezoneW) )";
			y = "0.20 * safezoneH + safezoneY";
			w = "((0.40 * safezoneW) - (5 * (0.006 * safezoneW))) / 6";
			h = "0.035 * safezoneH";
			tooltip = "Show vests";
		};
		class FST_Btn_Uniforms: FST_CustomsCategoryButton
		{
			idc = 4204;
			text = "Uniforms";
			x = "(0.30 * safezoneW + safezoneX) + 4 * ( ((0.40 * safezoneW) - (5 * (0.006 * safezoneW))) / 6 + (0.006 * safezoneW) )";
			y = "0.20 * safezoneH + safezoneY";
			w = "((0.40 * safezoneW) - (5 * (0.006 * safezoneW))) / 6";
			h = "0.035 * safezoneH";
			tooltip = "Show uniforms";
		};
		class FST_Btn_Backpacks: FST_CustomsCategoryButton
		{
			idc = 4205;
			text = "Backpacks";
			x = "(0.30 * safezoneW + safezoneX) + 5 * ( ((0.40 * safezoneW) - (5 * (0.006 * safezoneW))) / 6 + (0.006 * safezoneW) )";
			y = "0.20 * safezoneH + safezoneY";
			w = "((0.40 * safezoneW) - (5 * (0.006 * safezoneW))) / 6";
			h = "0.035 * safezoneH";
			tooltip = "Show backpacks";
		};
		class HelmetSearchInput
		{
			idc = 4103;
			type = 2;
			style = 0;

			x = 0.30 * safezoneW + safezoneX;
			y = 0.25 * safezoneH + safezoneY;
			w = 0.40 * safezoneW;
			h = 0.04 * safezoneH;

			text = "";
			font = "PuristaMedium";
			sizeEx = "0.020 / (getResolution select 5)";
			shadow = 0;

			colorText[] = {1,1,1,1};
			colorBackground[] = {0,0,0,0.5};
			colorDisabled[] = {0.5,0.5,0.5,1};
			colorSelection[] = {0.95,0.95,0.95,0.25};

			autocomplete = "";
			canModify = 1;

			onKeyUp = "[] spawn FST_fnc_filterHelmets;";
		};
		class HelmetList: WBK_RscListBox
		{
			idc = 4102;
			style = 0;
			x = 0.30 * safezoneW + safezoneX;
			y = 0.30 * safezoneH + safezoneY;
			w = 0.40 * safezoneW;
			h = 0.45 * safezoneH;
			onLBSelChanged = "_this call FST_fnc_selectHelmet;";
		};
	};
};
class CfgFactionClasses
{
	class FST_41st_KitModules
	{
		displayName = "[41st] Kit Menu";
		priority = 2;
		side = 7;
	};
};

class CfgVehicles
{
	class Logic;

	class Module_F: Logic
	{
		class AttributesBase;
		class ModuleDescription;
	};

	class FST_Module_SpawnKitLocker_Base: Module_F
	{
		author = "41st";
		category = "FST_41st_KitModules";
		displayName = "Spawn Kit Locker";

		scope = 1;
		scopeCurator = 1;

		function = "FST_fnc_moduleSpawnKitLocker";
		functionPriority = 1;

		isGlobal = 1;
		isTriggerActivated = 0;
		isDisposable = 1;
		curatorCanAttach = 0;

		FST_KitSet = "current";

		class ModuleDescription: ModuleDescription
		{
			description = "Spawns an OPTRE locker and turns it into a 41st kit menu.";
		};
	};

	class FST_Module_SpawnKitLocker_Current: FST_Module_SpawnKitLocker_Base
	{
		scope = 2;
		scopeCurator = 2;
		displayName = "Spawn Current Kit Locker";
		FST_KitSet = "current";
	};

	class FST_Module_SpawnKitLocker_Snow: FST_Module_SpawnKitLocker_Base
	{
		scope = 2;
		scopeCurator = 2;
		displayName = "Spawn Snow Kit Locker";
		FST_KitSet = "snow";
	};

	class FST_Module_SpawnKitLocker_P1: FST_Module_SpawnKitLocker_Base
	{
		scope = 2;
		scopeCurator = 2;
		displayName = "Spawn P1 Kit Locker";
		FST_KitSet = "p1";
	};

	class FST_Module_SpawnKitLocker_Radiation: FST_Module_SpawnKitLocker_Base
	{
		scope = 2;
		scopeCurator = 2;
		displayName = "Spawn Radiation Kit Locker";
		FST_KitSet = "radiation";
	};

	// Whiteout locker
	class FST_Module_SpawnKitLocker_Whiteout: FST_Module_SpawnKitLocker_Base
	{
		scope = 2;
		scopeCurator = 2;
		displayName = "Spawn Whiteout Locker Kit";
		FST_KitSet = "whiteout";
	};
};
class Extended_PreInit_EventHandlers
{
	class WBK_Project_KitMenu_PreInit
	{
		init = "call compile preprocessFileLineNumbers '\41st_KitMenu\XEN_PreInit.sqf'";
	};
};
class Extended_PostInit_EventHandlers
{
	class FST_KitMenu_PostInit
	{
		init = "call compile preprocessFileLineNumbers '\41st_KitMenu\XEH_postInit.sqf'";
	};
};
class cfgMods
{
	author = "WebKnight";
	timepacked = "1723919282";
};
