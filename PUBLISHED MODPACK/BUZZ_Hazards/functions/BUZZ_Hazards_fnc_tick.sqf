// Main loop
private _now = CBA_missionTime;
private _dt = _now - (missionNamespace getVariable ["BUZZ_Hazards_lastTick", _now]);
BUZZ_Hazards_lastTick = _now;
if (_dt <= 0 || {_dt > 5}) exitWith {};

// Skip protected units
private _inZeus = hasInterface && {
    !isNull findDisplay 312 || {!isNull (missionNamespace getVariable ["bis_fnc_moduleRemoteControl_unit", objNull])}
};
private _filter = {
    _this select {
        isDamageAllowed _x
        && {!(_inZeus && {_x == player})}
        && {isNull (_x getVariable ["bis_fnc_moduleRemoteControl_owner", objNull])}
    }
};
private _players = (allPlayers select {local _x && {alive _x} && {!(_x isKindOf "HeadlessClient_F")}}) call _filter;
private _all = nil;

{
    private _def = BUZZ_Hazards_registry get _x;
    private _on = [_def] call BUZZ_Hazards_fnc_isOn;
    if (!_on && {_def getOrDefault ["#wasOn", true]}) then {
        // Switched off
        _def set ["#wasOn", false];
        private _p = _def get "prefix";
        {
            private _last = _x getVariable [_p + "_lastTier", -1];
            if (_last != -1) then {
                _x setVariable [_p + "_lastTier", -1];
                if ("onTierChange" in _def) then {[_x, _def, _last, -1] call (_def get "onTierChange")};
            };
        } forEach (allUnits select {local _x});
        if ("onDisabled" in _def) then {[_def] call (_def get "onDisabled")};
    };
    if (_on) then {
        _def set ["#wasOn", true];
        private _p = _def get "prefix";
        private _zones = (missionNamespace getVariable [_p + "_zones", []]) select {!isNull _x};
        missionNamespace setVariable [_p + "_zones", _zones];
        private _active = _zones select {
            (_x getVariable [_p + "_active", true]) && {([_x] call (_x getVariable [_p + "_condition", {true}])) isEqualTo true}
        };
        missionNamespace setVariable [_p + "_activeZones", _active];

        // Zeus zones
        private _radiusVar = _p + "_radius";
        private _areaVar = _p + "_areas";
        {
            private _r = _x getVariable _radiusVar;
            if (!isNil "_r" && {!(_x getVariable [_p + "_mapWide", false])}) then {_x setVariable [_areaVar, [[getPosATL _x, _r, _r, 0, false, -1]]]};
        } forEach _zones;

        private _units = if ([_def, "affectAI", false] call BUZZ_Hazards_fnc_val) then {
            if (isNil "_all") then {_all = (allUnits select {local _x}) call _filter};
            _all
        } else {_players};

        // AI update slices
        private _updVar = _p + "_upd";
        {
            private _u = _x;
            private _udt = _dt;
            if (!isPlayer _u) then {
                private _last = _u getVariable _updVar;
                if (isNil "_last") then {_last = _now - 1 - random 4; _u setVariable [_updVar, _last]};
                _udt = _now - _last;
                if (_udt < 5) then {continue};
                _u setVariable [_updVar, _now];
                _udt = _udt min 10;
            };
            [_u, _def, [_u, _active, _def] call BUZZ_Hazards_fnc_getExposure, _udt] call BUZZ_Hazards_fnc_updateUnit;
        } forEach _units;

        if (hasInterface) then {[_def] call BUZZ_Hazards_fnc_updatePlayer};
    };
} forEach BUZZ_Hazards_order;
