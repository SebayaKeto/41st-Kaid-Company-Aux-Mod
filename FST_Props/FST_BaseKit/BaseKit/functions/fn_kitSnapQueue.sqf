// Runs while a building part is dragged or placed. Snaps once, shortly after the last event.
params ["_entity"];
if !(_entity isEqualType objNull) exitWith {};
if !(_entity isKindOf "FST_BaseKit_Building") exitWith {};
if !(profileNamespace getVariable ["FST_wallSnap_on", true]) exitWith {};

FST_kitSnap_last = diag_tickTime;
if (isNil "FST_kitSnap_queue") then {FST_kitSnap_queue = []};
FST_kitSnap_queue pushBackUnique _entity;
if (missionNamespace getVariable ["FST_kitSnap_busy", false]) exitWith {};

FST_kitSnap_busy = true;
[] spawn {
	waitUntil {uiSleep 0.05; diag_tickTime - FST_kitSnap_last > 0.25};
	private _queue = FST_kitSnap_queue;
	FST_kitSnap_queue = [];
	FST_kitSnap_busy = false;
	// Only single pieces snap. Groups, pastes and scenario loads are left where they are.
	if (is3DEN && {count _queue == 1} && {count (get3DENSelected "object") <= 1}) then {
		(_queue select 0) call FST_fnc_kitSnap;
	};
};
