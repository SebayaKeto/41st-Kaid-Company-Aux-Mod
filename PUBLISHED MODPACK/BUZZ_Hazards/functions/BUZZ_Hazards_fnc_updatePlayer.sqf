// Update player
params ["_def"];
private _hasDevice = [_def] call BUZZ_Hazards_fnc_playerHasDevice;

[_def, _hasDevice] call BUZZ_Hazards_fnc_updateMonitor;

if ("onPlayerTick" in _def) then {[player, _def, _hasDevice] call (_def get "onPlayerTick")};

if (_hasDevice && {[_def, "detectorClicks", false] call BUZZ_Hazards_fnc_val}) then {
    // Monitor panel
    private _match = toLower ((_def get "monitor") getOrDefault ["panelMatch", _def get "prefix"]);
    private _panelOpen = ["left", "right"] findIf {_match in toLower str (infoPanel _x)} > -1;
    if (!_panelOpen) exitWith {};
    (player getVariable [(_def get "prefix") + "_exposure", [-1, false, false]]) params ["_tier", "_safe", "_decon"];
    if (!_safe && {!_decon} && {_tier >= 0}) then {
        private _cls = ((_def get "tiers") select _tier) getOrDefault ["detectorSound", ""];
        if (_cls == "") exitWith {};
        playSoundUI [_cls, [_def, "detectorVolume", 1] call BUZZ_Hazards_fnc_val];
        // Nearby clicks
        private _range = [_def, "detectorRange", 10] call BUZZ_Hazards_fnc_val;
        private _near = if (!isNull objectParent player) then {[]} else {
            allPlayers select {_x != player && {_x distance player <= _range + 5}}
        };
        if (_near isNotEqualTo []) then {["BUZZ_Hazards_say3D", [player, _cls, _range, 1], _near] call CBA_fnc_targetEvent};
    };
};
