	////////////////////
	////BASE KIT////////
	////////////////////
	class FST_BaseKit_Base: House_F
	{
		author="41st";
		scope=0;
		scopeCurator=0;
		editorCategory="FST_Faction";
		editorSubcategory="FST_KitFurniture";
		icon="iconObject_1x1";
		placement="vertical";
		destrType="DestructNo";
		armor=5000;
		cost=1000;
		hiddenSelections[]=
		{
			"Camo1",
			"Camo2",
			"Camo3",
			"CamoLights",
			"CamoKit",
			"CamoWhite",
			"CamoScreen",
			"CamoScreen2",
			"CamoScreen3",
			"CamoHolo",
			"CamoHolo2",
			"CamoHolo3",
			"CamoShield",
			"CamoGlass"
		};
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		FST_kitLights[]={};
	};
	class FST_BaseKit_Lit_Base: FST_BaseKit_Base
	{
		class EventHandlers
		{
			init="_this call FST_fnc_kitLights";
		};
	};
	class FST_BaseKit_Screen_Base: FST_BaseKit_Base
	{
		FST_kitScreen="scr";
		class Attributes
		{
			class FST_Display
			{
				displayName="Display";
				tooltip="What the main screen of this prop shows.";
				property="FST_Display";
				control="Combo";
				expression="[_this,_value] call FST_fnc_kitDisplay";
				defaultValue="''";
				typeName="STRING";
				class Values
				{
					class Standard
					{
						name="Standard";
						value="";
						default=1;
					};
					class Radar
					{
						name="Radar";
						value="radar";
					};
					class Terrain
					{
						name="Terrain";
						value="terrain";
					};
					class Frequency
					{
						name="Frequency";
						value="frequency";
					};
					class Security
					{
						name="Security";
						value="security";
					};
					class Orbit
					{
						name="Orbit";
						value="orbit";
					};
					class Fleet
					{
						name="Fleet";
						value="fleet";
					};
					class Medical
					{
						name="Medical";
						value="medical";
					};
					class Power
					{
						name="Power";
						value="power";
					};
					class Comms
					{
						name="Comms";
						value="comms";
					};
					class Hangar
					{
						name="Hangar";
						value="hangar";
					};
					class Navigation
					{
						name="Navigation";
						value="navigation";
					};
					class Briefing
					{
						name="Briefing";
						value="briefing";
					};
					class Armoury
					{
						name="Armoury";
						value="armoury";
					};
				};
			};
		};
	};
	class FST_BaseKit_HoloScreen_Base: FST_BaseKit_Screen_Base
	{
		FST_kitScreen="hs";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_radar_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_terrain_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_frequency_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Arsenal_Base: FST_BaseKit_Base
	{
		FST_kitArsenal=0;   // 1 = the action is there unless it is switched off in the editor
		class Attributes
		{
			class FST_Arsenal
			{
				displayName="Open arsenal action";
				tooltip="Players can open the arsenal here. With ACE, items added to this object limit what they can take.";
				property="FST_Arsenal";
				control="Checkbox";
				expression="_this setVariable ['FST_kitArsenal',_value,true]";
				defaultValue="false";
				typeName="BOOL";
			};
		};
		class UserActions
		{
			class FST_OpenArsenal
			{
				displayName="Open Arsenal";
				displayNameDefault="";
				position="";
				radius=2.5;
				onlyForPlayer=1;
				priority=5;
				condition="alive player && {this getVariable ['FST_kitArsenal', getNumber (configOf this >> 'FST_kitArsenal') > 0]}";
				statement="[this] call FST_fnc_kitArsenal";
			};
		};
	};
	class FST_BaseKit_Locker_Base: FST_BaseKit_Arsenal_Base
	{
		FST_kitArsenal=1;
		class Attributes: Attributes
		{
			class FST_Arsenal: FST_Arsenal
			{
				defaultValue="true";
			};
		};
	};
	class FST_BaseKit_Building: FST_BaseKit_Base
	{
		editorSubcategory="FST_KitBuild";
		icon="iconObject_5x1";
		FST_kitGrid[]={0,0,0,4.2,2.5,2.5};
	};
	class FST_BaseKit_Door_Base: FST_BaseKit_Building
	{
		editorSubcategory="FST_KitDoors";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\Walls\data\fst_basewall_console_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		class AnimationSources
		{
			class Door_source
			{
				source="user";
				initPhase=0;
				animPeriod=1;
				sound="GenericDoorsSound";
				soundPosition="door_trigger";
			};
			class Console_source   // 1 while opening or open, 0 while closing or closed
			{
				source="user";
				initPhase=0;
				animPeriod=0.05;
			};
		};
	};
	class FST_BaseKit_HangarFront_Base: FST_BaseKit_Door_Base
	{
		editorSubcategory="FST_KitHangar";
		FST_kitPairs=1;   // both halves move together
	};
	class FST_BaseKit_Barrier_Base: FST_BaseKit_Base
	{
		class AnimationSources
		{
			class Door_source
			{
				source="user";
				initPhase=0;
				animPeriod=2;
			};
			class Console_source
			{
				source="user";
				initPhase=0;
				animPeriod=0.05;
			};
		};
	};
	class FST_BaseKit_Wall_2m5: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall (2.5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_wall_2m5.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_2m5.jpg";
		FST_kitGrid[]={1.25,0,0,4.2,1.25,0};
		mapSize=2.5;
	};
	class FST_BaseKit_Wall_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_wall_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		mapSize=5.0;
	};
	class FST_BaseKit_Wall_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall (10m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_wall_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_10m.jpg";
		FST_kitGrid[]={0,0,0,4.2,5,0};
		mapSize=10.0;
	};
	class FST_BaseKit_Wall_Window_2m5: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Window (2.5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_wall_window_2m5.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Window_2m5.jpg";
		FST_kitGrid[]={1.25,0,0,4.2,1.25,0};
		mapSize=2.5;
	};
	class FST_BaseKit_Wall_Window_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Window (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_wall_window_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Window_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		mapSize=5.0;
	};
	class FST_BaseKit_Wall_Window_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Window (10m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_wall_window_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Window_10m.jpg";
		FST_kitGrid[]={0,0,0,4.2,5,0};
		mapSize=10.0;
	};
	class FST_BaseKit_Wall_Slits_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Window Slits (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_wall_slits_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Slits_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		mapSize=5.0;
	};
	class FST_BaseKit_Wall_Glass_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Full Glass (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_wall_glass_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Glass_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		mapSize=5.0;
	};
	class FST_BaseKit_Wall_Half_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Half Wall (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_wall_half_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Half_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		mapSize=5.0;
	};
	class FST_BaseKit_Wall_Doorway_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Doorway (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_wall_doorway_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Doorway_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		mapSize=5.0;
	};
	class FST_BaseKit_Wall_Doorway_Wide_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Doorway Wide (10m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_wall_doorway_wide_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Doorway_Wide_10m.jpg";
		FST_kitGrid[]={0,0,0,4.2,5,0};
		mapSize=10.0;
	};
	class FST_BaseKit_Pillar: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Corner Pillar";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_pillar.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Pillar.jpg";
		FST_kitGrid[]={0,0,0,4.2,0,0};
		mapSize=0.4;
	};
	class FST_BaseKit_Column: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Round Support Column";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_column.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Column.jpg";
		FST_kitGrid[]={0,0,0,4.2,0,0};
		mapSize=0.7;
	};
	class FST_BaseKit_Floor_2m5: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor (2.5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_floor_2m5.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_2m5.jpg";
		FST_kitGrid[]={1.25,1.25,0,4.2,1.25,1.25};
		mapSize=2.5;
	};
	class FST_BaseKit_Floor_5m_2m5: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor (5x2.5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_floor_5m_2m5.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_5m_2m5.jpg";
		FST_kitGrid[]={0,1.25,0,4.2,2.5,1.25};
		mapSize=5.0;
	};
	class FST_BaseKit_Floor_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_floor_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,2.5};
		mapSize=5.0;
	};
	class FST_BaseKit_Floor_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor (10m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_floor_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_10m.jpg";
		FST_kitGrid[]={0,0,0,4.2,5,5};
		mapSize=10.0;
	};
	class FST_BaseKit_Floor_Stairwell_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor Stairwell Opening, Top Storey (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_floor_stairwell_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_Stairwell_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,2.5};
		mapSize=5.0;
	};
	class FST_BaseKit_Floor_Stairwell_Mid_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor Stairwell Opening, Stairs Continue Up (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_floor_stairwell_mid_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_Stairwell_Mid_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,2.5};
		mapSize=5.0;
	};
	class FST_BaseKit_Stairs_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Stairs (5m, one storey)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_stairs_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Stairs_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,1.25};
		mapSize=3.9;
	};
	class FST_BaseKit_Railing_2m5: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Railing (2.5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_railing_2m5.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Railing_2m5.jpg";
		FST_kitGrid[]={1.25,0,0,4.2,1.25,0};
		mapSize=2.5;
	};
	class FST_BaseKit_Railing_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Railing (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_railing_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Railing_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		mapSize=5.0;
	};
	class FST_BaseKit_Foundation_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Foundation (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_foundation_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Foundation_5m.jpg";
		FST_kitGrid[]={0,0,1,4.2,2.5,2.5};
		mapSize=5.0;
	};
	class FST_BaseKit_Foundation_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Foundation (10m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_foundation_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Foundation_10m.jpg";
		FST_kitGrid[]={0,0,1,4.2,5,5};
		mapSize=10.0;
	};
	class FST_BaseKit_Foundation_20m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Foundation (20m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_foundation_20m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Foundation_20m.jpg";
		FST_kitGrid[]={0,0,1,4.2,10,10};
		mapSize=20.0;
	};
	class FST_BaseKit_Foundation_Ramp_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Foundation Ramp (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_foundation_ramp_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Foundation_Ramp_5m.jpg";
		FST_kitGrid[]={0,0,1,4.2,2.5,2.5};
		mapSize=5.1;
	};
	class FST_BaseKit_Foundation_Ramp_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Foundation Ramp (10m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_foundation_ramp_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Foundation_Ramp_10m.jpg";
		FST_kitGrid[]={0,0,1,4.2,5,2.5};
		mapSize=10.1;
	};
	class FST_BaseKit_Foundation_Steps_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Foundation Steps (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_foundation_steps_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Foundation_Steps_5m.jpg";
		FST_kitGrid[]={0,1.25,1,4.2,2.5,1.25};
		mapSize=5.0;
	};
	class FST_BaseKit_Roof_Flat_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Flat (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_roof_flat_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Flat_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,2.5};
		mapSize=5.3;
	};
	class FST_BaseKit_Roof_Flat_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Flat (10m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_roof_flat_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Flat_10m.jpg";
		FST_kitGrid[]={0,0,0,4.2,5,5};
		mapSize=10.3;
	};
	class FST_BaseKit_Roof_Edge_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Edge (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_roof_edge_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Edge_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,2.5};
		mapSize=5.4;
	};
	class FST_BaseKit_Roof_Edge_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Edge (10m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_roof_edge_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Edge_10m.jpg";
		FST_kitGrid[]={0,0,0,4.2,5,5};
		mapSize=10.4;
	};
	class FST_BaseKit_Roof_Corner_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Corner (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_roof_corner_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Corner_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,2.5};
		mapSize=5.4;
	};
	class FST_BaseKit_Roof_Corner_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Corner (10m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_roof_corner_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Corner_10m.jpg";
		FST_kitGrid[]={0,0,0,4.2,5,5};
		mapSize=10.4;
	};
	class FST_BaseKit_Roof_Skylight_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Skylight (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_roof_skylight_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Skylight_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,2.5};
		mapSize=5.3;
	};
	class FST_BaseKit_Roof_Slope_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Slope (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_roof_slope_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Slope_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,2.5};
		mapSize=5.5;
	};
	class FST_BaseKit_Roof_Gable_5m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Gable Wall (5m)";
		editorSubcategory="FST_KitBuild";
		model="41st_Props\BaseKit\fst_basekit_roof_gable_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Gable_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		mapSize=5.0;
	};
	class FST_BaseKit_Door_Single_2m5: FST_BaseKit_Door_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Door Single (2.5m)";
		editorSubcategory="FST_KitDoors";
		model="41st_Props\BaseKit\fst_basekit_door_single_2m5.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Door_Single_2m5.jpg";
		FST_kitGrid[]={1.25,0,0,4.2,1.25,0};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=1;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Open Door";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Door";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="[this,0] call FST_fnc_kitDoor";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
		};
		mapSize=2.5;
	};
	class FST_BaseKit_Door_Single_5m: FST_BaseKit_Door_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Door Single (5m)";
		editorSubcategory="FST_KitDoors";
		model="41st_Props\BaseKit\fst_basekit_door_single_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Door_Single_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=1;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Open Door";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Door";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="[this,0] call FST_fnc_kitDoor";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
		};
		mapSize=5.0;
	};
	class FST_BaseKit_Door_Double_5m: FST_BaseKit_Door_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Door Double (5m)";
		editorSubcategory="FST_KitDoors";
		model="41st_Props\BaseKit\fst_basekit_door_double_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Door_Double_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=1.3;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Open Door";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Door";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="[this,0] call FST_fnc_kitDoor";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
		};
		mapSize=5.0;
	};
	class FST_BaseKit_Door_Blast_5m: FST_BaseKit_Door_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Door Blast (5m)";
		editorSubcategory="FST_KitDoors";
		model="41st_Props\BaseKit\fst_basekit_door_blast_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Door_Blast_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=2.2;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Open Door";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Door";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="[this,0] call FST_fnc_kitDoor";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
		};
		mapSize=5.0;
	};
	class FST_BaseKit_Door_Vehicle_10m: FST_BaseKit_Door_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Door Vehicle (10m)";
		editorSubcategory="FST_KitDoors";
		model="41st_Props\BaseKit\fst_basekit_door_vehicle_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Door_Vehicle_10m.jpg";
		FST_kitGrid[]={0,0,0,4.2,5,0};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=2.5;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Open Door";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Door";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="[this,0] call FST_fnc_kitDoor";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
		};
		mapSize=10.0;
	};
	class FST_BaseKit_Door_Shutter_5m: FST_BaseKit_Door_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Door Roller Shutter (5m)";
		editorSubcategory="FST_KitDoors";
		model="41st_Props\BaseKit\fst_basekit_door_shutter_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Door_Shutter_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=2;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Open Door";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Door";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="[this,0] call FST_fnc_kitDoor";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
		};
		mapSize=5.0;
	};
	class FST_BaseKit_Brig_Rayshield_5m: FST_BaseKit_Door_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Cell Ray Shield (5m)";
		editorSubcategory="FST_KitBrig";
		model="41st_Props\BaseKit\fst_basekit_brig_rayshield_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Brig_Rayshield_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=0.3;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Lower Ray Shield";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002 && {((this worldToModel (ASLToAGL getPosASL player)) select 1) < 0}";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Raise Ray Shield";
				condition="(this animationSourcePhase 'Door_source') > 0.998 && {((this worldToModel (ASLToAGL getPosASL player)) select 1) < 0}";
				statement="[this,0] call FST_fnc_kitDoor";
			};
		};
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\Walls\data\fst_basewall_console_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=5.0;
	};
	class FST_BaseKit_Brig_Rayshield_2m5: FST_BaseKit_Door_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Cell Ray Shield (2.5m)";
		editorSubcategory="FST_KitBrig";
		model="41st_Props\BaseKit\fst_basekit_brig_rayshield_2m5.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Brig_Rayshield_2m5.jpg";
		FST_kitGrid[]={1.25,0,0,4.2,1.25,0};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=0.3;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Lower Ray Shield";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002 && {((this worldToModel (ASLToAGL getPosASL player)) select 1) < 0}";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Raise Ray Shield";
				condition="(this animationSourcePhase 'Door_source') > 0.998 && {((this worldToModel (ASLToAGL getPosASL player)) select 1) < 0}";
				statement="[this,0] call FST_fnc_kitDoor";
			};
		};
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\Walls\data\fst_basewall_console_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=2.5;
	};
	class FST_BaseKit_Brig_Door_5m: FST_BaseKit_Door_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Cell Door Solid (5m)";
		editorSubcategory="FST_KitBrig";
		model="41st_Props\BaseKit\fst_basekit_brig_door_5m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Brig_Door_5m.jpg";
		FST_kitGrid[]={0,0,0,4.2,2.5,0};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=1.6;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Open Cell Door";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002 && {((this worldToModel (ASLToAGL getPosASL player)) select 1) < 0}";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Cell Door";
				condition="(this animationSourcePhase 'Door_source') > 0.998 && {((this worldToModel (ASLToAGL getPosASL player)) select 1) < 0}";
				statement="[this,0] call FST_fnc_kitDoor";
			};
		};
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\Walls\data\fst_basewall_console_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=5.0;
	};
	class FST_BaseKit_Hangar_Wall_Lower_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Wall Lower (10x15m)";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_wall_lower_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Wall_Lower_10m.jpg";
		FST_kitGrid[]={0,0,0,15,5,1.25};
		FST_kitSideWall=1;
		mapSize=10.0;
	};
	class FST_BaseKit_Hangar_Wall_Upper_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Wall Upper (10x15m)";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_wall_upper_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Wall_Upper_10m.jpg";
		FST_kitGrid[]={0,0,0,15,5,1.25};
		mapSize=10.0;
	};
	class FST_BaseKit_Hangar_Wall_Window_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Wall Upper Window (10x15m)";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_wall_window_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Wall_Window_10m.jpg";
		FST_kitGrid[]={0,0,0,15,5,1.25};
		mapSize=10.0;
	};
	class FST_BaseKit_Hangar_Wall_Doorway_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Wall Lower, fits a 5m door or wall (10x15m)";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_wall_doorway_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Wall_Doorway_10m.jpg";
		FST_kitGrid[]={0,0,0,15,5,1.25};
		FST_kitSideWall=1;
		mapSize=10.0;
	};
	class FST_BaseKit_Hangar_Corner_15m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Corner Column (15m)";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_corner_15m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Corner_15m.jpg";
		FST_kitGrid[]={0,0,0,15,1.25,1.25};
		mapSize=1.8;
	};
	class FST_BaseKit_Hangar_Roof_30m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Roof Span (30x10m)";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_roof_30m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Roof_30m.jpg";
		FST_kitGrid[]={0,0,0,15,15,5};
		mapSize=30.1;
	};
	class FST_BaseKit_Hangar_Roof_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Roof Span (10x10m)";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_roof_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Roof_10m.jpg";
		FST_kitGrid[]={0,0,0,15,5,5};
		mapSize=10.1;
	};
	class FST_BaseKit_Hangar_Roof_Edge_10m: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Roof Edge (10m)";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_roof_edge_10m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Roof_Edge_10m.jpg";
		FST_kitGrid[]={0,0,0,15,5,1.25};
		mapSize=10.0;
	};
	class FST_BaseKit_Hangar_Roof_Edge_Corner: FST_BaseKit_Building
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Roof Edge Corner";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_roof_edge_corner.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Roof_Edge_Corner.jpg";
		FST_kitGrid[]={0,0,0,15,1.25,1.25};
		mapSize=1.9;
	};
	class FST_BaseKit_Hangar_Front_Door_Right: FST_BaseKit_HangarFront_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Front Door, Right Half (30x45m)";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_front_door_right.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Front_Door_Right.jpg";
		FST_kitGrid[]={0,0,0,15,15,0};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=14;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Open Hangar Door";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Hangar Door";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="[this,0] call FST_fnc_kitDoor";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
		};
		FST_kitFront[]={15};
		mapSize=38.0;
	};
	class FST_BaseKit_Hangar_Front_Door_Left: FST_BaseKit_HangarFront_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Front Door, Left Half (30x45m)";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_front_door_left.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Front_Door_Left.jpg";
		FST_kitGrid[]={0,0,0,15,15,0};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=14;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Open Hangar Door";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Hangar Door";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="[this,0] call FST_fnc_kitDoor";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
		};
		FST_kitFront[]={-15};
		mapSize=38.0;
	};
	class FST_BaseKit_Hangar_Front_Shield_Right: FST_BaseKit_HangarFront_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Front Energy Field, Right Half (30x45m)";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_front_shield_right.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Front_Shield_Right.jpg";
		FST_kitGrid[]={0,0,0,15,15,0};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=0.4;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Switch Off Energy Field";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Switch On Energy Field";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="[this,0] call FST_fnc_kitDoor";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
		};
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\Walls\data\fst_basewall_console_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_field_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		FST_kitFront[]={15};
		mapSize=30.4;
	};
	class FST_BaseKit_Hangar_Front_Shield_Left: FST_BaseKit_HangarFront_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Front Energy Field, Left Half (30x45m)";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_front_shield_left.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Front_Shield_Left.jpg";
		FST_kitGrid[]={0,0,0,15,15,0};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=0.4;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Switch Off Energy Field";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Switch On Energy Field";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="[this,0] call FST_fnc_kitDoor";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
		};
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\Walls\data\fst_basewall_console_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_field_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		FST_kitFront[]={-15};
		mapSize=30.4;
	};
	class FST_BaseKit_Hangar_Front_Small_30m: FST_BaseKit_Door_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Front Small, Lift Door (30x15m)";
		editorSubcategory="FST_KitHangar";
		model="41st_Props\BaseKit\fst_basekit_hangar_front_small_30m.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Front_Small_30m.jpg";
		FST_kitGrid[]={0,0,0,15,15,1.25};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=7;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Open Hangar Door";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Hangar Door";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="[this,0] call FST_fnc_kitDoor";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
		};
		FST_kitFront[]={15,-15};
		mapSize=30.0;
	};
	class FST_BaseKit_Data_Terminal: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Data Terminal";
		editorSubcategory="FST_KitConsoles";
		model="41st_Props\BaseKit\fst_basekit_data_terminal.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Data_Terminal.jpg";
		mapSize=0.7;
	};
	class FST_BaseKit_Data_Terminal_Wall: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Data Terminal (Wall)";
		editorSubcategory="FST_KitConsoles";
		model="41st_Props\BaseKit\fst_basekit_data_terminal_wall.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Data_Terminal_Wall.jpg";
		mapSize=1.0;
	};
	class FST_BaseKit_Data_Terminal_Kiosk: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Data Terminal Large";
		editorSubcategory="FST_KitConsoles";
		model="41st_Props\BaseKit\fst_basekit_data_terminal_kiosk.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Data_Terminal_Kiosk.jpg";
		mapSize=1.5;
	};
	class FST_BaseKit_Data_Terminal_Holo: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Data Terminal (Hologram)";
		editorSubcategory="FST_KitConsoles";
		model="41st_Props\BaseKit\fst_basekit_data_terminal_holo.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Data_Terminal_Holo.jpg";
		mapSize=0.7;
	};
	class FST_BaseKit_Console_Desk: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Desk";
		editorSubcategory="FST_KitConsoles";
		model="41st_Props\BaseKit\fst_basekit_console_desk.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Desk.jpg";
		mapSize=1.5;
	};
	class FST_BaseKit_Console_Desk_Terrain: FST_BaseKit_Console_Desk
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Desk - Terrain";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Desk_Terrain.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Console_Desk_Frequency: FST_BaseKit_Console_Desk
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Desk - Frequency";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Desk_Frequency.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Console_Desk_Security: FST_BaseKit_Console_Desk
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Desk - Security";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Desk_Security.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_security_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Console_Desk_Orbit: FST_BaseKit_Console_Desk
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Desk - Orbit";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Desk_Orbit.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_orbit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Console_Desk_Fleet: FST_BaseKit_Console_Desk
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Desk - Fleet";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Desk_Fleet.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_fleet_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Console_Desk_Medical: FST_BaseKit_Console_Desk
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Desk - Medical";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Desk_Medical.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_medical_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Console_Desk_Power: FST_BaseKit_Console_Desk
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Desk - Power";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Desk_Power.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_power_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Console_Desk_Comms: FST_BaseKit_Console_Desk
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Desk - Comms";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Desk_Comms.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_comms_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Console_Desk_Hangar: FST_BaseKit_Console_Desk
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Desk - Hangar";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Desk_Hangar.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_hangar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Console_Desk_Navigation: FST_BaseKit_Console_Desk
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Desk - Navigation";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Desk_Navigation.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_navigation_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Console_Desk_Briefing: FST_BaseKit_Console_Desk
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Desk - Briefing";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Desk_Briefing.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_briefing_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Console_Desk_Armoury: FST_BaseKit_Console_Desk
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Desk - Armoury";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Desk_Armoury.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_armoury_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Console_Bank: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Console Bank (3 seats)";
		editorSubcategory="FST_KitConsoles";
		model="41st_Props\BaseKit\fst_basekit_console_bank.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Console_Bank.jpg";
		mapSize=4.7;
	};
	class FST_BaseKit_Display_Stand: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Display Stand";
		editorSubcategory="FST_KitConsoles";
		model="41st_Props\BaseKit\fst_basekit_display_stand.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Stand.jpg";
		mapSize=2.1;
	};
	class FST_BaseKit_Display_Wall: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Display (2x1m)";
		editorSubcategory="FST_KitConsoles";
		model="41st_Props\BaseKit\fst_basekit_display_wall.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall.jpg";
		mapSize=2.2;
	};
	class FST_BaseKit_Display_Wall_Terrain: FST_BaseKit_Display_Wall
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Display (2x1m) - Terrain";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall_Terrain.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Display_Wall_Frequency: FST_BaseKit_Display_Wall
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Display (2x1m) - Frequency";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall_Frequency.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Display_Wall_Security: FST_BaseKit_Display_Wall
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Display (2x1m) - Security";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall_Security.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_security_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Display_Wall_Orbit: FST_BaseKit_Display_Wall
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Display (2x1m) - Orbit";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall_Orbit.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_orbit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Display_Wall_Fleet: FST_BaseKit_Display_Wall
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Display (2x1m) - Fleet";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall_Fleet.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_fleet_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Display_Wall_Medical: FST_BaseKit_Display_Wall
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Display (2x1m) - Medical";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall_Medical.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_medical_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Display_Wall_Power: FST_BaseKit_Display_Wall
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Display (2x1m) - Power";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall_Power.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_power_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Display_Wall_Comms: FST_BaseKit_Display_Wall
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Display (2x1m) - Comms";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall_Comms.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_comms_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Display_Wall_Hangar: FST_BaseKit_Display_Wall
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Display (2x1m) - Hangar";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall_Hangar.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_hangar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Display_Wall_Navigation: FST_BaseKit_Display_Wall
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Display (2x1m) - Navigation";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall_Navigation.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_navigation_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Display_Wall_Briefing: FST_BaseKit_Display_Wall
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Display (2x1m) - Briefing";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall_Briefing.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_briefing_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Display_Wall_Armoury: FST_BaseKit_Display_Wall
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Display (2x1m) - Armoury";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall_Armoury.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_armoury_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Display_Wall_Large: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Tactical Display Wall (5x2.5m)";
		editorSubcategory="FST_KitConsoles";
		model="41st_Props\BaseKit\fst_basekit_display_wall_large.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Display_Wall_Large.jpg";
		mapSize=5.5;
	};
	class FST_BaseKit_Holo_Screen: FST_BaseKit_HoloScreen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen";
		editorSubcategory="FST_KitConsoles";
		model="41st_Props\BaseKit\fst_basekit_holo_screen.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen.jpg";
		mapSize=2.2;
	};
	class FST_BaseKit_Holo_Screen_Terrain: FST_BaseKit_Holo_Screen
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen - Terrain";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen_Terrain.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_terrain_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Holo_Screen_Frequency: FST_BaseKit_Holo_Screen
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen - Frequency";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen_Frequency.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_frequency_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Holo_Screen_Security: FST_BaseKit_Holo_Screen
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen - Security";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen_Security.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_security_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Holo_Screen_Orbit: FST_BaseKit_Holo_Screen
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen - Orbit";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen_Orbit.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_orbit_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Holo_Screen_Fleet: FST_BaseKit_Holo_Screen
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen - Fleet";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen_Fleet.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_fleet_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Holo_Screen_Medical: FST_BaseKit_Holo_Screen
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen - Medical";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen_Medical.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_medical_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Holo_Screen_Power: FST_BaseKit_Holo_Screen
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen - Power";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen_Power.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_power_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Holo_Screen_Comms: FST_BaseKit_Holo_Screen
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen - Comms";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen_Comms.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_comms_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Holo_Screen_Hangar: FST_BaseKit_Holo_Screen
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen - Hangar";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen_Hangar.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_hangar_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Holo_Screen_Navigation: FST_BaseKit_Holo_Screen
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen - Navigation";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen_Navigation.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_navigation_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Holo_Screen_Briefing: FST_BaseKit_Holo_Screen
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen - Briefing";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen_Briefing.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_briefing_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Holo_Screen_Armoury: FST_BaseKit_Holo_Screen
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen - Armoury";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen_Armoury.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_hs_armoury_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Holo_Screen_Curved: FST_BaseKit_HoloScreen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Screen Array";
		editorSubcategory="FST_KitConsoles";
		model="41st_Props\BaseKit\fst_basekit_holo_screen_curved.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holo_Screen_Curved.jpg";
		mapSize=1.1;
	};
	class FST_BaseKit_Server_Rack: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Server Rack";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_server_rack.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Server_Rack.jpg";
		mapSize=0.8;
	};
	class FST_BaseKit_Server_Rack_Row: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Server Rack Row";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_server_rack_row.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Server_Rack_Row.jpg";
		mapSize=2.5;
	};
	class FST_BaseKit_Comms_Set: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Field Comms Set";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_comms_set.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Comms_Set.jpg";
		mapSize=0.9;
	};
	class FST_BaseKit_Generator: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Power Generator";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_generator.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Generator.jpg";
		mapSize=2.2;
	};
	class FST_BaseKit_Power_Cells: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Power Cell Bank";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_power_cells.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Power_Cells.jpg";
		mapSize=1.4;
	};
	class FST_BaseKit_Junction_Box: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Junction Box";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_junction_box.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Junction_Box.jpg";
		mapSize=0.7;
	};
	class FST_BaseKit_Cable_Run: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor Cable Cover (2.5m)";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_cable_run.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Cable_Run.jpg";
		mapSize=2.5;
	};
	class FST_BaseKit_Monitor: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Desk Monitor";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_monitor.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Monitor.jpg";
		mapSize=0.7;
	};
	class FST_BaseKit_Datapad: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Datapad";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_datapad.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Datapad.jpg";
		mapSize=0.3;
	};
	class FST_BaseKit_Portable_Terminal: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Portable Terminal Case";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_portable_terminal.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Portable_Terminal.jpg";
		mapSize=0.7;
	};
	class FST_BaseKit_Light_Ceiling: FST_BaseKit_Lit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ceiling Light (hangs from z 0)";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_light_ceiling.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Light_Ceiling.jpg";
		FST_kitLights[]=
		{
			{0,0,-0.35,0.45,1}
		};
		mapSize=1.5;
	};
	class FST_BaseKit_Light_Wall: FST_BaseKit_Lit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Light";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_light_wall.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Light_Wall.jpg";
		FST_kitLights[]=
		{
			{0,-0.35,2.2,0.3,1}
		};
		mapSize=0.2;
	};
	class FST_BaseKit_Light_Floor: FST_BaseKit_Lit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor Lamp";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_light_floor.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Light_Floor.jpg";
		FST_kitLights[]=
		{
			{0,0,1.9,0.3,1}
		};
		mapSize=0.5;
	};
	class FST_BaseKit_Camera: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Security Camera (Wall)";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_camera.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Camera.jpg";
		mapSize=0.5;
	};
	class FST_BaseKit_Intercom: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Intercom";
		editorSubcategory="FST_KitElectronics";
		model="41st_Props\BaseKit\fst_basekit_intercom.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Intercom.jpg";
		mapSize=0.3;
	};
	class FST_BaseKit_Holotable: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Command Holotable (Map only)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable.jpg";
		mapSize=3.4;
	};
	class FST_BaseKit_Holotable_Terrain: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Command Holotable (Terrain)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_terrain.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Terrain.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=3.4;
	};
	class FST_BaseKit_Holotable_Planet: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Command Holotable (Planet)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_planet.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Planet.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_orbit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=3.4;
	};
	class FST_BaseKit_Holotable_Base: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Command Holotable (Base)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_base.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Base.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_security_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=3.4;
	};
	class FST_BaseKit_Holotable_Venator: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Command Holotable (Venator)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_venator.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Venator.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_fleet_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=3.4;
	};
	class FST_BaseKit_Holotable_Acclamator: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Command Holotable (Acclamator)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_acclamator.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Acclamator.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_fleet_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=3.4;
	};
	class FST_BaseKit_Holotable_Munificent: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Command Holotable (Munificent)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_munificent.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Munificent.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_fleet_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=3.4;
	};
	class FST_BaseKit_Holotable_Providence: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Command Holotable (Providence)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_providence.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Providence.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_fleet_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=3.4;
	};
	class FST_BaseKit_Holotable_Lucrehulk: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Command Holotable (Lucrehulk)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_lucrehulk.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Lucrehulk.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_fleet_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=3.4;
	};
	class FST_BaseKit_Holotable_Fleet_Republic: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Command Holotable (Republic Fleet)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_fleet_republic.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Fleet_Republic.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_fleet_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=3.4;
	};
	class FST_BaseKit_Holotable_Fleet_Separatist: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Command Holotable (Separatist Fleet)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_fleet_separatist.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Fleet_Separatist.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=3.4;
	};
	class FST_BaseKit_Holotable_Battle: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Command Holotable (Fleet Battle)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_battle.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Battle.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_navigation_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=3.4;
	};
	class FST_BaseKit_Holotable_Round: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Round Holotable";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_round.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Round.jpg";
		mapSize=2.0;
	};
	class FST_BaseKit_Holotable_Round_Planet: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Round Holotable (Planet)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_round_planet.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Round_Planet.jpg";
		mapSize=2.0;
	};
	class FST_BaseKit_Holotable_Round_Venator: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Round Holotable (Venator)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_round_venator.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Round_Venator.jpg";
		mapSize=2.0;
	};
	class FST_BaseKit_Holotable_Round_Terrain: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Round Holotable (Terrain)";
		editorSubcategory="FST_KitHolo";
		model="41st_Props\BaseKit\fst_basekit_holotable_round_terrain.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Holotable_Round_Terrain.jpg";
		mapSize=2.0;
	};
	class FST_BaseKit_Bunk_Double: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Bunk Bed (Double)";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_bunk_double.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Bunk_Double.jpg";
		mapSize=2.3;
	};
	class FST_BaseKit_Bunk_Single: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Bed (Single)";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_bunk_single.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Bunk_Single.jpg";
		mapSize=2.1;
	};
	class FST_BaseKit_Locker_Gun: FST_BaseKit_Locker_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Gun Locker (Closed)";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_locker_gun.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Locker_Gun.jpg";
		mapSize=1.1;
	};
	class FST_BaseKit_Locker_Gun_Open: FST_BaseKit_Locker_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Gun Locker (Open)";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_locker_gun_open.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Locker_Gun_Open.jpg";
		mapSize=1.4;
	};
	class FST_BaseKit_Locker_Equipment: FST_BaseKit_Locker_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Equipment Locker (Closed)";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_locker_equipment.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Locker_Equipment.jpg";
		mapSize=1.4;
	};
	class FST_BaseKit_Locker_Equipment_Open: FST_BaseKit_Locker_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Equipment Locker (Open)";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_locker_equipment_open.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Locker_Equipment_Open.jpg";
		mapSize=1.6;
	};
	class FST_BaseKit_Footlocker: FST_BaseKit_Arsenal_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Footlocker";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_footlocker.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Footlocker.jpg";
		mapSize=0.9;
	};
	class FST_BaseKit_Mess_Table: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Mess Table";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_mess_table.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Mess_Table.jpg";
		mapSize=2.4;
	};
	class FST_BaseKit_Mess_Bench: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Mess Bench";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_mess_bench.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Mess_Bench.jpg";
		mapSize=2.4;
	};
	class FST_BaseKit_Mess_Table_Set: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Mess Table with Benches";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_mess_table_set.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Mess_Table_Set.jpg";
		mapSize=2.4;
	};
	class FST_BaseKit_Chair: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Chair";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_chair.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Chair.jpg";
		mapSize=0.6;
	};
	class FST_BaseKit_Stool: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Stool";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_stool.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Stool.jpg";
		mapSize=0.4;
	};
	class FST_BaseKit_Desk: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Office Desk";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_desk.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Desk.jpg";
		mapSize=1.7;
	};
	class FST_BaseKit_Shelf: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Storage Shelf";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_shelf.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Shelf.jpg";
		mapSize=1.7;
	};
	class FST_BaseKit_Wash_Basin: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wash Basin with Mirror (1.6m)";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_wash_basin.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wash_Basin.jpg";
		mapSize=1.6;
	};
	class FST_BaseKit_Shower: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Shower Cubicle";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_shower.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Shower.jpg";
		mapSize=1.0;
	};
	class FST_BaseKit_Toilet: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Toilet Cubicle Unit";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_toilet.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Toilet.jpg";
		mapSize=0.9;
	};
	class FST_BaseKit_Rec_Table: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Card Table";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_rec_table.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Rec_Table.jpg";
		mapSize=1.1;
	};
	class FST_BaseKit_Noticeboard: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Noticeboard";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_noticeboard.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Noticeboard.jpg";
		mapSize=1.8;
	};
	class FST_BaseKit_Training_Bag: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Training Bag";
		editorSubcategory="FST_KitFurniture";
		model="41st_Props\BaseKit\fst_basekit_training_bag.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Training_Bag.jpg";
		mapSize=1.0;
	};
	class FST_BaseKit_Kitchen_Counter: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Kitchen Counter (1.2m)";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_counter.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Counter.jpg";
		mapSize=1.2;
	};
	class FST_BaseKit_Kitchen_Drawers: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Kitchen Drawers (0.8m)";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_drawers.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Drawers.jpg";
		mapSize=0.8;
	};
	class FST_BaseKit_Kitchen_Counter_Corner: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Kitchen Counter Corner";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_counter_corner.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Counter_Corner.jpg";
		mapSize=0.7;
	};
	class FST_BaseKit_Kitchen_Oven: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Oven and Hob";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_oven.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Oven.jpg";
		mapSize=1.0;
	};
	class FST_BaseKit_Kitchen_Oven_Tall: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Double Oven (Tall)";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_oven_tall.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Oven_Tall.jpg";
		mapSize=0.9;
	};
	class FST_BaseKit_Kitchen_Fridge: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Cold Store Fridge";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_fridge.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Fridge.jpg";
		mapSize=1.3;
	};
	class FST_BaseKit_Kitchen_Sink: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Kitchen Sink";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_sink.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Sink.jpg";
		mapSize=1.2;
	};
	class FST_BaseKit_Kitchen_Serving: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Serving Counter (2.4m)";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_serving.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Serving.jpg";
		mapSize=2.4;
	};
	class FST_BaseKit_Kitchen_Hood: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Extractor Hood";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_hood.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Hood.jpg";
		mapSize=1.0;
	};
	class FST_BaseKit_Kitchen_Cabinet: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Cabinet";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_cabinet.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Cabinet.jpg";
		mapSize=1.2;
	};
	class FST_BaseKit_Kitchen_Dispenser: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Drinks Dispenser";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_dispenser.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Dispenser.jpg";
		mapSize=0.7;
	};
	class FST_BaseKit_Kitchen_Pots: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Pots and Pans";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_pots.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Pots.jpg";
		mapSize=0.9;
	};
	class FST_BaseKit_Kitchen_Trays: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Tray Stack";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_trays.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Trays.jpg";
		mapSize=0.4;
	};
	class FST_BaseKit_Kitchen_Utensils: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Utensil Rail (Wall)";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_kitchen_utensils.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Kitchen_Utensils.jpg";
		mapSize=1.0;
	};
	class FST_BaseKit_Bin: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Waste Bin";
		editorSubcategory="FST_KitKitchen";
		model="41st_Props\BaseKit\fst_basekit_bin.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Bin.jpg";
		mapSize=0.5;
	};
	class FST_BaseKit_Med_Bed: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Medical Bed";
		editorSubcategory="FST_KitMedbay";
		model="41st_Props\BaseKit\fst_basekit_med_bed.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Med_Bed.jpg";
		mapSize=2.0;
	};
	class FST_BaseKit_Med_Scanner: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Diagnostic Scanner Arch";
		editorSubcategory="FST_KitMedbay";
		model="41st_Props\BaseKit\fst_basekit_med_scanner.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Med_Scanner.jpg";
		mapSize=1.7;
	};
	class FST_BaseKit_Med_Cabinet: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Medical Supply Cabinet";
		editorSubcategory="FST_KitMedbay";
		model="41st_Props\BaseKit\fst_basekit_med_cabinet.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Med_Cabinet.jpg";
		mapSize=1.0;
	};
	class FST_BaseKit_Med_Cabinet_Open: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Medical Supply Cabinet (Open Shelves)";
		editorSubcategory="FST_KitMedbay";
		model="41st_Props\BaseKit\fst_basekit_med_cabinet_open.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Med_Cabinet_Open.jpg";
		mapSize=1.0;
	};
	class FST_BaseKit_Med_Monitor: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Vital Signs Monitor";
		editorSubcategory="FST_KitMedbay";
		model="41st_Props\BaseKit\fst_basekit_med_monitor.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Med_Monitor.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_medical_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=0.6;
	};
	class FST_BaseKit_Med_Surgery: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Operating Table with Lights";
		editorSubcategory="FST_KitMedbay";
		model="41st_Props\BaseKit\fst_basekit_med_surgery.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Med_Surgery.jpg";
		mapSize=2.0;
	};
	class FST_BaseKit_Med_Kit: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Medical Kit";
		editorSubcategory="FST_KitMedbay";
		model="41st_Props\BaseKit\fst_basekit_med_kit.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Med_Kit.jpg";
		mapSize=0.5;
	};
	class FST_BaseKit_Med_Trolley: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Medical Trolley";
		editorSubcategory="FST_KitMedbay";
		model="41st_Props\BaseKit\fst_basekit_med_trolley.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Med_Trolley.jpg";
		mapSize=0.8;
	};
	class FST_BaseKit_Med_Partition: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Medical Partition";
		editorSubcategory="FST_KitMedbay";
		model="41st_Props\BaseKit\fst_basekit_med_partition.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Med_Partition.jpg";
		mapSize=1.9;
	};
	class FST_BaseKit_Lectern: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Lectern";
		editorSubcategory="FST_KitBriefing";
		model="41st_Props\BaseKit\fst_basekit_lectern.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Lectern.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_briefing_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=0.8;
	};
	class FST_BaseKit_Briefing_Seats: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Briefing Seats (4)";
		editorSubcategory="FST_KitBriefing";
		model="41st_Props\BaseKit\fst_basekit_briefing_seats.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Briefing_Seats.jpg";
		mapSize=2.5;
	};
	class FST_BaseKit_Briefing_Tier_1: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Briefing Tier 1 (35 cm, 6 seats)";
		editorSubcategory="FST_KitBriefing";
		model="41st_Props\BaseKit\fst_basekit_briefing_tier_1.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Briefing_Tier_1.jpg";
		mapSize=5.0;
	};
	class FST_BaseKit_Briefing_Tier_2: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Briefing Tier 2 (70 cm, 6 seats)";
		editorSubcategory="FST_KitBriefing";
		model="41st_Props\BaseKit\fst_basekit_briefing_tier_2.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Briefing_Tier_2.jpg";
		mapSize=5.0;
	};
	class FST_BaseKit_Briefing_Tier_3: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Briefing Tier 3 (105 cm, 6 seats)";
		editorSubcategory="FST_KitBriefing";
		model="41st_Props\BaseKit\fst_basekit_briefing_tier_3.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Briefing_Tier_3.jpg";
		mapSize=5.0;
	};
	class FST_BaseKit_Briefing_Screen: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Briefing Room Screen (4x2m)";
		editorSubcategory="FST_KitBriefing";
		model="41st_Props\BaseKit\fst_basekit_briefing_screen.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Briefing_Screen.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_briefing_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=4.5;
	};
	class FST_BaseKit_Briefing_Table: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Briefing Table (3m)";
		editorSubcategory="FST_KitBriefing";
		model="41st_Props\BaseKit\fst_basekit_briefing_table.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Briefing_Table.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=3.0;
	};
	class FST_BaseKit_Range_Booth: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Firing Range Lane (2m)";
		editorSubcategory="FST_KitRange";
		model="41st_Props\BaseKit\fst_basekit_range_booth.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Range_Booth.jpg";
		mapSize=2.2;
	};
	class FST_BaseKit_Range_Bench: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Shooting Bench";
		editorSubcategory="FST_KitRange";
		model="41st_Props\BaseKit\fst_basekit_range_bench.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Range_Bench.jpg";
		mapSize=1.4;
	};
	class FST_BaseKit_Range_Target: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Target Stand";
		editorSubcategory="FST_KitRange";
		model="41st_Props\BaseKit\fst_basekit_range_target.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Range_Target.jpg";
		mapSize=0.8;
	};
	class FST_BaseKit_Range_Target_Holo: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hologram Target";
		editorSubcategory="FST_KitRange";
		model="41st_Props\BaseKit\fst_basekit_range_target_holo.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Range_Target_Holo.jpg";
		mapSize=0.7;
	};
	class FST_BaseKit_Range_Backstop: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Range Backstop (5m)";
		editorSubcategory="FST_KitRange";
		model="41st_Props\BaseKit\fst_basekit_range_backstop.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Range_Backstop.jpg";
		mapSize=5.0;
	};
	class FST_BaseKit_Range_Control: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Range Control Booth";
		editorSubcategory="FST_KitRange";
		model="41st_Props\BaseKit\fst_basekit_range_control.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Range_Control.jpg";
		mapSize=3.2;
	};
	class FST_BaseKit_Crane_Gantry: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Vehicle Gantry Crane (fits an AT-TE)";
		editorSubcategory="FST_KitEngineering";
		model="41st_Props\BaseKit\fst_basekit_crane_gantry.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crane_Gantry.jpg";
		mapSize=16.7;
	};
	class FST_BaseKit_Crane_Jib: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Jib Crane";
		editorSubcategory="FST_KitEngineering";
		model="41st_Props\BaseKit\fst_basekit_crane_jib.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crane_Jib.jpg";
		mapSize=4.5;
	};
	class FST_BaseKit_Maintenance_Console: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ordnance Maintenance Console";
		editorSubcategory="FST_KitEngineering";
		model="41st_Props\BaseKit\fst_basekit_maintenance_console.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Maintenance_Console.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_armoury_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=1.5;
	};
	class FST_BaseKit_Maintenance_Station: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ordnance Test Station";
		editorSubcategory="FST_KitEngineering";
		model="41st_Props\BaseKit\fst_basekit_maintenance_station.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Maintenance_Station.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_power_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
		mapSize=3.4;
	};
	class FST_BaseKit_Maintenance_Wall_Sign: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ordnance Sign (Wall)";
		editorSubcategory="FST_KitEngineering";
		model="41st_Props\BaseKit\fst_basekit_maintenance_wall_sign.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Maintenance_Wall_Sign.jpg";
		mapSize=1.0;
	};
	class FST_BaseKit_Workbench: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Workbench with Tools";
		editorSubcategory="FST_KitEngineering";
		model="41st_Props\BaseKit\fst_basekit_workbench.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Workbench.jpg";
		mapSize=2.4;
	};
	class FST_BaseKit_Tool_Cart: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Tool Cart";
		editorSubcategory="FST_KitEngineering";
		model="41st_Props\BaseKit\fst_basekit_tool_cart.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Tool_Cart.jpg";
		mapSize=0.9;
	};
	class FST_BaseKit_Jack_Stand: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Vehicle Jack";
		editorSubcategory="FST_KitEngineering";
		model="41st_Props\BaseKit\fst_basekit_jack_stand.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Jack_Stand.jpg";
		mapSize=1.5;
	};
	class FST_BaseKit_Welding_Rig: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Welding Rig";
		editorSubcategory="FST_KitEngineering";
		model="41st_Props\BaseKit\fst_basekit_welding_rig.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Welding_Rig.jpg";
		mapSize=0.9;
	};
	class FST_BaseKit_Sign_Base: FST_BaseKit_Base
	{
		editorSubcategory="FST_KitSigns";
		model="41st_Props\BaseKit\fst_basekit_logo_sign.p3d";
		mapSize=1.0;
		hiddenSelections[]=
		{
			"Camo3",
			"CamoLogo"
		};
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_acklay_co.paa"
		};
	};
	class FST_BaseKit_Sign_Acklay: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Acklay Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Acklay.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_acklay_co.paa"
		};
	};
	class FST_BaseKit_Sign_Banshee: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Banshee Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Banshee.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_banshee_co.paa"
		};
	};
	class FST_BaseKit_Sign_Chimaera: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Chimaera Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Chimaera.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_chimaera_co.paa"
		};
	};
	class FST_BaseKit_Sign_Drexl: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Drexl Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Drexl.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_drexl_co.paa"
		};
	};
	class FST_BaseKit_Sign_Fynock: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Fynock Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Fynock.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_fynock_co.paa"
		};
	};
	class FST_BaseKit_Sign_Gharzar: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Gharzar Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Gharzar.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_gharzar_co.paa"
		};
	};
	class FST_BaseKit_Sign_Howler: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Howler Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Howler.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_howler_co.paa"
		};
	};
	class FST_BaseKit_Sign_Hydra: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hydra Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Hydra.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_hydra_co.paa"
		};
	};
	class FST_BaseKit_Sign_Kodashi: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Kodashi Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Kodashi.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_kodashi_co.paa"
		};
	};
	class FST_BaseKit_Sign_Krayt: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Krayt Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Krayt.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_krayt_co.paa"
		};
	};
	class FST_BaseKit_Sign_Radark: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Radark Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Radark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_radark_co.paa"
		};
	};
	class FST_BaseKit_Sign_Rancor: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Rancor Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Rancor.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_rancor_co.paa"
		};
	};
	class FST_BaseKit_Sign_Raxshir: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Raxshir Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Raxshir.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_raxshir_co.paa"
		};
	};
	class FST_BaseKit_Sign_Sanval: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Sanval Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Sanval.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_sanval_co.paa"
		};
	};
	class FST_BaseKit_Sign_Sarlacc: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Sarlacc Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Sarlacc.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_sarlacc_co.paa"
		};
	};
	class FST_BaseKit_Sign_Uvak: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Uvak Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Uvak.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_uvak_co.paa"
		};
	};
	class FST_BaseKit_Sign_Veractyl: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Veractyl Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Veractyl.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_veractyl_co.paa"
		};
	};
	class FST_BaseKit_Sign_Vornskyr: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Vornskyr Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Vornskyr.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_vornskyr_co.paa"
		};
	};
	class FST_BaseKit_Sign_Voxyn: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Voxyn Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Voxyn.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_voxyn_co.paa"
		};
	};
	class FST_BaseKit_Sign_Wampa: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wampa Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Wampa.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_wampa_co.paa"
		};
	};
	class FST_BaseKit_Sign_Wyrwulf: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wyrwulf Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Wyrwulf.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_wyrwulf_co.paa"
		};
	};
	class FST_BaseKit_Sign_Zillo: FST_BaseKit_Sign_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Zillo Sign (Wall)";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sign_Zillo.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_sign_zillo_co.paa"
		};
	};
	class FST_BaseKit_Barrel: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Fuel Barrel";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_barrel.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Barrel.jpg";
		mapSize=0.6;
	};
	class FST_BaseKit_Barrel_Group: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Barrels on Pallet";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_barrel_group.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Barrel_Group.jpg";
		mapSize=1.2;
	};
	class FST_BaseKit_Pallet: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Pallet";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_pallet.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Pallet.jpg";
		mapSize=1.2;
	};
	class FST_BaseKit_Crate_Small: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Supply Crate Small";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_crate_small.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Small.jpg";
		mapSize=0.7;
	};
	class FST_BaseKit_Crate_Small_Green: FST_BaseKit_Crate_Small
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Supply Crate Small - Green";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Small_Green.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_green_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Small_Dark: FST_BaseKit_Crate_Small
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Supply Crate Small - Dark";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Small_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Medium: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Supply Crate Medium";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_crate_medium.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Medium.jpg";
		mapSize=1.2;
	};
	class FST_BaseKit_Crate_Medium_Green: FST_BaseKit_Crate_Medium
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Supply Crate Medium - Green";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Medium_Green.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_green_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Medium_Dark: FST_BaseKit_Crate_Medium
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Supply Crate Medium - Dark";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Medium_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Large: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Supply Crate Large";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_crate_large.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Large.jpg";
		mapSize=1.8;
	};
	class FST_BaseKit_Crate_Large_Green: FST_BaseKit_Crate_Large
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Supply Crate Large - Green";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Large_Green.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_green_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Large_Dark: FST_BaseKit_Crate_Large
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Supply Crate Large - Dark";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Large_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Weapon: FST_BaseKit_Arsenal_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Weapon Crate Long";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_crate_weapon.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Weapon.jpg";
		mapSize=1.7;
	};
	class FST_BaseKit_Crate_Weapon_Green: FST_BaseKit_Crate_Weapon
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Weapon Crate Long - Green";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Weapon_Green.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_green_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Weapon_Dark: FST_BaseKit_Crate_Weapon
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Weapon Crate Long - Dark";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Weapon_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Ammo: FST_BaseKit_Arsenal_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ammo Crate";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_crate_ammo.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Ammo.jpg";
		mapSize=0.8;
	};
	class FST_BaseKit_Crate_Ammo_Green: FST_BaseKit_Crate_Ammo
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ammo Crate - Green";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Ammo_Green.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_green_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Ammo_Dark: FST_BaseKit_Crate_Ammo
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ammo Crate - Dark";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Ammo_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Medical: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Medical Crate";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_crate_medical.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Medical.jpg";
		mapSize=1.0;
	};
	class FST_BaseKit_Crate_Rations: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ration Crate";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_crate_rations.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Rations.jpg";
		mapSize=1.0;
	};
	class FST_BaseKit_Crate_Rations_Green: FST_BaseKit_Crate_Rations
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ration Crate - Green";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Rations_Green.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_green_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Rations_Dark: FST_BaseKit_Crate_Rations
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ration Crate - Dark";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Rations_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Explosives: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ordnance Crate";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_crate_explosives.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Explosives.jpg";
		mapSize=1.4;
	};
	class FST_BaseKit_Crate_Weapon_Open: FST_BaseKit_Arsenal_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Weapon Crate (Open)";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_crate_weapon_open.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Weapon_Open.jpg";
		mapSize=1.7;
	};
	class FST_BaseKit_Crate_Weapon_Open_Green: FST_BaseKit_Crate_Weapon_Open
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Weapon Crate (Open) - Green";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Weapon_Open_Green.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_green_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Weapon_Open_Dark: FST_BaseKit_Crate_Weapon_Open
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Weapon Crate (Open) - Dark";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Weapon_Open_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Container: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Cargo Container (4m)";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_container.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Container.jpg";
		mapSize=4.0;
	};
	class FST_BaseKit_Container_Green: FST_BaseKit_Container
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Cargo Container (4m) - Green";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Container_Green.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_green_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Container_Dark: FST_BaseKit_Container
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Cargo Container (4m) - Dark";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Container_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Stack_Small: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Crate Stack (Mixed Small)";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_crate_stack_small.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Stack_Small.jpg";
		mapSize=1.6;
	};
	class FST_BaseKit_Crate_Stack_Small_Green: FST_BaseKit_Crate_Stack_Small
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Crate Stack (Mixed Small) - Green";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Stack_Small_Green.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_green_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Stack_Small_Dark: FST_BaseKit_Crate_Stack_Small
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Crate Stack (Mixed Small) - Dark";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Stack_Small_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Stack_Large: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Crate Stack (Large)";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_crate_stack_large.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Stack_Large.jpg";
		mapSize=3.7;
	};
	class FST_BaseKit_Crate_Stack_Large_Green: FST_BaseKit_Crate_Stack_Large
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Crate Stack (Large) - Green";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Stack_Large_Green.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_green_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Stack_Large_Dark: FST_BaseKit_Crate_Stack_Large
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Crate Stack (Large) - Dark";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Stack_Large_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Stack_Weapon: FST_BaseKit_Arsenal_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Weapon Crate Stack";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_crate_stack_weapon.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Stack_Weapon.jpg";
		mapSize=1.8;
	};
	class FST_BaseKit_Crate_Stack_Weapon_Green: FST_BaseKit_Crate_Stack_Weapon
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Weapon Crate Stack - Green";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Stack_Weapon_Green.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_green_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Stack_Weapon_Dark: FST_BaseKit_Crate_Stack_Weapon
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Weapon Crate Stack - Dark";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Stack_Weapon_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Pallet: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Loaded Pallet";
		editorSubcategory="FST_KitCrates";
		model="41st_Props\BaseKit\fst_basekit_crate_pallet.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Pallet.jpg";
		mapSize=1.5;
	};
	class FST_BaseKit_Crate_Pallet_Green: FST_BaseKit_Crate_Pallet
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Loaded Pallet - Green";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Pallet_Green.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_green_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Crate_Pallet_Dark: FST_BaseKit_Crate_Pallet
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Loaded Pallet - Dark";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Crate_Pallet_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_dark_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Hangar_Tug: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Aircraft Tow Tug";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_hangar_tug.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Tug.jpg";
		mapSize=4.1;
	};
	class FST_BaseKit_Hangar_Power_Unit: FST_BaseKit_Screen_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ground Power Unit";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_hangar_power_unit.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Power_Unit.jpg";
		mapSize=3.1;
	};
	class FST_BaseKit_Hangar_Fuel_Cart: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Fuel Cart";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_hangar_fuel_cart.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Fuel_Cart.jpg";
		mapSize=4.2;
	};
	class FST_BaseKit_Hangar_Ladder: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Maintenance Platform (3m)";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_hangar_ladder.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Hangar_Ladder.jpg";
		mapSize=2.9;
	};
	class FST_BaseKit_Ordnance_Cart: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ordnance Loading Cart";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_ordnance_cart.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Ordnance_Cart.jpg";
		mapSize=3.2;
	};
	class FST_BaseKit_Ordnance_Rack: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Ordnance Rack";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_ordnance_rack.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Ordnance_Rack.jpg";
		mapSize=2.7;
	};
	class FST_BaseKit_Engine_Stand: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] ARC-170 Engine on Stand";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_engine_stand.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Engine_Stand.jpg";
		mapSize=4.7;
	};
	class FST_BaseKit_Floodlight_Stand: FST_BaseKit_Lit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floodlight Stand";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_floodlight_stand.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floodlight_Stand.jpg";
		FST_kitLights[]=
		{
			{0,-1.2,2.2,1.2,1}
		};
		mapSize=1.5;
	};
	class FST_BaseKit_Wheel_Chocks: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wheel Chocks";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_wheel_chocks.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wheel_Chocks.jpg";
		mapSize=0.8;
	};
	class FST_BaseKit_Safety_Barrier: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Safety Barrier (2m)";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_safety_barrier.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Safety_Barrier.jpg";
		mapSize=2.0;
	};
	class FST_BaseKit_Cone: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Marker Cone";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_cone.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Cone.jpg";
		mapSize=0.4;
	};
	class FST_BaseKit_Floor_Stripe: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor Hazard Stripe (5m)";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_floor_stripe.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_Stripe.jpg";
		mapSize=5.0;
	};
	class FST_BaseKit_Floor_Line: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Taxi Line (10m)";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_floor_line.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_Line.jpg";
		mapSize=10.0;
	};
	class FST_BaseKit_Light_Hangar: FST_BaseKit_Lit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Hangar Light (hangs from z 0)";
		editorSubcategory="FST_KitHangarProps";
		model="41st_Props\BaseKit\fst_basekit_light_hangar.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Light_Hangar.jpg";
		FST_kitLights[]=
		{
			{0,0,-3,5,1}
		};
		mapSize=2.6;
	};
	class FST_BaseKit_Floodlight_Mast: FST_BaseKit_Lit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floodlight Mast (10m)";
		editorSubcategory="FST_KitOutdoor";
		model="41st_Props\BaseKit\fst_basekit_floodlight_mast.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floodlight_Mast.jpg";
		FST_kitLights[]=
		{
			{0,-2.5,8.5,3.5,1}
		};
		mapSize=2.8;
	};
	class FST_BaseKit_Antenna_Mast: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Antenna Mast (12m)";
		editorSubcategory="FST_KitOutdoor";
		model="41st_Props\BaseKit\fst_basekit_antenna_mast.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Antenna_Mast.jpg";
		mapSize=2.0;
	};
	class FST_BaseKit_Sensor_Dish: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Sensor Dish";
		editorSubcategory="FST_KitOutdoor";
		model="41st_Props\BaseKit\fst_basekit_sensor_dish.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sensor_Dish.jpg";
		mapSize=3.5;
	};
	class FST_BaseKit_Barrier_Armour: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Armoured Barrier (2.5m)";
		editorSubcategory="FST_KitOutdoor";
		model="41st_Props\BaseKit\fst_basekit_barrier_armour.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Barrier_Armour.jpg";
		mapSize=2.5;
	};
	class FST_BaseKit_Sandbags: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Sandbag Wall (3m)";
		editorSubcategory="FST_KitOutdoor";
		model="41st_Props\BaseKit\fst_basekit_sandbags.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sandbags.jpg";
		mapSize=3.0;
	};
	class FST_BaseKit_Sandbags_Curved: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Sandbag Position (Curved)";
		editorSubcategory="FST_KitOutdoor";
		model="41st_Props\BaseKit\fst_basekit_sandbags_curved.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Sandbags_Curved.jpg";
		mapSize=3.1;
	};
	class FST_BaseKit_Barrier_Road: FST_BaseKit_Barrier_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Road Barrier (5m, sinks into the ground)";
		editorSubcategory="FST_KitOutdoor";
		model="41st_Props\BaseKit\fst_basekit_barrier_road.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Barrier_Road.jpg";
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=2;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Lower Barrier";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="[this,1] call FST_fnc_kitDoor";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Raise Barrier";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="[this,0] call FST_fnc_kitDoor";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
		};
		mapSize=6.2;
	};
	class FST_BaseKit_Bollard_Light: FST_BaseKit_Lit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Bollard Light";
		editorSubcategory="FST_KitOutdoor";
		model="41st_Props\BaseKit\fst_basekit_bollard_light.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Bollard_Light.jpg";
		FST_kitLights[]=
		{
			{0,0,1.15,0.25,0}
		};
		mapSize=0.3;
	};
	class FST_BaseKit_Fuel_Tank: FST_BaseKit_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Fuel Tank (6m)";
		editorSubcategory="FST_KitOutdoor";
		model="41st_Props\BaseKit\fst_basekit_fuel_tank.p3d";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Fuel_Tank.jpg";
		mapSize=6.0;
	};
	class FST_BaseKit_Wall_2m5_Dark: FST_BaseKit_Wall_2m5
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall (2.5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_2m5_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Wall_5m_Dark: FST_BaseKit_Wall_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Wall_10m_Dark: FST_BaseKit_Wall_10m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall (10m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_10m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Wall_Window_2m5_Dark: FST_BaseKit_Wall_Window_2m5
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Window (2.5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Window_2m5_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Wall_Window_5m_Dark: FST_BaseKit_Wall_Window_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Window (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Window_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Wall_Window_10m_Dark: FST_BaseKit_Wall_Window_10m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Window (10m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Window_10m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Wall_Slits_5m_Dark: FST_BaseKit_Wall_Slits_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Window Slits (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Slits_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Wall_Glass_5m_Dark: FST_BaseKit_Wall_Glass_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Full Glass (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Glass_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Wall_Half_5m_Dark: FST_BaseKit_Wall_Half_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Half Wall (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Half_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Wall_Doorway_5m_Dark: FST_BaseKit_Wall_Doorway_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Doorway (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Doorway_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Wall_Doorway_Wide_10m_Dark: FST_BaseKit_Wall_Doorway_Wide_10m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Wall Doorway Wide (10m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Wall_Doorway_Wide_10m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Pillar_Dark: FST_BaseKit_Pillar
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Corner Pillar - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Pillar_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Column_Dark: FST_BaseKit_Column
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Round Support Column - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Column_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Floor_2m5_Dark: FST_BaseKit_Floor_2m5
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor (2.5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_2m5_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Floor_5m_2m5_Dark: FST_BaseKit_Floor_5m_2m5
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor (5x2.5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_5m_2m5_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Floor_5m_Dark: FST_BaseKit_Floor_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Floor_10m_Dark: FST_BaseKit_Floor_10m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor (10m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_10m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Floor_Stairwell_5m_Dark: FST_BaseKit_Floor_Stairwell_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor Stairwell Opening, Top Storey (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_Stairwell_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Floor_Stairwell_Mid_5m_Dark: FST_BaseKit_Floor_Stairwell_Mid_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Floor Stairwell Opening, Stairs Continue Up (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Floor_Stairwell_Mid_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Stairs_5m_Dark: FST_BaseKit_Stairs_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Stairs (5m, one storey) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Stairs_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Foundation_5m_Dark: FST_BaseKit_Foundation_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Foundation (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Foundation_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Foundation_10m_Dark: FST_BaseKit_Foundation_10m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Foundation (10m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Foundation_10m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Foundation_20m_Dark: FST_BaseKit_Foundation_20m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Foundation (20m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Foundation_20m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Foundation_Ramp_5m_Dark: FST_BaseKit_Foundation_Ramp_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Foundation Ramp (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Foundation_Ramp_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Foundation_Ramp_10m_Dark: FST_BaseKit_Foundation_Ramp_10m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Foundation Ramp (10m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Foundation_Ramp_10m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Foundation_Steps_5m_Dark: FST_BaseKit_Foundation_Steps_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Foundation Steps (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Foundation_Steps_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Roof_Flat_5m_Dark: FST_BaseKit_Roof_Flat_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Flat (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Flat_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Roof_Flat_10m_Dark: FST_BaseKit_Roof_Flat_10m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Flat (10m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Flat_10m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Roof_Edge_5m_Dark: FST_BaseKit_Roof_Edge_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Edge (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Edge_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Roof_Edge_10m_Dark: FST_BaseKit_Roof_Edge_10m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Edge (10m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Edge_10m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Roof_Corner_5m_Dark: FST_BaseKit_Roof_Corner_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Corner (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Corner_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Roof_Corner_10m_Dark: FST_BaseKit_Roof_Corner_10m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Corner (10m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Corner_10m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Roof_Skylight_5m_Dark: FST_BaseKit_Roof_Skylight_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Skylight (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Skylight_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Roof_Slope_5m_Dark: FST_BaseKit_Roof_Slope_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Slope (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Slope_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Roof_Gable_5m_Dark: FST_BaseKit_Roof_Gable_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Roof Gable Wall (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Roof_Gable_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_radar_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Door_Single_2m5_Dark: FST_BaseKit_Door_Single_2m5
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Door Single (2.5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Door_Single_2m5_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\Walls\data\fst_basewall_console_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Door_Single_5m_Dark: FST_BaseKit_Door_Single_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Door Single (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Door_Single_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\Walls\data\fst_basewall_console_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Door_Double_5m_Dark: FST_BaseKit_Door_Double_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Door Double (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Door_Double_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\Walls\data\fst_basewall_console_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Door_Blast_5m_Dark: FST_BaseKit_Door_Blast_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Door Blast (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Door_Blast_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\Walls\data\fst_basewall_console_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Door_Vehicle_10m_Dark: FST_BaseKit_Door_Vehicle_10m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Door Vehicle (10m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Door_Vehicle_10m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\Walls\data\fst_basewall_console_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
	class FST_BaseKit_Door_Shutter_5m_Dark: FST_BaseKit_Door_Shutter_5m
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Door Roller Shutter (5m) - Dark";
		editorSubcategory="FST_KitBrig";
		editorPreview="41st_Props\BaseKit\Previews\FST_BaseKit_Door_Shutter_5m_Dark.jpg";
		hiddenSelectionsTextures[]=
		{
			"41st_Props\BaseKit\data\fst_basewall_brig_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_white_co.paa",
			"41st_Props\Walls\data\fst_basewall_console_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_terrain_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_scr_frequency_co.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_blue_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_red_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_holo_green_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_shield_ca.paa",
			"41st_Props\BaseKit\data\fst_basekit_glass_ca.paa"
		};
	};
