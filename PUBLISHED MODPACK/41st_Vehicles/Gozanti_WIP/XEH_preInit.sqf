// [WIP] Gozanti

private _cat = "BUZZ Gozanti";

// ---- Heavy lift ----
[
    "BUZZ_Goz_maxCargo", "SLIDER",
    ["Max vehicles", "How many vehicles one Gozanti can clamp underneath."],
    [_cat, "Heavy lift"], [1, 3, 2, 0], 1
] call CBA_fnc_addSetting;

[
    "BUZZ_Goz_liftClasses", "EDITBOX",
    ["Liftable classes", "Comma-separated base classes. Anything that inherits from one of these can be clamped."],
    [_cat, "Heavy lift"], "FST_ATTE_Base, FST_ATAP_Base, FST_Jug_base_F", 1
] call CBA_fnc_addSetting;

[
    "BUZZ_Goz_pickupRadius", "SLIDER",
    ["Pickup radius (m)", "How far sideways a vehicle can be from the Gozanti and still be clamped."],
    [_cat, "Heavy lift"], [5, 60, 25, 0], 1
] call CBA_fnc_addSetting;

[
    "BUZZ_Goz_pickupHeight", "SLIDER",
    ["Pickup height (m)", "How far above the vehicle the Gozanti can hover and still clamp it."],
    [_cat, "Heavy lift"], [5, 80, 40, 0], 1
] call CBA_fnc_addSetting;

[
    "BUZZ_Goz_slotSpacing", "SLIDER",
    ["Slot spacing (m)", "Front-to-back distance between clamp slots."],
    [_cat, "Heavy lift"], [5, 40, 25, 1], 1
] call CBA_fnc_addSetting;

[
    "BUZZ_Goz_slotCentreY", "SLIDER",
    ["Slot centre offset (m)", "Moves the whole row of slots forward (+) or back (-) along the hull."],
    [_cat, "Heavy lift"], [-40, 40, 0, 1], 1
] call CBA_fnc_addSetting;

[
    "BUZZ_Goz_hangGap", "SLIDER",
    ["Hang gap (m)", "Gap between the bottom of the Gozanti and the top of a clamped vehicle. Negative tucks it up into the hull."],
    [_cat, "Heavy lift"], [-10, 10, -1, 1], 1
] call CBA_fnc_addSetting;

[
    "BUZZ_Goz_protectCargo", "CHECKBOX",
    ["Protect clamped vehicles", "Clamped vehicles and their crew can't be damaged until released."],
    [_cat, "Heavy lift"], true, 1
] call CBA_fnc_addSetting;
