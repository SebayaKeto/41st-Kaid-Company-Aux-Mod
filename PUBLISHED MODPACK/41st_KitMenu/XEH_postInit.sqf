/*
    41st Kit Menu - XEH postInit
    Zeus: double-click a kit locker to change which kits are in it.
    Adds a "Kit Set" row to the ZEN edit window, shown only on kit lockers.
*/
if (isServer) then {
    ["FST_KitMenu_setKitSet", { _this call FST_fnc_setKitLockerSet; }] call CBA_fnc_addEventHandler;
};

if (!hasInterface) exitWith {};
if (isNil "zen_attributes_fnc_addAttribute") exitWith {
    diag_log "[41st Kit Menu] ZEN not loaded - Zeus kit switching is off.";
};

[
    "Object",
    ["Kit Set", "Which kits this locker gives out. Applies to every selected kit locker."],
    "zen_attributes_combo",
    [FST_KitSets],
    {
        params ["_entity", "_kitSet"];

        private _lockers = (curatorSelected select 0) select { !isNil { _x getVariable "FST_ActualKits" } };
        _lockers pushBackUnique _entity;

        { ["FST_KitMenu_setKitSet", [_x, _kitSet]] call CBA_fnc_serverEvent; } forEach _lockers;

        private _name = (FST_KitSets select (FST_KitSets findIf { (_x select 0) isEqualTo _kitSet })) select 1;
        [format ["Kit locker changed to %1", _name]] call zen_common_fnc_showMessage;
    },
    { _this getVariable ["FST_KitSet", _this getVariable ["FST_LoadedKitSet", ""]] },
    { !isNil { _this getVariable "FST_ActualKits" } },
    100
] call zen_attributes_fnc_addAttribute;
