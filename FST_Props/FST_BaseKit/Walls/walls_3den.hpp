// Snapping for the 41st base walls and base kit inside the Eden Editor
class CfgFunctions
{
	class FST_BaseWalls
	{
		tag="FST";
		class Walls
		{
			file="41st_Props\Walls\functions";
			class wallSnapQueue {};
			class wallSnap {};
			class wallSnapToggle {};
			class wallLights {};
		};
		class Kit
		{
			file="41st_Props\BaseKit\functions";
			class kitSnapQueue {};
			class kitSnap {};
			class kitDoor {};
			class kitDisplay {};
			class kitArsenal {};
			class kitLights {};
		};
	};
};
class Cfg3DEN
{
	class EventHandlers
	{
		class FST_BaseWalls
		{
			OnEntityDragged="_this call FST_fnc_wallSnapQueue";
			OnEditableEntityAdded="_this call FST_fnc_wallSnapQueue";
		};
		class FST_BaseKit
		{
			OnEntityDragged="_this call FST_fnc_kitSnapQueue";
			OnEditableEntityAdded="_this call FST_fnc_kitSnapQueue";
		};
	};
};
class ctrlMenuStrip;
class Display3DEN
{
	class Controls
	{
		class MenuStrip: ctrlMenuStrip
		{
			class Items
			{
				class Tools
				{
					items[]+=
					{
						"FST_WallSnapToggle"
					};
				};
				class FST_WallSnapToggle
				{
					text="[41st] Base building snapping on/off";
					action="call FST_fnc_wallSnapToggle";
				};
			};
		};
	};
};
