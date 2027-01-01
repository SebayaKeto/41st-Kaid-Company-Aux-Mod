// Real light around gates, bunkers and tunnels. Runs on each player's own machine, so it adds no network traffic.
params ["_wall"];
if (!hasInterface) exitWith {};
private _spots = getArray (configOf _wall >> "FST_wallLights");
if (_spots isEqualTo []) exitWith {};
private _lights = _spots apply {
	_x params ["_lx", "_ly", "_lz", "_strength", "_byDay"];
	private _light = "#lightpoint" createVehicleLocal (getPosATL _wall);
	_light setLightBrightness _strength;
	_light setLightColor [0.78, 0.92, 1];
	_light setLightAmbient [0.12, 0.15, 0.17];
	_light setLightAttenuation [0.5, 0, 0, 2, 8, 16];
	_light setLightDayLight (_byDay > 0);
	_light lightAttachObject [_wall, [_lx, _ly, _lz]];
	_light
};
_wall setVariable ["FST_wallLights", _lights];
_wall addEventHandler ["Deleted", {
	params ["_wall"];
	{deleteVehicle _x} forEach (_wall getVariable ["FST_wallLights", []]);
}];
