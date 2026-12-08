/*
    FST_fnc_openGUI
    Opens the Aircraft Spawn GUI dialog, initializing the vehicle/pad data on first use.
    Call with: call FST_fnc_openGUI;            (selects the pad closest to the player)
          or:  [_pad] call FST_fnc_openGUI;     (selects that pad, used by Zeus consoles)

    The pad list is rebuilt on every open: the mission's named pads (GUI_PadList)
    plus every Zeus-placed ship pad (FST_ShipPad_pads). When opened from a Zeus
    console, mission pads that aren't placed are left out of the list.
*/
private _preferredPad = objNull;
if (!isNil "_this" && { _this isEqualType [] } && { count _this > 0 } && { (_this select 0) isEqualType objNull }) then {
    _preferredPad = _this select 0;
};
private _fromZeusPad = !isNull _preferredPad && { !isNil { _preferredPad getVariable "FST_ShipPad_id" } };

if (isNil {missionNamespace getVariable "GUI_PadList"}) then {
    call FST_fnc_initVehicleData;
};

private _staticList   = missionNamespace getVariable ["GUI_PadList", []];
private _categoryList = missionNamespace getVariable ["GUI_CategoryList", []];

private _padList  = [];
private _padCache = [];
private _logics   = nil;
{
    _x params ["_label", "_varName"];
    private _obj = missionNamespace getVariable [_varName, objNull];
    if (isNull _obj) then {
        if (isNil "_logics") then { _logics = allMissionObjects "Logic"; };
        { if (vehicleVarName _x == _varName) exitWith { _obj = _x; }; } forEach _logics;
    };
    if (!_fromZeusPad || { !isNull _obj }) then {
        _padList  pushBack [_label, _varName];
        _padCache pushBack _obj;
    };
} forEach _staticList;

{
    if (!isNull _x) then {
        _padList  pushBack [_x getVariable ["FST_ShipPad_name", "Ship Pad"], _x getVariable ["FST_ShipPad_id", ""]];
        _padCache pushBack _x;
    };
} forEach (missionNamespace getVariable ["FST_ShipPad_pads", []]);

createDialog "AircraftSpawnGUI";
uiSleep 0.1;

private _display    = findDisplay 9900;
private _padCombo   = _display displayCtrl 9951;
private _catCombo   = _display displayCtrl 9982;
private _listbox    = _display displayCtrl 9910;
private _searchBox  = _display displayCtrl 9985;

uiNamespace setVariable ["GUI_Display",  _display];
uiNamespace setVariable ["GUI_PadList",  _padList];
uiNamespace setVariable ["GUI_PadCache", _padCache];
{
    private _label = (_padList select _forEachIndex) select 0;
    if (isNull _x) then { _label = format ["%1  [NOT PLACED]", _label]; };
    _padCombo lbAdd _label;
    _padCombo lbSetValue [_forEachIndex, _forEachIndex];
} forEach _padCache;

{
    _catCombo lbAdd (_x select 0);
    _catCombo lbSetValue [_forEachIndex, _forEachIndex];
} forEach _categoryList;

private _selIdx = if (isNull _preferredPad) then { -1 } else { _padCache find _preferredPad };
if (_selIdx < 0) then {
    private _playerPos  = getPosATL player;
    private _closestDst = 1e10;
    _selIdx = 0;
    {
        if (!isNull _x) then {
            private _dst = _playerPos distance2D (getPosATL _x);
            if (_dst < _closestDst) then {
                _closestDst = _dst;
                _selIdx = _forEachIndex;
            };
        };
    } forEach _padCache;
};
_padCombo lbSetCurSel _selIdx;
_catCombo  lbSetCurSel 0;

call FST_fnc_populateVehicleList;

_padCombo  ctrlAddEventHandler ["LBSelChanged", { call FST_fnc_updatePadCamera; }];
_catCombo  ctrlAddEventHandler ["LBSelChanged", { call FST_fnc_updateCategory; }];
_listbox   ctrlAddEventHandler ["LBSelChanged", { call FST_fnc_updateSelection; }];
_searchBox ctrlAddEventHandler ["KeyUp",        { call FST_fnc_populateVehicleList; }];

_display displayAddEventHandler ["Unload", { call FST_fnc_destroyPadCamera; }];

call FST_fnc_updatePadCamera;
