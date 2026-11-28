// BUZZ_fnc_gozSlotOffset
params ["_goz", "_cargo", "_slot"];

private _gozBottom = ((boundingBoxReal _goz) select 0) select 2;
private _cargoTop  = ((boundingBoxReal _cargo) select 1) select 2;
private _n = round BUZZ_Goz_maxCargo;

private _y = BUZZ_Goz_slotCentreY + (((_n - 1) / 2) - _slot) * BUZZ_Goz_slotSpacing;
private _z = _gozBottom - _cargoTop - BUZZ_Goz_hangGap;

[0, _y, _z]
