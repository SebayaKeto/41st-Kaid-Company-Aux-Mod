// Is BX
params ["_unit"];
private _cls = typeOf _unit;
private _cache = missionNamespace getVariable ["BUZZ_WO_bxCache", createHashMap];
if (_cls in _cache) exitWith {_cache get _cls};
private _isBX = ((missionNamespace getVariable ["BUZZ_Blizzard_bxList", ["wbk_ls_bx"]]) findIf {_unit isKindOf _x}) > -1
    && {((missionNamespace getVariable ["BUZZ_Blizzard_bxExcludeList", ["fst_jarctrooper"]]) findIf {_unit isKindOf _x}) < 0};
_cache set [_cls, _isBX];
BUZZ_WO_bxCache = _cache;
_isBX
