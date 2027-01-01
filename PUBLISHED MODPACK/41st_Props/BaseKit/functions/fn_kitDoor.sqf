// Opens (1) or closes (0) a door, ray shield or barrier. The two halves of a large hangar front move together.
params ["_door", "_phase"];
private _all = [_door];
if (getNumber (configOf _door >> "FST_kitPairs") > 0) then {
	private _front = vectorDir _door;
	_all append ((nearestObjects [_door, ["FST_BaseKit_HangarFront_Base"], 45]) select {
		_x != _door
		&& {(vectorDir _x) vectorDotProduct _front > 0.99}
		&& {abs ((_door worldToModel (ASLToAGL getPosASL _x)) select 1) < 1}
		&& {abs (vectorMagnitude (_door worldToModel (ASLToAGL getPosASL _x)) - 30) < 1}
	});
};
{
	_x animateSource ["Console_source", _phase, true];
	_x animateSource ["Door_source", _phase];
} forEach _all;
