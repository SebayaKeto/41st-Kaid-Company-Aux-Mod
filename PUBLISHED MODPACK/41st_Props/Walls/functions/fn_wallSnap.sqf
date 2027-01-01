// Snaps one base wall piece onto the nearest free end, or onto the flat face, of another piece.
// FST_wallSnap entry: [x, y, outward bearing, side, walkway height, kind]
// FST_wallFaces entry: [y, outward bearing, lowest x, highest x]
params ["_wall"];
if (isNull _wall) exitWith {false};
private _range = 3;
private _cfg = configFile >> "CfgVehicles";

private _frame = {
	params ["_obj"];
	((_obj get3DENAttribute "position") select 0) params ["_px", "_py"];
	[_px, _py, ((_obj get3DENAttribute "rotation") select 0) select 2]
};
// Local point and bearing to the map: [x, y, bearing]
private _toMap = {
	params ["_f", "_x0", "_y0", "_b"];
	_f params ["_px", "_py", "_yaw"];
	[_px + _x0 * cos _yaw + _y0 * sin _yaw, _py - _x0 * sin _yaw + _y0 * cos _yaw, _b + _yaw]
};

private _near = (((all3DENEntities select 0) select {_x isKindOf "FST_BaseWall_Base"}) - [_wall]) select {_x distance2D _wall < 70};
if (_near isEqualTo []) exitWith {false};

private _ownFrame = _wall call _frame;
private _own = getArray (_cfg >> typeOf _wall >> "FST_wallSnap") apply {
	_x params ["_cx", "_cy", "_cb"];
	[_x, [_ownFrame, _cx, _cy, _cb] call _toMap]
};

// Every end of every nearby piece: [map point, side, height, kind, object]
private _targets = [];
{
	private _obj = _x;
	private _f = _obj call _frame;
	{
		_x params ["_cx", "_cy", "_cb", "_side", "_level", "_kind"];
		_targets pushBack [[_f, _cx, _cy, _cb] call _toMap, _side, _level, _kind, _obj];
	} forEach getArray (_cfg >> typeOf _obj >> "FST_wallSnap");
} forEach _near;

private _best = [];
private _bestCost = 1e6;
{
	_x params ["_end", "_side", "_level", "_kind", "_obj"];
	// An end that already has a neighbour is not free
	private _taken = _targets findIf {(_x select 4) != _obj && {(_x select 3) == _kind} && {(_x select 0) distance2D _end < 0.1}} > -1;
	if (!_taken) then {
		{
			_x params ["_con", "_pt"];
			private _dist = _pt distance2D _end;
			if (_dist < _range && {(_con select 5) == _kind}) then {
				// Prefer ends that keep the outside on the same side and the walkway level
				private _cost = _dist;
				if ((_con select 3) == _side && {_side != "S"}) then {_cost = _cost + 1};
				if (abs ((_con select 4) - _level) > 0.1) then {_cost = _cost + 0.7};
				if (_cost < _bestCost) then {_bestCost = _cost; _best = [_end, _obj, _con]};
			};
		} forEach _own;
	};
} forEach _targets;

// Flat faces: a wall end can butt against another wall, in steps of 2.5 m
{
	private _obj = _x;
	private _f = _obj call _frame;
	_f params ["_px", "_py", "_yaw"];
	{
		_x params ["_fy", "_fb", "_x0", "_x1"];
		{
			_x params ["_con", "_pt"];
			if ((_con select 5) == "W") then {
				private _dx = (_pt select 0) - _px;
				private _dy = (_pt select 1) - _py;
				private _lx = _x0 max ((2.5 * round ((_dx * cos _yaw - _dy * sin _yaw) / 2.5)) min _x1);
				private _end = [_f, _lx, _fy, _fb] call _toMap;
				private _dist = _pt distance2D _end;
				if (_dist < _range && {_dist + 1 < _bestCost}) then {_bestCost = _dist + 1; _best = [_end, _obj, _con]};
			};
		} forEach _own;
	} forEach getArray (_cfg >> typeOf _obj >> "FST_wallFaces");
} forEach _near;
if (_best isEqualTo []) exitWith {false};

_best params ["_end", "_obj", "_con"];
_end params ["_ex", "_ey", "_eb"];
_con params ["_cx", "_cy", "_cb"];
private _yaw = (_eb + 180 - _cb) % 360;
if (_yaw < 0) then {_yaw = _yaw + 360};
private _nx = _ex - (_cx * cos _yaw + _cy * sin _yaw);
private _ny = _ey - (_cy * cos _yaw - _cx * sin _yaw);

// Same height above sea level as the neighbour, so the walkways line up
private _tp = (_obj get3DENAttribute "position") select 0;
private _nz = (_tp select 2) + getTerrainHeightASL [_tp select 0, _tp select 1] - getTerrainHeightASL [_nx, _ny];

private _op = (_wall get3DENAttribute "position") select 0;
private _oy = ((_wall get3DENAttribute "rotation") select 0) select 2;
if (_op distance [_nx, _ny, _nz] < 0.005 && {abs (sin (_oy - _yaw)) < 0.0005} && {cos (_oy - _yaw) > 0}) exitWith {true};

collect3DENHistory {
	_wall set3DENAttribute ["rotation", [0, 0, _yaw]];
	_wall set3DENAttribute ["position", [_nx, _ny, _nz]];
};
true
