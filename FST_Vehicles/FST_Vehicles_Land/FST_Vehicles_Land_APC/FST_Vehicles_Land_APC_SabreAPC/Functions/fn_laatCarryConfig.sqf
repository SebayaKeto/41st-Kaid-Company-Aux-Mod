// Returns the carry slots for a LAAT from CfgFST_LAATCarry: [slots, zAdjust, names], or [] if unsupported.
// Cached on the LAAT; FST_Raider_fnc_laatCarryTune overrides the cache while tuning.
params ["_laat"];
private _cached=_laat getVariable "FST_laatCarryCfg";
if (!isNil "_cached") exitWith {_cached};
private _res=[];
{
    if (_laat isKindOf configName _x) exitWith {
        _res=[getArray (_x >> "slots"),getArray (_x >> "zAdjust"),getArray (_x >> "names")];
    };
} forEach ("true" configClasses (configFile >> "CfgFST_LAATCarry"));
_laat setVariable ["FST_laatCarryCfg",_res];
_res
