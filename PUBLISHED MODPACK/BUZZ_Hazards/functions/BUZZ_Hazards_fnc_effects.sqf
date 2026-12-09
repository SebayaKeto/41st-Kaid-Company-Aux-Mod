// Hazard effects
params ["_unit", "_def", "_dose", "_dt"];
private _p = _def get "prefix";
private _hasAce = !isNil "ace_medical_fnc_adjustPainLevel";
private _V = BUZZ_Hazards_fnc_val;

{
    private _fx = _x;
    private _type = _fx getOrDefault ["type", ""];
    private _state = format ["%1_fx_%2", _p, _fx get "key"];
    private _on = ([_fx, "master", true] call _V) && {[_fx, "enabled", true] call _V};
    private _from = [_fx, "dose", 100] call _V;
    private _above = _on && {_from < 100} && {_dose >= _from};

    switch (_type) do {
        case "pain": {
            if (_above && _hasAce) then {
                private _target = linearConversion [_from, 100, _dose, [_fx, "painMin", 0.3] call _V, [_fx, "painMax", 0.8] call _V, true];
                private _pain = _unit getVariable ["ace_medical_pain", 0];
                if (_pain < _target) then {
                    [_unit, (_target - _pain) min (0.05 * _dt)] call ace_medical_fnc_adjustPainLevel;
                };
            };
        };
        case "fracture": {
            if (_above && _hasAce) then {
                private _fractures = +(_unit getVariable ["ace_medical_fractures", [0, 0, 0, 0, 0, 0]]);
                private _intact = [2, 3, 4, 5] select {(_fractures select _x) == 0};
                private _first = !(_unit getVariable [_state, false]);
                if (_intact isNotEqualTo [] && {_first || {random 1 < _dt / ([_fx, "interval", 180] call _V)}}) then {
                    private _part = selectRandom _intact;
                    _fractures set [_part, 1];
                    _unit setVariable ["ace_medical_fractures", _fractures, true];
                    ["ace_medical_fracture", [_unit, _part]] call CBA_fnc_localEvent;
                    if (!isNil "ace_medical_engine_fnc_updateDamageEffects") then {[_unit] call ace_medical_engine_fnc_updateDamageEffects};
                };
                _unit setVariable [_state, true];
            } else {
                _unit setVariable [_state, false];
            };
        };
        case "bleed": {
            if (_above && _hasAce) then {
                private _first = !(_unit getVariable [_state, false]);
                if (_first || {random 1 < _dt / ([_fx, "interval", 60] call _V)}) then {
                    [_unit, ([_fx, "damage", 0.15] call _V) + random ([_fx, "damageRandom", 0.15] call _V), selectRandom (_fx getOrDefault ["bodyParts", ["Body", "LeftArm", "RightArm", "LeftLeg", "RightLeg"]]), _fx getOrDefault ["woundType", "stab"]] call ace_medical_fnc_addDamageToUnit;
                };
                _unit setVariable [_state, true];
            } else {
                _unit setVariable [_state, false];
            };
        };
        case "blackout": {
            if (_above && _hasAce && {random 1 < _dt / ([_fx, "interval", 90] call _V)} && {!(_unit getVariable ["ACE_isUnconscious", false])}) then {
                [_unit, true, ([_fx, "duration", 8] call _V) + random ([_fx, "durationRandom", 12] call _V), true] call ace_medical_fnc_setUnconscious;
            };
        };
        case "sound": {
            // Body sounds
            if (_above
                && {!(_unit getVariable ["ACE_isUnconscious", false])} && {lifeState _unit != "INCAPACITATED"}
                && {CBA_missionTime - (_unit getVariable [_state, -100]) > ([_fx, "minGap", 5] call _V)}) then {
                private _interval = [_fx, "interval", 60] call _V;
                _interval = linearConversion [_from, 100, _dose, _interval, _interval / ([_fx, "speedUp", 4] call _V), true];
                if (random 1 < _dt / _interval) then {
                    _unit setVariable [_state, CBA_missionTime];
                    private _cls = selectRandom (_fx getOrDefault ["classes", []]);
                    if (isNil "_cls") exitWith {};
                    private _pitch = 0.9 + random 0.2;
                    private _range = [_fx, "range", 20] call _V;
                    if (hasInterface && {_unit == player}) then {playSoundUI [_cls, [_fx, "volume", 1] call _V, _pitch]};
                    private _near = allPlayers select {_x != _unit && {_x distance _unit <= _range + 5}};
                    if (_near isNotEqualTo []) then {["BUZZ_Hazards_say3D", [_unit, _cls, _range, _pitch], _near] call CBA_fnc_targetEvent};
                };
            };
        };
        case "custom": {
            if (_on) then {[_unit, _def, _dose, _dt, _fx, _above] call (_fx get "code")};
        };
    };
} forEach (_def get "effects");
