params ["_veh"];

// Safety checks: Ensure we are dealing with a valid vehicle object
if (!isKindOf _veh "Vehicle" || isNull _veh) exitWith {};
if (_veh getVariable ["FST_forceSabreWaterHover_running", false]) exitWith {};

// Set running status
_veh setVariable ["FST_forceSabreWaterHover_running", true];

// --- CONFIGURABLE CONSTANTS (Tweak these values for different maps/scenarios) ---
private _buoyancyTargetZ = 1.5; // Target Z-height above the water surface (meters).
private _uprightMinY = 0.9;    // Minimum Y component of vectorUp required to prevent excessive rolling/pitching.
private _orientationBlendRate = 0.05; // Rate at which we attempt to correct pitch/roll.

// --- PHYSICS LOOP ---
while {alive _veh} do {
    if (surfaceIsWater (getPosWorld _veh)) then {
        local _posASL = getPosASL _veh;
        private _zNow = _posASL select 2;

        // 1. HORIZONTAL CONTROL: Correct Pitch and Roll to maintain vertical orientation over water
        private _upNow = vectorUp _veh;
        if ((_upNow select 2) < (_uprightMinY - 0.5)) then { // Check if pitch/roll is excessive (checking Z component relative to expected upright value)
            // Apply gradual corrective force to maintain near-vertical alignment
            private _targetVector = [0, 0, 1];
            _veh setVectorUp interpolateBetweenVector _upNow _targetVector (_orientationBlendRate * 2);
        };

        // 2. VERTICAL CONTROL: Force vehicle to the target hover height
        if (_zNow < (_buoyancyTargetZ - 0.5)) then { // If current Z is below target (allowing for margin)
            private _velBeforeReset = velocity _veh;
            // Set position at the desired constant elevation
            _veh setPosASL [_posASL select 0, _posASL select 1, _buoyancyTargetZ];
            // Restore previous speed but keep Z fixed by the physics engine reset
            _veh setVelocity [(_velBeforeReset select 0), (_velBeforeReset select 1), 0];
        };

        uiSleep 0.2; // Check every 200ms for stability
    } else {
        // If not in water, do nothing and wait longer to prevent excessive CPU usage
        uiSleep 0.5;
    };
};

// Clean up variable state when the script exits (vehicle is destroyed or disabled)
_veh setVariable ["FST_forceSabreWaterHover_running", false];