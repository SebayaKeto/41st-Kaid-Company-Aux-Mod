// Medical menu entries
params ["_ctrl", "_target", "_selectionN", "_entries"];
private _painTexts = ["Status_NoPain", "Status_MildPain", "Status_Pain", "Status_SeverePain"] apply {localize ("STR_ACE_Medical_Treatment_" + _x)};
private _beforePain = {
    params ["_entry"];
    private _idx = (_entries apply {_x select 0}) findIf {_x in _painTexts};
    if (_idx > -1) then {_entries insert [_idx, [_entry]]} else {_entries pushBack _entry};
};

{
    private _def = BUZZ_Hazards_registry get _x;
    if ([_def] call BUZZ_Hazards_fnc_isOn && {[_def, "meter", true] call BUZZ_Hazards_fnc_val}) then {
        private _treatments = _def get "treatments";

        // Flush timers
        {
            private _label = _x getOrDefault ["menuLabel", ""];
            private _flush = _target getVariable [_x get "var", []];
            if (_label != "" && {_flush isNotEqualTo []}) then {
                _flush params ["_start", "", "_fastTime", "", "_slowTime"];
                private _left = (_fastTime max _slowTime) - (CBA_missionTime - _start);
                if (_left > 0) then {
                    private _entry = [format ["%1 [%2]", _label, [_left, "MM:SS"] call BIS_fnc_secondsToString], [1, 1, 1, 1]];
                    private _noIv = if (_x getOrDefault ["replacesNoIv", false]) then {(_entries apply {_x select 0}) find localize "STR_ACE_Medical_Treatment_Status_NoIv"} else {-1};
                    if (_noIv > -1) then {_entries set [_noIv, _entry]} else {[_entry] call _beforePain};
                };
            };
        } forEach (_treatments select {(_x getOrDefault ["type", ""]) == "flush"});

        // Timed timers
        {
            private _label = _x getOrDefault ["menuLabel", ""];
            private _left = (_target getVariable [_x get "var", -1]) - CBA_missionTime;
            if (_label != "" && {_left > 0}) then {
                [[format ["%1 [%2]", _label, [_left, "MM:SS"] call BIS_fnc_secondsToString], [1, 1, 1, 1]]] call _beforePain;
            };
        } forEach (_treatments select {(_x getOrDefault ["type", ""]) == "timed"});

        // Sickness level
        private _menu = _def get "menu";
        if (count _menu > 0 && {[_menu, "enabled", false] call BUZZ_Hazards_fnc_val}
            && {!(_menu getOrDefault ["requiresDevice", true]) || {[ACE_player, _def] call BUZZ_Hazards_fnc_hasDevice}}) then {
            private _dose = _target getVariable [(_def get "prefix") + "_dose", 0];
            // Levels
            private _levels = _menu getOrDefault ["levels", []];
            private _idx = _levels findIf {_dose > ([_x select 0, 100] call BUZZ_Hazards_fnc_resolve)};
            private _level = if (_idx > -1) then {_levels select _idx} else {[0, _menu getOrDefault ["noneName", "None"], [1, 1, 1, 0.33]]};
            if ("textCode" in _menu) then {
                _entries pushBack ([_target, _def, _dose, _level] call (_menu get "textCode"));
            } else {
                _entries pushBack [format ["%1: %2", _menu getOrDefault ["label", (_def get "name") + " Sickness"], _level select 1], _level select 2];
            };
        };
    };
} forEach BUZZ_Hazards_order;
