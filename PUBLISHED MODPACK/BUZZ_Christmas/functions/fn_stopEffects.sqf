params ["_display"];

// ---- Music ----
deleteVehicle (missionNamespace getVariable ["BUZZ_Christmas_music", objNull]);
missionNamespace setVariable ["BUZZ_Christmas_music", objNull];

// ---- Snow ----
private _flakes = _display getVariable ["BUZZ_Christmas_flakes", []];
{ ctrlDelete (_x select 0) } forEach _flakes;
_flakes resize 0;
