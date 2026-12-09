// Player has device
params ["_def"];
alive player && {
    (!isNull objectParent player && {[_def, "vehicleDetector", true] call BUZZ_Hazards_fnc_val})
    || {[player, [_def, "detectionItems", []] call BUZZ_Hazards_fnc_val] call BUZZ_Hazards_fnc_hasItem}
}
