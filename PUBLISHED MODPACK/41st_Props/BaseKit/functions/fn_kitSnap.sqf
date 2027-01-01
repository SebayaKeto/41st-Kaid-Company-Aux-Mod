// Lines up one building part with the nearest other part: 2.5 m grid, quarter turns, and whole storeys.
// FST_kitGrid entry: [x offset, y offset, floor level, storey height, half width, half depth]
params ["_part"];
if (isNull _part) exitWith {false};
private _cfg = configFile >> "CfgVehicles";
private _range = 4;

private _frame = {
	params ["_obj"];
	((_obj get3DENAttribute "position") select 0) params ["_px", "_py", "_pz"];
	[_px, _py, _pz + getTerrainHeightASL [_px, _py], ((_obj get3DENAttribute "rotation") select 0) select 2]
};

(_part call _frame) params ["_px", "_py", "_pz", "_yaw"];
getArray (_cfg >> typeOf _part >> "FST_kitGrid") params ["_ox", "_oy", "_level", "_step", "_hx", "_hy"];
private _reach = _hx max _hy;

// Hangar fronts are so big that they go straight to the open end of a hangar side wall, or to their other half, and turn to face outwards.
// FST_kitFront holds the x of the side wall. The 30 m wide front has one on both sides.
private _place = {
	params ["_newX", "_newY", "_asl", "_newYaw"];
	_newYaw = (_newYaw + 360) % 360;
	private _newZ = _asl - getTerrainHeightASL [_newX, _newY];
	private _old = (_part get3DENAttribute "position") select 0;
	if (_old distance [_newX, _newY, _newZ] < 0.005 && {abs (sin (_yaw - _newYaw)) < 0.0005} && {cos (_yaw - _newYaw) > 0}) exitWith {};
	collect3DENHistory {
		_part set3DENAttribute ["rotation", [0, 0, _newYaw]];
		_part set3DENAttribute ["position", [_newX, _newY, _newZ]];
	};
};
private _front = getArray (_cfg >> typeOf _part >> "FST_kitFront");
if (_front isNotEqualTo []) then {
	private _near = (((all3DENEntities select 0) select {_x isKindOf "FST_BaseKit_Building"}) - [_part]) select {_x distance2D _part < 60};
	private _ends = [];
	{
		(_x call _frame) params ["_wx", "_wy", "_wz", "_wyaw"];
		{_ends pushBack [_wx + _x * cos _wyaw, _wy - _x * sin _wyaw, _wz, _wyaw - 18 * _x]} forEach [-5, 5];
	} forEach (_near select {getNumber (_cfg >> typeOf _x >> "FST_kitSideWall") > 0});
	private _spots = [];
	{
		_x params ["_ex", "_ey", "_ez", "_newYaw"];
		// An end with a wall on both sides is not open
		if ({abs ((_x select 2) - _ez) < 1 && {(_x select [0, 2]) distance2D [_ex, _ey] < 0.3}} count _ends < 2) then {
			{_spots pushBack [_ex - _x * cos _newYaw, _ey + _x * sin _newYaw, _ez, _newYaw]} forEach _front;
		};
	} forEach _ends;
	{
		private _other = getArray (_cfg >> typeOf _x >> "FST_kitFront");
		if (count _other == 1 && {count _front == 1}) then {
			private _side = _other select 0;
			if (_side != _front select 0) then {
				(_x call _frame) params ["_wx", "_wy", "_wz", "_wyaw"];
				_spots pushBack [_wx - 2 * _side * cos _wyaw, _wy + 2 * _side * sin _wyaw, _wz, _wyaw];
			};
		};
	} forEach _near;
	_front = [];
	private _nearest = 12;
	{
		private _away = ([_px, _py] distance2D (_x select [0, 2])) + 0.5 * abs (_pz - (_x select 2));
		if (_away < _nearest) then {_nearest = _away; _front = _x};
	} forEach _spots;
};
if (_front isNotEqualTo []) exitWith {_front call _place; true};

// The closest part, measured from edge to edge
private _best = [];
private _bestCost = _range;
{
	(_x call _frame) params ["_nx", "_ny", "_nz", "_nyaw"];
	private _grid = getArray (_cfg >> typeOf _x >> "FST_kitGrid");
	_grid params ["", "", "_nlevel", "", "_nhx", "_nhy"];
	private _dx = _px - _nx;
	private _dy = _py - _ny;
	private _lx = _dx * cos _nyaw - _dy * sin _nyaw;
	private _ly = _dx * sin _nyaw + _dy * cos _nyaw;
	private _turned = abs (sin (_yaw - _nyaw)) > 0.7071;
	private _ex = [_hx, _hy] select _turned;
	private _ey = [_hy, _hx] select _turned;
	private _gap = vectorMagnitude [0 max (abs _lx - _nhx - _ex), 0 max (abs _ly - _nhy - _ey), 0];
	private _high = (_pz + _level) - (_nz + _nlevel);
	private _cost = _gap + 0.05 * abs _high + 0.01 * vectorMagnitude [_lx, _ly, 0];
	if (_gap < _range && {_cost < _bestCost}) then {
		_bestCost = _cost;
		_best = [_nx, _ny, _nz + _nlevel, _nyaw, _grid, _lx, _ly, _high];
	};
} forEach ((((all3DENEntities select 0) select {_x isKindOf "FST_BaseKit_Building"}) - [_part]) select {_x distance2D _part < _reach + 40});
if (_best isEqualTo []) exitWith {false};

_best params ["_nx", "_ny", "_nz", "_nyaw", "_grid", "_lx", "_ly", "_high"];
private _turn = 90 * round ((_yaw - _nyaw) / 90);
private _gx = (_grid select 0) + _ox * cos _turn + _oy * sin _turn;
private _gy = (_grid select 1) - _ox * sin _turn + _oy * cos _turn;
_lx = 2.5 * round ((_lx - _gx) / 2.5) + _gx;
_ly = 2.5 * round ((_ly - _gy) / 2.5) + _gy;

private _newX = _nx + _lx * cos _nyaw + _ly * sin _nyaw;
private _newY = _ny - _lx * sin _nyaw + _ly * cos _nyaw;
private _newZ = _nz - _level + _step * round (_high / _step) - getTerrainHeightASL [_newX, _newY];
private _newYaw = (_nyaw + _turn) % 360;
if (_newYaw < 0) then {_newYaw = _newYaw + 360};

private _old = (_part get3DENAttribute "position") select 0;
if (_old distance [_newX, _newY, _newZ] < 0.005 && {abs (sin (_yaw - _newYaw)) < 0.0005} && {cos (_yaw - _newYaw) > 0}) exitWith {true};

collect3DENHistory {
	_part set3DENAttribute ["rotation", [0, 0, _newYaw]];
	_part set3DENAttribute ["position", [_newX, _newY, _newZ]];
};
true
