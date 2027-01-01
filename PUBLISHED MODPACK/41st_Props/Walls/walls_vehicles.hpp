	////////////////////
	////BASE WALLS//////
	////////////////////
	class FST_BaseWall_Base: House_F
	{
		author="41st";
		scope=0;
		scopeCurator=0;
		editorCategory="FST_Faction";
		editorSubcategory="FST_BaseWalls";
		icon="iconObject_5x1";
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
			"CamoScreen"
		};
		hiddenSelectionsTextures[]=
		{
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_light_co.paa",
			"41st_Props\Walls\data\fst_basewall_metal_dark_co.paa",
			"41st_Props\Walls\data\fst_basewall_co.paa",
			"41st_Props\Walls\data\fst_basewall_console_co.paa"
		};
		FST_wallSnap[]={};
		FST_wallFaces[]={};
		FST_wallLights[]={};
		class EventHandlers
		{
			init="_this call FST_fnc_wallLights";
		};
	};
	class FST_BaseWall_Gate_Base: FST_BaseWall_Base
	{
		class AnimationSources
		{
			class Door_source
			{
				source="user";
				initPhase=0;
				animPeriod=4;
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
	class FST_BaseWall_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Short (5m)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"L",4.2,"W"},
			{2.5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Medium (10m)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Long (20m)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,1.475,270,"L",4.2,"W"},
			{10,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_50m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Extra Long (50m)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_50m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_50m.jpg";
		mapSize=50;
		FST_wallSnap[]=
		{
			{-25,1.475,270,"L",4.2,"W"},
			{25,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Ramp_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Ramp Short (5m)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_ramp_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Ramp_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"L",4.2,"W"},
			{2.5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Ramp_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Ramp Medium (10m)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_ramp_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Ramp_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Ramp_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Ramp Long (20m)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_ramp_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Ramp_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,1.475,270,"L",4.2,"W"},
			{10,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Ramp_50m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Ramp Extra Long (50m)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_ramp_50m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Ramp_50m.jpg";
		mapSize=50;
		FST_wallSnap[]=
		{
			{-25,1.475,270,"L",4.2,"W"},
			{25,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Corner_Outer: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Corner (Outer)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_corner_outer.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Corner_Outer.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{-1.475,5,0,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Corner_Inner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Corner (Inner)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_corner_inner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Corner_Inner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{1.475,-5,180,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Gate_Personnel: FST_BaseWall_Gate_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Gate Personnel (5m)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_gate_personnel.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Gate_Personnel.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"L",4.2,"W"},
			{2.5,1.475,90,"R",4.2,"W"},
			{0,-0.42,180,"S",0,"TP"},
			{0,2.3,0,"S",0,"TP"}
		};
		FST_wallLights[]=
		{
			{0,-2.4,2.6,0.35,0},
			{0,3.5,2.6,0.35,0}
		};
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
				displayName="Open Gate";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="this animateSource ['Console_source',1,true]; this animateSource ['Door_source',1]";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Gate";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="this animateSource ['Console_source',0,true]; this animateSource ['Door_source',0]";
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
	};
	class FST_BaseWall_Gate_Vehicle: FST_BaseWall_Gate_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Gate Vehicle (20m)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_gate_vehicle.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Gate_Vehicle.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,1.475,270,"L",4.2,"W"},
			{10,1.475,90,"R",4.2,"W"},
			{0,-0.42,180,"S",0,"TV"}
		};
		FST_wallLights[]=
		{
			{0,-2.6,3.6,0.9,0},
			{0,3.7,3.6,0.9,0}
		};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=3;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Open Gate";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="this animateSource ['Console_source',1,true]; this animateSource ['Door_source',1]";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Gate";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="this animateSource ['Console_source',0,true]; this animateSource ['Door_source',0]";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
			class OpenGate_3: OpenGate_1
			{
				position="console_3";
			};
			class CloseGate_3: CloseGate_1
			{
				position="console_3";
			};
			class OpenGate_4: OpenGate_1
			{
				position="console_4";
			};
			class CloseGate_4: CloseGate_1
			{
				position="console_4";
			};
		};
	};
	class FST_BaseWall_Gate_Large: FST_BaseWall_Gate_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Gate Large Vehicle (35m)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_gate_large.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Gate_Large.jpg";
		mapSize=35;
		FST_wallSnap[]=
		{
			{-17.5,1.475,270,"L",4.2,"W"},
			{17.5,1.475,90,"R",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{-9.6,-3,3.4,0.9,0},
			{9.6,-3,3.4,0.9,0}
		};
		class AnimationSources: AnimationSources
		{
			class Door_source: Door_source
			{
				animPeriod=5;
			};
		};
		class UserActions
		{
			class OpenGate_1
			{
				displayName="Open Gate";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="this animateSource ['Console_source',1,true]; this animateSource ['Door_source',1]";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Gate";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="this animateSource ['Console_source',0,true]; this animateSource ['Door_source',0]";
			};
			class OpenGate_2: OpenGate_1
			{
				position="console_2";
			};
			class CloseGate_2: CloseGate_1
			{
				position="console_2";
			};
			class OpenGate_3: OpenGate_1
			{
				position="console_3";
			};
			class CloseGate_3: CloseGate_1
			{
				position="console_3";
			};
			class OpenGate_4: OpenGate_1
			{
				position="console_4";
			};
			class CloseGate_4: CloseGate_1
			{
				position="console_4";
			};
		};
	};
	class FST_BaseWall_TJunction_Armoured: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall T-Junction Armoured";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_tjunction_armoured.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_TJunction_Armoured.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"},
			{0,5,0,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Corner45_Outer: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Corner 45 deg Outer";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_corner45_outer.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Corner45_Outer.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{2.4926,4.5785,45,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Corner45_Inner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Corner 45 deg Inner";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_corner45_inner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Corner45_Inner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{4.5785,-2.4926,135,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Filler_2m5: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Filler (2.5m)";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_filler_2m5.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Filler_2m5.jpg";
		mapSize=2.5;
		FST_wallSnap[]=
		{
			{-1.25,1.475,270,"L",4.2,"W"},
			{1.25,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_End_Right: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall End Right";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_end_right.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_End_Right.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"L",4.2,"W"}
		};
	};
	class FST_BaseWall_End_Left: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall End Left";
		editorSubcategory="FST_BaseWalls";
		model="41st_Props\Walls\fst_basewall_end_left.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_End_Left.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{2.5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Low_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low 5m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"L",1.5,"W"},
			{2.5,1.475,90,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low 10m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{5,1.475,90,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low 20m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,1.475,270,"L",1.5,"W"},
			{10,1.475,90,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_50m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low 50m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_50m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_50m.jpg";
		mapSize=50;
		FST_wallSnap[]=
		{
			{-25,1.475,270,"L",1.5,"W"},
			{25,1.475,90,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Divider_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Divider 5m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_divider_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Divider_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"S",1.5,"W"},
			{2.5,1.475,90,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Divider_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Divider 10m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_divider_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Divider_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",1.5,"W"},
			{5,1.475,90,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Divider_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Divider 20m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_divider_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Divider_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,1.475,270,"S",1.5,"W"},
			{10,1.475,90,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Divider_50m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Divider 50m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_divider_50m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Divider_50m.jpg";
		mapSize=50;
		FST_wallSnap[]=
		{
			{-25,1.475,270,"S",1.5,"W"},
			{25,1.475,90,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Cover_Single_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Cover Single 5m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_cover_single_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Cover_Single_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"L",1.5,"W"},
			{2.5,1.475,90,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Cover_Single_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Cover Single 10m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_cover_single_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Cover_Single_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{5,1.475,90,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Cover_Single_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Cover Single 20m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_cover_single_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Cover_Single_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,1.475,270,"L",1.5,"W"},
			{10,1.475,90,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Cover_Double_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Cover Double 5m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_cover_double_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Cover_Double_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"S",1.5,"W"},
			{2.5,1.475,90,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Cover_Double_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Cover Double 10m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_cover_double_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Cover_Double_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",1.5,"W"},
			{5,1.475,90,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Cover_Double_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Cover Double 20m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_cover_double_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Cover_Double_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,1.475,270,"S",1.5,"W"},
			{10,1.475,90,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Corner_Outer: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Corner Outer";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_corner_outer.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Corner_Outer.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{-1.475,5,0,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Corner_Inner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Corner Inner";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_corner_inner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Corner_Inner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{1.475,-5,180,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Divider_Corner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Divider Corner";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_divider_corner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Divider_Corner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",1.5,"W"},
			{-1.475,5,0,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Cover_Single_Corner_Outer: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Cover Single Corner Outer";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_cover_single_corner_outer.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Cover_Single_Corner_Outer.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{-1.475,5,0,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Cover_Single_Corner_Inner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Cover Single Corner Inner";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_cover_single_corner_inner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Cover_Single_Corner_Inner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{1.475,-5,180,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Cover_Double_Corner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Cover Double Corner";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_cover_double_corner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Cover_Double_Corner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",1.5,"W"},
			{-1.475,5,0,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_TJunction_Armoured: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low T-Junction Armoured";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_tjunction_armoured.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_TJunction_Armoured.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{5,1.475,90,"R",1.5,"W"},
			{0,5,0,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Divider_TJunction: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Divider T-Junction";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_divider_tjunction.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Divider_TJunction.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",1.5,"W"},
			{5,1.475,90,"S",1.5,"W"},
			{0,5,0,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Divider_Cross: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Divider Cross";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_divider_cross.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Divider_Cross.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",1.5,"W"},
			{5,1.475,90,"S",1.5,"W"},
			{0,5,0,"S",1.5,"W"},
			{0,-2.05,180,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_To_High_5m_Up_Right: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low To High 5m Up Right";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_to_high_5m_up_right.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_To_High_5m_Up_Right.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"L",1.5,"W"},
			{2.5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Low_To_High_5m_Up_Left: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low To High 5m Up Left";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_to_high_5m_up_left.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_To_High_5m_Up_Left.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"L",4.2,"W"},
			{2.5,1.475,90,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_To_High_10m_Up_Right: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low To High 10m Up Right";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_to_high_10m_up_right.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_To_High_10m_Up_Right.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Low_To_High_10m_Up_Left: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low To High 10m Up Left";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_to_high_10m_up_left.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_To_High_10m_Up_Left.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_To_High_Cover_Single_5m_Up_Right: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low To High Cover Single 5m Up Right";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_to_high_cover_single_5m_up_right.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_To_High_Cover_Single_5m_Up_Right.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"L",1.5,"W"},
			{2.5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Low_To_High_Cover_Single_5m_Up_Left: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low To High Cover Single 5m Up Left";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_to_high_cover_single_5m_up_left.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_To_High_Cover_Single_5m_Up_Left.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"L",4.2,"W"},
			{2.5,1.475,90,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_To_High_Cover_Single_10m_Up_Right: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low To High Cover Single 10m Up Right";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_to_high_cover_single_10m_up_right.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_To_High_Cover_Single_10m_Up_Right.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Low_To_High_Cover_Single_10m_Up_Left: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low To High Cover Single 10m Up Left";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_to_high_cover_single_10m_up_left.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_To_High_Cover_Single_10m_Up_Left.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_To_High_Divider_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low To High Divider 5m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_to_high_divider_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_To_High_Divider_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"S",1.5,"W"},
			{2.5,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Low_To_High_Divider_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low To High Divider 10m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_to_high_divider_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_To_High_Divider_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",1.5,"W"},
			{5,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Low_To_High_Cover_Double_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low To High Cover Double 5m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_to_high_cover_double_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_To_High_Cover_Double_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"S",1.5,"W"},
			{2.5,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Low_To_High_Cover_Double_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low To High Cover Double 10m";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_to_high_cover_double_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_To_High_Cover_Double_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",1.5,"W"},
			{5,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Low_Corner45_Outer: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Corner 45 deg Outer";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_corner45_outer.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Corner45_Outer.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{2.4926,4.5785,45,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Corner45_Inner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Corner 45 deg Inner";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_corner45_inner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Corner45_Inner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{4.5785,-2.4926,135,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Divider_Corner45: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Divider Corner 45 deg";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_low_divider_corner45.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Divider_Corner45.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",1.5,"W"},
			{2.4926,4.5785,45,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Ramp_End_Low: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Ramp End Low";
		editorSubcategory="FST_BaseWallsLow";
		model="41st_Props\Walls\fst_basewall_ramp_end_low.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Ramp_End_Low.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{2.5,1.475,90,"S",1.5,"W"}
		};
	};
	class FST_BaseWall_Cover_Single_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Single 5m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_single_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Single_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"L",4.2,"W"},
			{2.5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Single_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Single 10m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_single_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Single_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Single_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Single 20m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_single_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Single_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,1.475,270,"L",4.2,"W"},
			{10,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Single_50m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Single 50m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_single_50m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Single_50m.jpg";
		mapSize=50;
		FST_wallSnap[]=
		{
			{-25,1.475,270,"L",4.2,"W"},
			{25,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Double_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Double 5m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_double_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Double_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"S",4.2,"W"},
			{2.5,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Double_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Double 10m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_double_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Double_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{5,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Double_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Double 20m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_double_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Double_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,1.475,270,"S",4.2,"W"},
			{10,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Double_50m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Double 50m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_double_50m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Double_50m.jpg";
		mapSize=50;
		FST_wallSnap[]=
		{
			{-25,1.475,270,"S",4.2,"W"},
			{25,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Armoured_Double_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Armoured Double 5m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_armoured_double_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Armoured_Double_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"S",4.2,"W"},
			{2.5,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Armoured_Double_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Armoured Double 10m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_armoured_double_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Armoured_Double_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{5,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Armoured_Double_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Armoured Double 20m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_armoured_double_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Armoured_Double_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,1.475,270,"S",4.2,"W"},
			{10,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Armoured_Double_50m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Armoured Double 50m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_armoured_double_50m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Armoured_Double_50m.jpg";
		mapSize=50;
		FST_wallSnap[]=
		{
			{-25,1.475,270,"S",4.2,"W"},
			{25,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Single_Corner_Outer: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Single Corner Outer";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_single_corner_outer.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Single_Corner_Outer.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{-1.475,5,0,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Single_Corner_Inner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Single Corner Inner";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_single_corner_inner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Single_Corner_Inner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{1.475,-5,180,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Double_Corner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Double Corner";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_double_corner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Double_Corner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{-1.475,5,0,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Armoured_Double_Corner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Armoured Double Corner";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_armoured_double_corner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Armoured_Double_Corner.jpg";
		mapSize=15;
		FST_wallSnap[]=
		{
			{-7.5,1.475,270,"S",4.2,"W"},
			{-1.475,7.5,0,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Single_TJunction: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Single T-Junction";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_single_tjunction.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Single_TJunction.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"},
			{0,5,0,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Double_TJunction: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Double T-Junction";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_double_tjunction.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Double_TJunction.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"},
			{0,5,0,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Double_Cross: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Double Cross";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_double_cross.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Double_Cross.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{5,1.475,90,"S",4.2,"W"},
			{0,5,0,"S",4.2,"W"},
			{0,-2.05,180,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Single_Corner45_Outer: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Single Corner 45 deg Outer";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_single_corner45_outer.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Single_Corner45_Outer.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{2.4926,4.5785,45,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Single_Corner45_Inner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Single Corner 45 deg Inner";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_single_corner45_inner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Single_Corner45_Inner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{4.5785,-2.4926,135,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Double_Corner45: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Double Corner 45 deg";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_double_corner45.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Double_Corner45.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{2.4926,4.5785,45,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Single_Filler_2m5: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Single Filler (2.5m)";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_single_filler_2m5.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Single_Filler_2m5.jpg";
		mapSize=2.5;
		FST_wallSnap[]=
		{
			{-1.25,1.475,270,"L",4.2,"W"},
			{1.25,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Double_Filler_2m5: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Double Filler (2.5m)";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_double_filler_2m5.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Double_Filler_2m5.jpg";
		mapSize=2.5;
		FST_wallSnap[]=
		{
			{-1.25,1.475,270,"S",4.2,"W"},
			{1.25,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Single_End_Right: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Single End Right";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_single_end_right.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Single_End_Right.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"L",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Single_End_Left: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Single End Left";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_single_end_left.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Single_End_Left.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{2.5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Cover_Double_End: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Double End";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_cover_double_end.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Double_End.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Firing_Ports_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Firing Ports 5m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_firing_ports_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Firing_Ports_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"L",4.2,"W"},
			{2.5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Firing_Ports_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Firing Ports 10m";
		editorSubcategory="FST_BaseWallsCover";
		model="41st_Props\Walls\fst_basewall_firing_ports_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Firing_Ports_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"}
		};
	};
	class FST_BaseWall_Divider_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Divider 5m";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_divider_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Divider_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"S",4.2,"W"},
			{2.5,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Divider_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Divider 10m";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_divider_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Divider_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{5,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Divider_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Divider 20m";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_divider_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Divider_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,1.475,270,"S",4.2,"W"},
			{10,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Divider_50m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Divider 50m";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_divider_50m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Divider_50m.jpg";
		mapSize=50;
		FST_wallSnap[]=
		{
			{-25,1.475,270,"S",4.2,"W"},
			{25,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Divider_Corner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Divider Corner";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_divider_corner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Divider_Corner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{-1.475,5,0,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Divider_TJunction: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Divider T-Junction";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_divider_tjunction.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Divider_TJunction.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{5,1.475,90,"S",4.2,"W"},
			{0,5,0,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Divider_Cross: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Divider Cross";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_divider_cross.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Divider_Cross.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{5,1.475,90,"S",4.2,"W"},
			{0,5,0,"S",4.2,"W"},
			{0,-2.05,180,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Divider_Gate_Personnel: FST_BaseWall_Gate_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Divider Gate Personnel";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_divider_gate_personnel.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Divider_Gate_Personnel.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"S",4.2,"W"},
			{2.5,1.475,90,"S",4.2,"W"},
			{0,0.65,180,"S",0,"TP"},
			{0,2.3,0,"S",0,"TP"}
		};
		FST_wallLights[]=
		{
			{0,-0.5,2.6,0.35,0},
			{0,3.5,2.6,0.35,0}
		};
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
				displayName="Open Gate";
				displayNameDefault="<img image='\A3\Ui_f\data\IGUI\Cfg\Actions\open_door_ca.paa' size='2.5' />";
				position="console_1";
				radius=1.9;
				onlyForPlayer=0;
				priority=6;
				condition="(this animationSourcePhase 'Door_source') < 0.002";
				statement="this animateSource ['Console_source',1,true]; this animateSource ['Door_source',1]";
			};
			class CloseGate_1: OpenGate_1
			{
				displayName="Close Gate";
				condition="(this animationSourcePhase 'Door_source') > 0.998";
				statement="this animateSource ['Console_source',0,true]; this animateSource ['Door_source',0]";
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
	};
	class FST_BaseWall_Divider_Corner45: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Divider Corner 45 deg";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_divider_corner45.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Divider_Corner45.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{2.4926,4.5785,45,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Divider_Filler_2m5: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Divider Filler (2.5m)";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_divider_filler_2m5.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Divider_Filler_2m5.jpg";
		mapSize=2.5;
		FST_wallSnap[]=
		{
			{-1.25,1.475,270,"S",4.2,"W"},
			{1.25,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Divider_End: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Divider End";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_divider_end.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Divider_End.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Partition_Corner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Partition Corner";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_partition_corner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Partition_Corner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",5.4,"W"},
			{-1.475,5,0,"S",5.4,"W"}
		};
	};
	class FST_BaseWall_Partition_TJunction: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Partition T-Junction";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_partition_tjunction.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Partition_TJunction.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",5.4,"W"},
			{5,1.475,90,"S",5.4,"W"},
			{0,5,0,"S",5.4,"W"}
		};
	};
	class FST_BaseWall_Partition_Low_Corner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Partition Low Corner";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_partition_low_corner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Partition_Low_Corner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",2.7,"W"},
			{-1.475,5,0,"S",2.7,"W"}
		};
	};
	class FST_BaseWall_Partition_Low_TJunction: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Partition Low T-Junction";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_partition_low_tjunction.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Partition_Low_TJunction.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",2.7,"W"},
			{5,1.475,90,"S",2.7,"W"},
			{0,5,0,"S",2.7,"W"}
		};
	};
	class FST_BaseWall_Ramp_End_High: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Ramp End High";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_ramp_end_high.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Ramp_End_High.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{5,1.475,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Platform_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Platform 5m";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_platform_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Platform_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{0,-2.5,180,"S",4.2,"W"},
			{0,2.5,0,"S",4.2,"W"},
			{-2.5,0,270,"S",4.2,"W"},
			{2.5,0,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Platform_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Platform 10m";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_platform_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Platform_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{0,-5,180,"S",4.2,"W"},
			{0,5,0,"S",4.2,"W"},
			{-5,0,270,"S",4.2,"W"},
			{5,0,90,"S",4.2,"W"},
			{-2.5,-5,180,"S",4.2,"W"},
			{-2.5,5,0,"S",4.2,"W"},
			{-5,-2.5,270,"S",4.2,"W"},
			{5,-2.5,90,"S",4.2,"W"},
			{2.5,-5,180,"S",4.2,"W"},
			{2.5,5,0,"S",4.2,"W"},
			{-5,2.5,270,"S",4.2,"W"},
			{5,2.5,90,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Platform_Cover_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Platform Cover 10m";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_platform_cover_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Platform_Cover_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{0,-5,180,"S",4.2,"W"},
			{-2.5,-5,180,"S",4.2,"W"},
			{2.5,-5,180,"S",4.2,"W"}
		};
	};
	class FST_BaseWall_Partition_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Partition 5m";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_partition_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Partition_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"S",5.4,"W"},
			{2.5,1.475,90,"S",5.4,"W"}
		};
	};
	class FST_BaseWall_Partition_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Partition 10m";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_partition_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Partition_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",5.4,"W"},
			{5,1.475,90,"S",5.4,"W"}
		};
	};
	class FST_BaseWall_Partition_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Partition 20m";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_partition_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Partition_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,1.475,270,"S",5.4,"W"},
			{10,1.475,90,"S",5.4,"W"}
		};
	};
	class FST_BaseWall_Partition_Low_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Partition Low 5m";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_partition_low_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Partition_Low_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,1.475,270,"S",2.7,"W"},
			{2.5,1.475,90,"S",2.7,"W"}
		};
	};
	class FST_BaseWall_Partition_Low_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Partition Low 10m";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_partition_low_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Partition_Low_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",2.7,"W"},
			{5,1.475,90,"S",2.7,"W"}
		};
	};
	class FST_BaseWall_Partition_Low_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Partition Low 20m";
		editorSubcategory="FST_BaseWallsDividers";
		model="41st_Props\Walls\fst_basewall_partition_low_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Partition_Low_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,1.475,270,"S",2.7,"W"},
			{10,1.475,90,"S",2.7,"W"}
		};
	};
	class FST_BaseWall_Tower_Armoured: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Armoured";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_armoured.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Armoured.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1},
			{1.9,-0.3,7.4,0.25,1}
		};
	};
	class FST_BaseWall_Tower_Armoured_Roofed: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Armoured Roofed";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_armoured_roofed.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Armoured_Roofed.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1},
			{1.9,-0.3,7.4,0.25,1},
			{0,0.1,10.7,0.3,0}
		};
	};
	class FST_BaseWall_Tower_Cover_Single: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Cover Single";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_cover_single.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Cover_Single.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1},
			{1.9,-0.3,7.4,0.25,1}
		};
	};
	class FST_BaseWall_Tower_Cover_Single_Roofed: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Cover Single Roofed";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_cover_single_roofed.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Cover_Single_Roofed.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1},
			{1.9,-0.3,7.4,0.25,1},
			{0,0.1,10.7,0.3,0}
		};
	};
	class FST_BaseWall_Tower_Cover_Double: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Cover Double";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_cover_double.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Cover_Double.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{5,1.475,90,"S",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1},
			{1.9,-0.3,7.4,0.25,1}
		};
	};
	class FST_BaseWall_Tower_Cover_Double_Roofed: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Cover Double Roofed";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_cover_double_roofed.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Cover_Double_Roofed.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{5,1.475,90,"S",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1},
			{1.9,-0.3,7.4,0.25,1},
			{0,0.1,10.7,0.3,0}
		};
	};
	class FST_BaseWall_Tower_Divider: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Divider";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_divider.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Divider.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{5,1.475,90,"S",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1},
			{1.9,-0.3,7.4,0.25,1}
		};
	};
	class FST_BaseWall_Tower_Divider_Roofed: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Divider Roofed";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_divider_roofed.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Divider_Roofed.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{5,1.475,90,"S",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1},
			{1.9,-0.3,7.4,0.25,1},
			{0,0.1,10.7,0.3,0}
		};
	};
	class FST_BaseWall_Tower_Low_Armoured: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Low Armoured";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_low_armoured.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Low_Armoured.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{5,1.475,90,"R",1.5,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,4.7,0.25,1}
		};
	};
	class FST_BaseWall_Tower_Low_Armoured_Roofed: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Low Armoured Roofed";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_low_armoured_roofed.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Low_Armoured_Roofed.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{5,1.475,90,"R",1.5,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,4.7,0.25,1},
			{0,0.1,8,0.3,0}
		};
	};
	class FST_BaseWall_Tower_Low_Divider: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Low Divider";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_low_divider.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Low_Divider.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",1.5,"W"},
			{5,1.475,90,"S",1.5,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,4.7,0.25,1}
		};
	};
	class FST_BaseWall_Tower_Low_Divider_Roofed: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Low Divider Roofed";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_low_divider_roofed.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Low_Divider_Roofed.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",1.5,"W"},
			{5,1.475,90,"S",1.5,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,4.7,0.25,1},
			{0,0.1,8,0.3,0}
		};
	};
	class FST_BaseWall_Tower_Corner_Armoured: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Corner Armoured";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_corner_armoured.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Corner_Armoured.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{-1.475,5,0,"R",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,7.4,0.25,1}
		};
	};
	class FST_BaseWall_Tower_Corner_Armoured_Roofed: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Corner Armoured Roofed";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_corner_armoured_roofed.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Corner_Armoured_Roofed.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{-1.475,5,0,"R",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,7.4,0.25,1},
			{0,0.1,10.7,0.3,0}
		};
	};
	class FST_BaseWall_Tower_Corner_Divider: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Corner Divider";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_corner_divider.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Corner_Divider.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{-1.475,5,0,"S",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,7.4,0.25,1}
		};
	};
	class FST_BaseWall_Tower_Corner_Divider_Roofed: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Corner Divider Roofed";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_corner_divider_roofed.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Corner_Divider_Roofed.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",4.2,"W"},
			{-1.475,5,0,"S",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,7.4,0.25,1},
			{0,0.1,10.7,0.3,0}
		};
	};
	class FST_BaseWall_Tower_Low_Corner_Armoured: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Low Corner Armoured";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_low_corner_armoured.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Low_Corner_Armoured.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{-1.475,5,0,"R",1.5,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,4.7,0.25,1}
		};
	};
	class FST_BaseWall_Tower_Low_Corner_Armoured_Roofed: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Low Corner Armoured Roofed";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_low_corner_armoured_roofed.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Low_Corner_Armoured_Roofed.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{-1.475,5,0,"R",1.5,"W"}
		};
		FST_wallLights[]=
		{
			{1.9,-0.3,4.7,0.25,1},
			{0,0.1,8,0.3,0}
		};
	};
	class FST_BaseWall_Tower_Standalone_4m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Standalone 4m";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_standalone_4m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Standalone_4m.jpg";
		mapSize=6.3;
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1}
		};
	};
	class FST_BaseWall_Tower_Standalone_4m_Roofed: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Standalone 4m Roofed";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_standalone_4m_roofed.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Standalone_4m_Roofed.jpg";
		mapSize=6.3;
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1},
			{0,0.1,6.5,0.3,0}
		};
	};
	class FST_BaseWall_Tower_Standalone_8m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Standalone 8m";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_standalone_8m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Standalone_8m.jpg";
		mapSize=6.3;
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1},
			{1.9,-0.3,7.4,0.25,1}
		};
	};
	class FST_BaseWall_Tower_Standalone_8m_Roofed: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Standalone 8m Roofed";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_standalone_8m_roofed.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Standalone_8m_Roofed.jpg";
		mapSize=6.3;
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1},
			{1.9,-0.3,7.4,0.25,1},
			{0,0.1,10.7,0.3,0}
		};
	};
	class FST_BaseWall_Tower_Standalone_12m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Standalone 12m";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_standalone_12m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Standalone_12m.jpg";
		mapSize=6.3;
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1},
			{1.9,-0.3,7.4,0.25,1},
			{1.9,-0.3,11.6,0.25,1}
		};
	};
	class FST_BaseWall_Tower_Standalone_12m_Roofed: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tower Standalone 12m Roofed";
		editorSubcategory="FST_BaseWallsTowers";
		model="41st_Props\Walls\fst_basewall_tower_standalone_12m_roofed.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tower_Standalone_12m_Roofed.jpg";
		mapSize=6.3;
		FST_wallLights[]=
		{
			{1.9,-0.3,3.2,0.25,1},
			{1.9,-0.3,7.4,0.25,1},
			{1.9,-0.3,11.6,0.25,1},
			{0,0.1,14.9,0.3,0}
		};
	};
	class FST_BaseWall_Bunker_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Bunker 10m";
		editorSubcategory="FST_BaseWallsBunkers";
		model="41st_Props\Walls\fst_basewall_bunker_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Bunker_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{0,1.1,2.3,0.2,1}
		};
	};
	class FST_BaseWall_Cover_Single_Bunker_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Cover Single Bunker 10m";
		editorSubcategory="FST_BaseWallsBunkers";
		model="41st_Props\Walls\fst_basewall_cover_single_bunker_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Cover_Single_Bunker_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{0,1.1,2.3,0.2,1}
		};
	};
	class FST_BaseWall_Bunker_Projecting_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Bunker Projecting 10m";
		editorSubcategory="FST_BaseWallsBunkers";
		model="41st_Props\Walls\fst_basewall_bunker_projecting_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Bunker_Projecting_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",4.2,"W"},
			{5,1.475,90,"R",4.2,"W"}
		};
		FST_wallLights[]=
		{
			{0,1.1,2.3,0.2,1},
			{0,-2.9,2.3,0.2,1}
		};
	};
	class FST_BaseWall_Low_Emplacement_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Emplacement 10m";
		editorSubcategory="FST_BaseWallsBunkers";
		model="41st_Props\Walls\fst_basewall_low_emplacement_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Emplacement_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{5,1.475,90,"R",1.5,"W"}
		};
	};
	class FST_BaseWall_Low_Emplacement_Covered_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Emplacement Covered 10m";
		editorSubcategory="FST_BaseWallsBunkers";
		model="41st_Props\Walls\fst_basewall_low_emplacement_covered_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Emplacement_Covered_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"L",1.5,"W"},
			{5,1.475,90,"R",1.5,"W"}
		};
		FST_wallLights[]=
		{
			{0,1.2,1.9,0.15,1}
		};
	};
	class FST_BaseWall_Low_Bunker_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Low Bunker 10m";
		editorSubcategory="FST_BaseWallsBunkers";
		model="41st_Props\Walls\fst_basewall_low_bunker_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Low_Bunker_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,1.475,270,"S",1.5,"W"},
			{5,1.475,90,"S",1.5,"W"}
		};
		FST_wallLights[]=
		{
			{0,1.2,1.9,0.15,1}
		};
	};
	class FST_BaseWall_Tunnel_5m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tunnel 5m";
		editorSubcategory="FST_BaseWallsTunnels";
		model="41st_Props\Walls\fst_basewall_tunnel_5m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tunnel_5m.jpg";
		mapSize=5;
		FST_wallSnap[]=
		{
			{-2.5,0,270,"S",0,"TP"},
			{2.5,0,90,"S",0,"TP"}
		};
		FST_wallLights[]=
		{
			{0,0,2.8,0.22,1}
		};
	};
	class FST_BaseWall_Tunnel_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tunnel 10m";
		editorSubcategory="FST_BaseWallsTunnels";
		model="41st_Props\Walls\fst_basewall_tunnel_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tunnel_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,0,270,"S",0,"TP"},
			{5,0,90,"S",0,"TP"}
		};
		FST_wallLights[]=
		{
			{0,0,2.8,0.3,1}
		};
	};
	class FST_BaseWall_Tunnel_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tunnel 20m";
		editorSubcategory="FST_BaseWallsTunnels";
		model="41st_Props\Walls\fst_basewall_tunnel_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tunnel_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,0,270,"S",0,"TP"},
			{10,0,90,"S",0,"TP"}
		};
		FST_wallLights[]=
		{
			{-5,0,2.8,0.3,1},
			{5,0,2.8,0.3,1}
		};
	};
	class FST_BaseWall_Tunnel_Corner: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tunnel Corner";
		editorSubcategory="FST_BaseWallsTunnels";
		model="41st_Props\Walls\fst_basewall_tunnel_corner.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tunnel_Corner.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,0,270,"S",0,"TP"},
			{0,5,0,"S",0,"TP"}
		};
		FST_wallLights[]=
		{
			{-2,0,2.8,0.22,1}
		};
	};
	class FST_BaseWall_Tunnel_Vehicle_10m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tunnel Vehicle 10m";
		editorSubcategory="FST_BaseWallsTunnels";
		model="41st_Props\Walls\fst_basewall_tunnel_vehicle_10m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tunnel_Vehicle_10m.jpg";
		mapSize=10;
		FST_wallSnap[]=
		{
			{-5,0,270,"S",0,"TV"},
			{5,0,90,"S",0,"TV"}
		};
		FST_wallLights[]=
		{
			{0,0,3.8,0.6,1}
		};
	};
	class FST_BaseWall_Tunnel_Vehicle_20m: FST_BaseWall_Base
	{
		scope=2;
		scopeCurator=2;
		displayName="[41st] Base Wall Tunnel Vehicle 20m";
		editorSubcategory="FST_BaseWallsTunnels";
		model="41st_Props\Walls\fst_basewall_tunnel_vehicle_20m.p3d";
		editorPreview="41st_Props\Walls\Previews\FST_BaseWall_Tunnel_Vehicle_20m.jpg";
		mapSize=20;
		FST_wallSnap[]=
		{
			{-10,0,270,"S",0,"TV"},
			{10,0,90,"S",0,"TV"}
		};
		FST_wallLights[]=
		{
			{-5,0,3.8,0.6,1},
			{5,0,3.8,0.6,1}
		};
	};
