// ---- Base Controls ----
class BUZZ_Christmas_RscText
{
	type=0;
	idc=-1;
	style=0;
	x=0;
	y=0;
	w=0;
	h=0;
	font="RobotoCondensed";
	sizeEx="0.024 * (safezoneH min (safezoneW / 1.3))";
	text="";
	shadow=0;
	colorText[]={1,1,1,1};
	colorBackground[]={0,0,0,0};
};
class BUZZ_Christmas_RscTitle: BUZZ_Christmas_RscText
{
	style=2;
	font="RobotoCondensedBold";
	sizeEx="0.042 * (safezoneH min (safezoneW / 1.3))";
};
class BUZZ_Christmas_RscCardName: BUZZ_Christmas_RscText
{
	style=530;
	lineSpacing=1;
	sizeEx="0.019 * (safezoneH min (safezoneW / 1.3))";
};
class BUZZ_Christmas_RscPicture: BUZZ_Christmas_RscText
{
	style=2096;
	sizeEx=0;
};
class BUZZ_Christmas_RscStructuredText
{
	type=13;
	idc=-1;
	style=0;
	x=0;
	y=0;
	w=0;
	h=0;
	size="0.030 * (safezoneH min (safezoneW / 1.3))";
	text="";
	shadow=0;
	colorText[]={1,1,1,1};
	colorBackground[]={0,0,0,0};
	class Attributes
	{
		font="RobotoCondensed";
		color="#ffffff";
		align="center";
		shadow=0;
	};
};
class BUZZ_Christmas_RscButton
{
	type=1;
	idc=-1;
	style=2;
	x=0;
	y=0;
	w=0;
	h=0;
	font="RobotoCondensedBold";
	sizeEx="0.028 * (safezoneH min (safezoneW / 1.3))";
	text="";
	shadow=0;
	action="";
	colorText[]={1,1,1,1};
	colorDisabled[]={1,1,1,0.3};
	colorBackground[]={0.10,0.45,0.20,1};
	colorBackgroundActive[]={0.14,0.60,0.27,1};
	colorBackgroundDisabled[]={0.15,0.17,0.16,1};
	colorFocused[]={0.10,0.45,0.20,1};
	colorBorder[]={0,0,0,0};
	colorShadow[]={0,0,0,0};
	offsetX=0;
	offsetY=0;
	offsetPressedX=0;
	offsetPressedY=0;
	borderSize=0;
	soundEnter[]={"",0,1};
	soundPush[]={"",0,1};
	soundClick[]={"",0,1};
	soundEscape[]={"",0,1};
};
class BUZZ_Christmas_RscGroup
{
	type=15;
	idc=-1;
	style=16;
	x=0;
	y=0;
	w=0;
	h=0;
	shadow=0;
	class VScrollbar
	{
		width=0;
		color[]={1,1,1,0};
		autoScrollEnabled=0;
	};
	class HScrollbar
	{
		height=0;
		color[]={1,1,1,0};
	};
	class Controls {};
};
class BUZZ_Christmas_RscScrollGroup: BUZZ_Christmas_RscGroup
{
	class VScrollbar
	{
		width="0.012 * (safezoneH min (safezoneW / 1.3))";
		scrollSpeed=0.06;
		autoScrollEnabled=0;
		autoScrollSpeed=-1;
		autoScrollDelay=5;
		autoScrollRewind=0;
		color[]={1,1,1,0.6};
		colorActive[]={1,1,1,1};
		colorDisabled[]={1,1,1,0.3};
		shadow=0;
		thumb="\A3\ui_f\data\gui\cfg\scrollbar\thumb_ca.paa";
		arrowEmpty="\A3\ui_f\data\gui\cfg\scrollbar\arrowEmpty_ca.paa";
		arrowFull="\A3\ui_f\data\gui\cfg\scrollbar\arrowFull_ca.paa";
		border="\A3\ui_f\data\gui\cfg\scrollbar\border_ca.paa";
	};
};

// ---- Loot Crate Dialog ----
class BUZZ_Christmas_Dialog
{
	idd=41225;
	movingEnable=0;
	enableSimulation=1;
	class ControlsBackground
	{
		class Dim: BUZZ_Christmas_RscText
		{
			x="safezoneX";
			y="safezoneY";
			w="safezoneW";
			h="safezoneH";
			colorBackground[]={0,0,0,0.20};
		};
		class Panel: BUZZ_Christmas_RscText
		{
			x="safezoneX + safezoneW / 2 + (-0.58) * (safezoneH min (safezoneW / 1.3))";
			y="safezoneY + safezoneH / 2 + (-0.43) * (safezoneH min (safezoneW / 1.3))";
			w="1.16 * (safezoneH min (safezoneW / 1.3))";
			h="0.86 * (safezoneH min (safezoneW / 1.3))";
			colorBackground[]={0.06,0.08,0.09,0.55};
		};
		class StripeRed: BUZZ_Christmas_RscText
		{
			x="safezoneX + safezoneW / 2 + (-0.58) * (safezoneH min (safezoneW / 1.3))";
			y="safezoneY + safezoneH / 2 + (-0.43) * (safezoneH min (safezoneW / 1.3))";
			w="0.58 * (safezoneH min (safezoneW / 1.3))";
			h="0.008 * (safezoneH min (safezoneW / 1.3))";
			colorBackground[]={0.75,0.10,0.12,1};
		};
		class StripeGreen: BUZZ_Christmas_RscText
		{
			x="safezoneX + safezoneW / 2 + (0) * (safezoneH min (safezoneW / 1.3))";
			y="safezoneY + safezoneH / 2 + (-0.43) * (safezoneH min (safezoneW / 1.3))";
			w="0.58 * (safezoneH min (safezoneW / 1.3))";
			h="0.008 * (safezoneH min (safezoneW / 1.3))";
			colorBackground[]={0.10,0.45,0.20,1};
		};
		class ReelBack: BUZZ_Christmas_RscText
		{
			x="safezoneX + safezoneW / 2 + (-0.55) * (safezoneH min (safezoneW / 1.3))";
			y="safezoneY + safezoneH / 2 + (-0.31) * (safezoneH min (safezoneW / 1.3))";
			w="1.1 * (safezoneH min (safezoneW / 1.3))";
			h="0.22 * (safezoneH min (safezoneW / 1.3))";
			colorBackground[]={0.02,0.03,0.04,0.45};
		};
		class ContentsLabel: BUZZ_Christmas_RscText
		{
			x="safezoneX + safezoneW / 2 + (-0.55) * (safezoneH min (safezoneW / 1.3))";
			y="safezoneY + safezoneH / 2 + (0) * (safezoneH min (safezoneW / 1.3))";
			w="1.1 * (safezoneH min (safezoneW / 1.3))";
			h="0.03 * (safezoneH min (safezoneW / 1.3))";
			text="THIS CRATE MAY CONTAIN";
			colorText[]={1,1,1,0.55};
		};
	};
	class Controls
	{
		class Title: BUZZ_Christmas_RscTitle
		{
			idc=100;
			x="safezoneX + safezoneW / 2 + (-0.55) * (safezoneH min (safezoneW / 1.3))";
			y="safezoneY + safezoneH / 2 + (-0.405) * (safezoneH min (safezoneW / 1.3))";
			w="1.1 * (safezoneH min (safezoneW / 1.3))";
			h="0.07 * (safezoneH min (safezoneW / 1.3))";
		};
		class Reel: BUZZ_Christmas_RscGroup
		{
			idc=101;
			x="safezoneX + safezoneW / 2 + (-0.55) * (safezoneH min (safezoneW / 1.3))";
			y="safezoneY + safezoneH / 2 + (-0.31) * (safezoneH min (safezoneW / 1.3))";
			w="1.1 * (safezoneH min (safezoneW / 1.3))";
			h="0.22 * (safezoneH min (safezoneW / 1.3))";
		};
		class Pointer: BUZZ_Christmas_RscText
		{
			idc=102;
			x="safezoneX + safezoneW / 2 + (-0.002) * (safezoneH min (safezoneW / 1.3))";
			y="safezoneY + safezoneH / 2 + (-0.32) * (safezoneH min (safezoneW / 1.3))";
			w="0.004 * (safezoneH min (safezoneW / 1.3))";
			h="0.24 * (safezoneH min (safezoneW / 1.3))";
			colorBackground[]={1,0.80,0.15,1};
		};
		class Result: BUZZ_Christmas_RscStructuredText
		{
			idc=103;
			x="safezoneX + safezoneW / 2 + (-0.55) * (safezoneH min (safezoneW / 1.3))";
			y="safezoneY + safezoneH / 2 + (-0.075) * (safezoneH min (safezoneW / 1.3))";
			w="1.1 * (safezoneH min (safezoneW / 1.3))";
			h="0.07 * (safezoneH min (safezoneW / 1.3))";
		};
		class Contents: BUZZ_Christmas_RscScrollGroup
		{
			idc=104;
			x="safezoneX + safezoneW / 2 + (-0.55) * (safezoneH min (safezoneW / 1.3))";
			y="safezoneY + safezoneH / 2 + (0.035) * (safezoneH min (safezoneW / 1.3))";
			w="1.1 * (safezoneH min (safezoneW / 1.3))";
			h="0.3 * (safezoneH min (safezoneW / 1.3))";
		};
		class Open: BUZZ_Christmas_RscButton
		{
			idc=105;
			x="safezoneX + safezoneW / 2 + (-0.27) * (safezoneH min (safezoneW / 1.3))";
			y="safezoneY + safezoneH / 2 + (0.355) * (safezoneH min (safezoneW / 1.3))";
			w="0.3 * (safezoneH min (safezoneW / 1.3))";
			h="0.055 * (safezoneH min (safezoneW / 1.3))";
			text="OPEN CRATE";
		};
		class Close: BUZZ_Christmas_RscButton
		{
			idc=106;
			x="safezoneX + safezoneW / 2 + (0.05) * (safezoneH min (safezoneW / 1.3))";
			y="safezoneY + safezoneH / 2 + (0.355) * (safezoneH min (safezoneW / 1.3))";
			w="0.22 * (safezoneH min (safezoneW / 1.3))";
			h="0.055 * (safezoneH min (safezoneW / 1.3))";
			text="CLOSE";
			colorBackground[]={0.40,0.09,0.10,1};
			colorBackgroundActive[]={0.60,0.13,0.15,1};
			colorFocused[]={0.40,0.09,0.10,1};
		};
	};
};
