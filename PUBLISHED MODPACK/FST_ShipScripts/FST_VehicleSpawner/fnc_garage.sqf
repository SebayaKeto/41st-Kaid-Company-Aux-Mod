/*
    FST_fnc_garage
    Bound to the dialog's RECALL TO HANGAR button.

    Recalls the spawner vehicle closest to the selected pad (within 30 m),
    wherever it was spawned from and whether or not a pad still tracks it.
    "Spawner vehicle" = anything FST_fnc_serverSpawnVehicle created, or any
    object whose class is in one of the spawner's category lists. Mission/Zeus
    props (the pad, the console, scenery) are never touched.
*/
private _display   = uiNamespace getVariable ["GUI_Display", displayNull];
private _statusLbl = _display displayCtrl 9856;
private _combo     = _display displayCtrl 9951;
private _selIdx    = lbCurSel _combo;
private _padList   = uiNamespace getVariable ["GUI_PadList", []];

if (_selIdx < 0 || _selIdx >= count _padList) exitWith {
    [_statusLbl, "> ERROR: NO TARGET PAD SELECTED.", [0.95, 0.80, 0.15, 1.0]] call FST_fnc_setStatus;
};

private _varName = (_padList select _selIdx) select 1;
private _padName = _combo lbText _selIdx;
private _pad     = (uiNamespace getVariable ["GUI_PadCache", []]) select _selIdx;

if (isNull _pad) exitWith {
    [_statusLbl, format ["> ERROR: PAD OBJECT '%1' NOT FOUND.", _varName], [0.95, 0.30, 0.30, 1.0]] call FST_fnc_setStatus;
};

// Every class the spawner can create, lower-cased for comparison.
private _spawnable = [];
{
    { _spawnable pushBackUnique toLower (_x select 1); } forEach (missionNamespace getVariable [_x select 1, []]);
} forEach (missionNamespace getVariable ["GUI_CategoryList", []]);

private _preview = uiNamespace getVariable ["GUI_PreviewVehicle", objNull];
private _console = _pad getVariable ["FST_ShipPad_console", objNull];

private _candidates = (nearestObjects [_pad, [], 30, true]) select {
    alive _x
    && { _x != _pad && { _x != _preview && { _x != _console } } }
    && { !(_x isKindOf "CAManBase") }
    && { (_x getVariable ["FST_VS_spawned", false]) || { (toLower typeOf _x) in _spawnable } }
};

if (_candidates isEqualTo []) exitWith {
    [_statusLbl, format ["> NO RECALLABLE UNIT WITHIN 30M OF %1.", _padName], [0.95, 0.80, 0.15, 1.0]] call FST_fnc_setStatus;
};

// nearestObjects is sorted by distance, so the first is the closest.
private _target = _candidates select 0;

if (count (crew _target select { alive _x }) > 0) exitWith {
    [_statusLbl, "> RECALL DENIED — EVACUATE ALL CREW FIRST.", [0.95, 0.55, 0.10, 1.0]] call FST_fnc_setStatus;
};

// isEngineOn isn't reliable on objects with no engine simulation at all
// (crates, static weapons/mortars in this same spawn list) — it can read
// as "on" by default rather than false, wrongly blocking their recall.
// Only enforce the power-down requirement on things that can actually
// have an engine.
private _hasEngine = (_target isKindOf "Air" || _target isKindOf "LandVehicle" || _target isKindOf "Ship") && { !(_target isKindOf "StaticWeapon") };
if (_hasEngine && { isEngineOn _target }) exitWith {
    [_statusLbl, "> RECALL DENIED — POWER DOWN ENGINE FIRST.", [0.95, 0.55, 0.10, 1.0]] call FST_fnc_setStatus;
};

// CBA server event, not remoteExec (see FST_fnc_spawnVehicle).
["FST_VS_recall", [_target]] call CBA_fnc_serverEvent;
[_statusLbl, format ["> %1 RECALLED FROM %2.", toUpper getText (configOf _target >> "displayName"), _padName], [0.20, 0.90, 0.30, 1.0]] call FST_fnc_setStatus;
