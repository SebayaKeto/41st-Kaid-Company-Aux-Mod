// Gear level
params ["_unit", "_hazard"];
private _def = [_hazard] call BUZZ_Hazards_fnc_def;
if ("gearCode" in _def) exitWith {[_unit, _def] call (_def get "gearCode")};
private _slots = [];
{
    _x params ["_slot", "_list"];
    _list = [_list, []] call BUZZ_Hazards_fnc_resolve;
    if (_list isNotEqualTo []) then {_slots pushBack [_slot, _list]};
} forEach (_def getOrDefault ["gearSlots", []]);
if (_slots isEqualTo []) exitWith {0};
private _worn = {
    _x params ["_slot", "_list"];
    private _item = switch (toLower _slot) do {
        case "headgear": {headgear _unit};
        case "vest": {vest _unit};
        case "uniform": {uniform _unit};
        case "goggles": {goggles _unit};
        case "backpack": {backpack _unit};
        default {""};
    };
    (toLower _item) in _list
} count _slots;
if (_worn == count _slots) exitWith {2};
[0, 1] select (_worn > 0)
