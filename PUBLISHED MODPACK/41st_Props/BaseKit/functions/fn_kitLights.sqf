// Real light for lamps. Runs on each player's own machine, so it adds no network traffic.
params ["_lamp"];
if (!hasInterface) exitWith {};
private _lights = getArray (configOf _lamp >> "FST_kitLights") apply {
	_x params ["_lx", "_ly", "_lz", "_strength", "_byDay"];
	private _reach = 10 + 9 * _strength;
	private _light = "#lightpoint" createVehicleLocal (getPosATL _lamp);
	_light setLightBrightness _strength;
	_light setLightColor [0.78, 0.92, 1];
	_light setLightAmbient [0.12, 0.15, 0.17];
	_light setLightAttenuation [0.5, 0, 0, 2 / (1 max _strength), _reach / 2, _reach];
	_light setLightDayLight (_byDay > 0);
	_light lightAttachObject [_lamp, [_lx, _ly, _lz]];
	_light
};
_lamp setVariable ["FST_kitLights", _lights];
_lamp addEventHandler ["Deleted", {
	params ["_lamp"];
	{deleteVehicle _x} forEach (_lamp getVariable ["FST_kitLights", []]);
}];
