// True for whoever is flying: the pilot seat, or a copilot who has taken the controls.
params ["_unit"];
private _vehicle = objectParent _unit;

alive _unit
&& { alive _vehicle }
&& { _unit isEqualTo driver _vehicle || { _unit isEqualTo currentPilot _vehicle } }
&& { [_vehicle] call BUZZ_Reinsert_fnc_isLaati }
