// Turns base wall snapping on or off, and remembers the choice.
private _on = !(profileNamespace getVariable ["FST_wallSnap_on", true]);
profileNamespace setVariable ["FST_wallSnap_on", _on];
saveProfileNamespace;
[["Base wall snapping is OFF", "Base wall snapping is ON"] select _on, 0, 3] call BIS_fnc_3DENNotification;
