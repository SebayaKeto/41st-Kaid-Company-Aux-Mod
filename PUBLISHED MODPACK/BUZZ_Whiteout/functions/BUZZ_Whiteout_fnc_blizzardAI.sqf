// Blizzard AI
private _on = ["blizzard"] call BUZZ_Hazards_fnc_isOn;
private _V = {missionNamespace getVariable _this};

if (!_on) exitWith {
    if (missionNamespace getVariable ["BUZZ_WO_blizzardWasOn", false]) then {
        BUZZ_WO_blizzardWasOn = false;
        {[_x, false] call BUZZ_Whiteout_fnc_blizzardSkills} forEach (allUnits select {local _x});
    };
};
BUZZ_WO_blizzardWasOn = true;

private _sight = ["BUZZ_Blizzard_aiSight", 10] call _V;
private _hear = ["BUZZ_Blizzard_aiHearing", 15] call _V;
private _bxSight = ["BUZZ_Blizzard_bxSight", 20] call _V;
private _bxHear = ["BUZZ_Blizzard_bxHearing", 25] call _V;
private _halfFov = (["BUZZ_Blizzard_aiFov", 120] call _V) / 2;
private _ceiling = ["BUZZ_Blizzard_ceiling", 1000] call _V;
private _cache = createHashMap;
private _inB = {
    // Target in blizzard
    private _t = _this;
    _cache getOrDefaultCall [hashValue _t, {
        private _pos = getPosASL _t;
        (_ceiling <= 0 || {(_pos select 2) <= _ceiling}) && {(["blizzard", ASLToAGL _pos] call BUZZ_Hazards_fnc_sampleTier) >= 0}
    }, true]
};

// Group slices
private _slice = ((missionNamespace getVariable ["BUZZ_WO_aiSlice", 0]) + 1) mod 4;
BUZZ_WO_aiSlice = _slice;

{
    if ((_forEachIndex mod 4) != _slice) then {continue};
    private _grp = _x;
    private _members = (units _grp) select {alive _x && {local _x} && {!isPlayer _x}};
    if (_members isEqualTo []) then {continue};

    // Per unit skills
    {[_x, _x getVariable ["BUZZ_Blizzard_in", false]] call BUZZ_Whiteout_fnc_blizzardSkills} forEach _members;

    private _groupIn = _members findIf {_x getVariable ["BUZZ_Blizzard_in", false]} > -1;
    {
        private _t = _x;
        private _tIn = _t call _inB;
        if (!_groupIn && {!_tIn}) then {continue};
        private _noisy = speed _t > 4 || {!isNull objectParent _t} || {!(_t isKindOf "CAManBase")};
        private _perceived = _members findIf {
            private _m = _x;
            // Normal perception
            (!(_m getVariable ["BUZZ_Blizzard_in", false]) && {!_tIn}) || {
                private _bx = [_m] call BUZZ_Whiteout_fnc_isBX;
                private _d = _m distance _t;
                private _rel = _m getRelDir _t;
                (_noisy && {_d <= ([_hear, _bxHear] select _bx)})
                || {_d <= ([_sight, _bxSight] select _bx) && {_rel <= _halfFov || {_rel >= 360 - _halfFov}}}
            }
        } > -1;
        if (!_perceived) then {_grp forgetTarget _t};
    } forEach ((leader _grp) targets [true, 2000]);
} forEach (allGroups select {local leader _x && {!isPlayer leader _x}});
