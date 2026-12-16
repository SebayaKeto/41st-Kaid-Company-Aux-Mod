// Debug helper for fitting carry slots to a LAAT model. Re-attaches the vehicle in that slot live and
// copies the replacement slots[]/zAdjust[] lines for CfgFST_LAATCarry to the clipboard.
// Use in single player or as the hosting player (the override lives on this machine only).
// [_laat, _slot, [_x, _y, _zAdjust]] call FST_Raider_fnc_laatCarryTune;   e.g. [vehicle player, 0, [-5.6, -0.8, 0.2]]
params ["_laat","_slot","_vals"];
_vals params ["_sx","_sy",["_sz",0]];
private _cfg=+([_laat] call FST_Raider_fnc_laatCarryConfig);
if (_cfg isEqualTo []) exitWith {hint "Not a LAAT with carry slots."};
_cfg params ["_slots","_zAdjust","_names"];
if (_slot<0 || {_slot>=count _slots}) exitWith {hint format ["Slot must be 0-%1.",(count _slots)-1]};
_slots set [_slot,[_sx,_sy]];
while {count _zAdjust<count _slots} do {_zAdjust pushBack 0};
_zAdjust set [_slot,_sz];
_laat setVariable ["FST_laatCarryCfg",[_slots,_zAdjust,_names]];
private _cargo=(_laat getVariable ["FST_laatCarry",[]]) param [_slot,objNull];
if (!isNull _cargo) then {
    private _z=(((boundingBoxReal _laat) select 0) select 2)-(((boundingBoxReal _cargo) select 1) select 2)-0.3+_sz;
    _cargo attachTo [_laat,[_sx,_sy,_z]];
    _cargo setVectorDirAndUp [[0,1,0],[0,0,1]];
};
private _toCfg={((str _this) splitString "[]") joinString ""};
private _cls=(("true" configClasses (configFile >> "CfgFST_LAATCarry")) select {_laat isKindOf configName _x}) param [0,configNull];
private _txt=format ["slots[]={%1};%2zAdjust[]={%3};",
    (_slots apply {format ["{%1}",_x call _toCfg]}) joinString ",",toString [10],_zAdjust call _toCfg];
copyToClipboard _txt;
hint format ["%1 slot %2 set to %3\n\nCopied for CfgFST_LAATCarry >> %4:\n%5",typeOf _laat,_slot,_vals,configName _cls,_txt];
