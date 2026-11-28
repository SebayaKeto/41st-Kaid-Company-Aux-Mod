    class VehicleSystemsDisplayManagerComponentLeft: DefaultVehicleSystemsDisplayManagerLeft
    {
        defaultDisplay="EmptyDisplay";
        class Components
        {
            class EmptyDisplay
            {
                componentType="EmptyDisplayComponent";
            };
            class MinimapDisplay
            {
                componentType="MinimapDisplayComponent";
                resource="RscCustomInfoMiniMap";
            };
            class VehicleDriverDisplay
            {
                componentType="TransportFeedDisplayComponent";
                source="Driver";
            };
            class VehicleMissileDisplay
            {
                componentType="TransportFeedDisplayComponent";
                source="Missile";
            };
            class SensorDisplay
            {
                componentType="SensorsDisplayComponent";
                range[]={4000,6000,8000,12000};
                resource="RscCustomInfoSensors";
            };
            class CrewDisplay
            {
                componentType = "CrewDisplayComponent";
                resource = "RscCustomInfoCrew";
            };
        };
    };
    class VehicleSystemsDisplayManagerComponentRight: DefaultVehicleSystemsDisplayManagerRight
    {
        defaultDisplay="SensorDisplay";
        class Components
        {
            class EmptyDisplay
            {
                componentType="EmptyDisplayComponent";
            };
            class MinimapDisplay
            {
                componentType="MinimapDisplayComponent";
                resource="RscCustomInfoMiniMap";
            };
            class VehicleDriverDisplay
            {
                componentType="TransportFeedDisplayComponent";
                source="Driver";
            };
            class VehicleMissileDisplay
            {
                componentType="TransportFeedDisplayComponent";
                source="Missile";
            };
            class SensorDisplay
            {
                componentType="SensorsDisplayComponent";
                range[]={4000,6000,8000,12000};
                resource="RscCustomInfoSensors";
            };
            class CrewDisplay
            {
                componentType = "CrewDisplayComponent";
                resource = "RscCustomInfoCrew";
            };
        };
    };
