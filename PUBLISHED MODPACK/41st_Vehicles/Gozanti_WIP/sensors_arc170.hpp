class SensorsManagerComponent
{
	class Components
	{
		class IRSensorComponent: SensorTemplateIR
		{
			class AirTarget
			{
				minRange=0;
				maxRange=8000;
				objectDistanceLimitCoef=-1;
				viewDistanceLimitCoef=1;
			};
			class GroundTarget
			{
				minRange=0;
				maxRange=6000;
				objectDistanceLimitCoef=1;
				viewDistanceLimitCoef=1;
			};
			angleRangeHorizontal=360;
			angleRangeVertical=360;
			maxTrackableSpeed=600;
			componentType="IRSensorComponent";
			typeRecognitionDistance=2000;
			maxFogSeeThrough=0.995;
			color[]={1,0,0,1};
			allowsMarking=1;
			groundNoiseDistanceCoef=-1;
			maxGroundNoiseDistance=-1;
			minSpeedThreshold=0;
			maxSpeedThreshold=0;
			animDirection="";
			aimDown=0;
			minTrackableSpeed=-1e+010;
			minTrackableATL=-1e+010;
			maxTrackableATL=1e+010;
		};
		class VisualSensorComponent: SensorTemplateVisual
		{
			class AirTarget
			{
				minRange=0;
				maxRange=10000;
				objectDistanceLimitCoef=-1;
				viewDistanceLimitCoef=1;
			};
			class GroundTarget
			{
				minRange=0;
				maxRange=6000;
				objectDistanceLimitCoef=1;
				viewDistanceLimitCoef=1;
			};
			angleRangeHorizontal=360;
			angleRangeVertical=360;
			maxTrackableSpeed=100;
			aimDown=1;
			animDirection="";
			componentType="VisualSensorComponent";
			nightRangeCoef=0;
			maxFogSeeThrough=0.94;
			color[]={1,1,0.5,0.80000001};
			typeRecognitionDistance=2000;
			allowsMarking=1;
			groundNoiseDistanceCoef=-1;
			maxGroundNoiseDistance=-1;
			minSpeedThreshold=0;
			maxSpeedThreshold=0;
			minTrackableSpeed=-1e+010;
			minTrackableATL=-1e+010;
			maxTrackableATL=1e+010;
		};
		class PassiveRadarSensorComponent: SensorTemplatePassiveRadar
		{
			componentType="PassiveRadarSensorComponent";
			class AirTarget
			{
				minRange=0;
				maxRange=32000;
				objectDistanceLimitCoef=-1;
				viewDistanceLimitCoef=-1;
			};
			class GroundTarget
			{
				minRange=0;
				maxRange=20000;
				objectDistanceLimitCoef=-1;
				viewDistanceLimitCoef=-1;
			};
			typeRecognitionDistance=8000;
			angleRangeHorizontal=360;
			angleRangeVertical=360;
			groundNoiseDistanceCoef=-1;
			maxGroundNoiseDistance=-1;
			minSpeedThreshold=0;
			maxSpeedThreshold=0;
			animDirection="";
			aimDown=0;
			color[]={0.5,1,0.5,0.5};
			minTrackableSpeed=-1e+010;
			maxTrackableSpeed=1e+010;
			minTrackableATL=-1e+010;
			maxTrackableATL=1e+010;
			allowsMarking=0;
		};
		class ActiveRadarSensorComponent: SensorTemplateActiveRadar
		{
			class AirTarget
			{
				minRange=0;
				maxRange=14000;
				objectDistanceLimitCoef=-1;
				viewDistanceLimitCoef=-1;
			};
			class GroundTarget
			{
				minRange=0;
				maxRange=14000;
				objectDistanceLimitCoef=-1;
				viewDistanceLimitCoef=-1;
			};
			typeRecognitionDistance=10000;
			angleRangeHorizontal=360;
			angleRangeVertical=360;
			groundNoiseDistanceCoef=0.2;
			componentType="ActiveRadarSensorComponent";
			maxGroundNoiseDistance=200;
			minSpeedThreshold=30;
			maxSpeedThreshold=40;
			color[]={0,1,1,1};
			allowsMarking=1;
			animDirection="";
			aimDown=0;
			minTrackableSpeed=-1e+010;
			maxTrackableSpeed=1e+010;
			minTrackableATL=-1e+010;
			maxTrackableATL=1e+010;
		};
		class LaserSensorComponent: SensorTemplateLaser
		{
			componentType="LaserSensorComponent";
			class AirTarget
			{
				minRange=0;
				maxRange=6000;
				objectDistanceLimitCoef=-1;
				viewDistanceLimitCoef=-1;
			};
			class GroundTarget
			{
				minRange=0;
				maxRange=6000;
				objectDistanceLimitCoef=-1;
				viewDistanceLimitCoef=-1;
			};
			angleRangeHorizontal=360;
			angleRangeVertical=360;
			typeRecognitionDistance=0;
			color[]={1,1,1,0};
			allowsMarking=1;
			groundNoiseDistanceCoef=-1;
			maxGroundNoiseDistance=-1;
			minSpeedThreshold=0;
			maxSpeedThreshold=0;
			animDirection="";
			aimDown=0;
			minTrackableSpeed=-1e+010;
			maxTrackableSpeed=1e+010;
			minTrackableATL=-1e+010;
			maxTrackableATL=1e+010;
		};
		class NVSensorComponent: SensorTemplateNV
		{
			componentType="NVSensorComponent";
			color[]={1,1,1,0};
			typeRecognitionDistance=0;
			class AirTarget
			{
				minRange=0;
				maxRange=8000;
				objectDistanceLimitCoef=-1;
				viewDistanceLimitCoef=-1;
			};
			class GroundTarget
			{
				minRange=0;
				maxRange=8000;
				objectDistanceLimitCoef=-1;
				viewDistanceLimitCoef=-1;
			};
			angleRangeHorizontal=360;
			angleRangeVertical=360;
			allowsMarking=1;
			groundNoiseDistanceCoef=-1;
			maxGroundNoiseDistance=-1;
			minSpeedThreshold=0;
			maxSpeedThreshold=0;
			animDirection="";
			aimDown=0;
			minTrackableSpeed=-1e+010;
			maxTrackableSpeed=1e+010;
			minTrackableATL=-1e+010;
			maxTrackableATL=1e+010;
		};
	};
};
