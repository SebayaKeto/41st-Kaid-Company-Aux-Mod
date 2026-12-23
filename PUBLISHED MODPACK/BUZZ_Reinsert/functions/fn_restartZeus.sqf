// Zeus does not get its camera or controls if it opens while the helmet camera is running.
// Once the helmet camera is gone, close Zeus and open it again. The display stays closed meanwhile.
BUZZ_Reinsert_zeusRestarting = true;
(findDisplay 312) closeDisplay 2;

[{ isNull findDisplay 312 }, {
	[{
		openCuratorInterface;
		private _done = { BUZZ_Reinsert_zeusRestarting = false };
		[{ !isNull findDisplay 312 }, _done, [], 2, _done] call CBA_fnc_waitUntilAndExecute;
	}, [], 0.2] call CBA_fnc_waitAndExecute;
}, [], 2, { BUZZ_Reinsert_zeusRestarting = false }] call CBA_fnc_waitUntilAndExecute;
