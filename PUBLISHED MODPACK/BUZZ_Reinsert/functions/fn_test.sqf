// Debug console, run on the server: [6] call BUZZ_Reinsert_fnc_test
// Puts that many hidden AI troopers, in three squads, on the waiting list. [0] removes them.
params [["_count", 6, [0]]];
if (!isServer) exitWith { "Use Server Exec" };

private _old = missionNamespace getVariable ["BUZZ_Reinsert_testUnits", []];
BUZZ_Reinsert_queue = BUZZ_Reinsert_queue select { !((_x select 0) in _old) };
{ deleteVehicle _x } forEach _old;
BUZZ_Reinsert_testUnits = [];

private _helmets = [
	"FST_P2_Helmet_Bees", "FST_P2_ARC_Helmet_Dilham", "FST_Pilot_P1_Helmet_Bees",
	"FST_Airborne_Helmet_Hijack", "FST_BARC_Helmet_Evox", "FST_Crewman_Helmet_Mk2_Merlin",
	"FST_ARF_Helmet", "FST_P1_41st", "FST_Environmental_Helmet"
];
if (_count > 0) then {
	private _groups = ["Hammer", "Anvil", "Test Squad 1-1"] apply {
		private _group = createGroup [civilian, true];
		_group setGroupIdGlobal [_x];
		_group
	};
	for "_i" from 0 to (_count min 20) - 1 do {
		private _unit = (_groups select (_i % 6 min 2)) createUnit ["C_man_1", [0, 0, 0], [], 0, "CAN_COLLIDE"];
		_unit allowDamage false;
		_unit enableSimulationGlobal false;
		_unit hideObjectGlobal true;
		_unit addHeadgear (_helmets select (_i % count _helmets));
		_unit setVariable ["BUZZ_Reinsert_test", true];
		BUZZ_Reinsert_testUnits pushBack _unit;
		BUZZ_Reinsert_queue pushBack [_unit, objNull];
	};
};
publicVariable "BUZZ_Reinsert_queue";
format ["%1 test troopers waiting", count BUZZ_Reinsert_testUnits]
