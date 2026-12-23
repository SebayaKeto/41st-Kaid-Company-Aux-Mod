// Puts the helmets on a small stage high above the map corner and films them with one camera.
// Everything is local to this player. Helmets stand in a grid that matches the display's tiles.
// Returns [picture width, picture height, distance between rows] in tiles, or [] when 3D is not available.
#define STAGE [100, 100, 4000]
#define CAMERA_DISTANCE 2
// 0.7 is the game's default zoom. Arma resets Picture-in-Picture cameras to it when the display is
// reopened or video settings change, so the stage is built to look right at the default.
#define CAMERA_FOV 0.7
#define CELL_HEIGHT 0.36
// Rows are further apart than a tile, so pilot helmet hoses do not hang into the tile below.
#define ROW_DISTANCE 0.65
// Helmet models face backwards, so 0 looks straight at the camera.
#define HELMET_DIR 25

params ["_helmets", "_columns", "_rows", "_tileAspect", "_glow"];

{ deleteVehicle _x } forEach (missionNamespace getVariable ["BUZZ_Reinsert_stageHelmets", []]);
BUZZ_Reinsert_stageHelmets = [];
if (!isPiPEnabled || { _helmets findIf { (([_x] call BUZZ_Reinsert_fnc_helmetArt) select 4) isNotEqualTo "" } == -1 }) exitWith {
	call BUZZ_Reinsert_fnc_stageClear;
	[]
};

// Moves an object so the middle of its model is at a position.
// Helmets with hoses or a chest box are measured from the top, so the helmet itself is in the middle.
private _fnc_centre = {
	params ["_object", "_position"];
	(0 boundingBoxReal _object) params ["_min", "_max"];
	private _middle = (_min vectorAdd _max) vectorMultiply 0.5;
	if (_object isKindOf "BUZZ_Reinsert_Model_Base") then {
		_middle set [2, (_middle select 2) max ((_max select 2) - 0.16)];
	};
	_object setPosWorld ((getPosWorld _object) vectorAdd (_position vectorDiff (_object modelToWorldWorld _middle)));
};

// ---- Camera and black backdrop ----
if (isNull (missionNamespace getVariable ["BUZZ_Reinsert_stageCamera", objNull])) then {
	BUZZ_Reinsert_stageCamera = "camera" camCreate [0, 0, 0];

	BUZZ_Reinsert_stageBackdrop = [0, 180] apply {
		private _panel = "UserTexture10m_F" createVehicleLocal [0, 0, 0];
		_panel setDir _x;
		_panel setObjectTexture [0, "#(argb,8,8,3)color(0,0,0,1)"];
		[_panel, STAGE vectorAdd [0, 2, 0]] call _fnc_centre;
		_panel
	};
};

// The camera sees 0.75 * FOV up and down from the centre, per metre of distance.
private _cellW = CELL_HEIGHT * _tileAspect;
private _viewH = 2 * 0.75 * CAMERA_FOV * CAMERA_DISTANCE;
private _viewW = _viewH * (getResolution select 4);
BUZZ_Reinsert_stageView = [CAMERA_FOV, STAGE vectorAdd [0, -CAMERA_DISTANCE, 0]];
call BUZZ_Reinsert_fnc_stageRefresh;

// ---- Helmets ----
{
	private _helmet = _x;
	private _modelClass = ([_helmet] call BUZZ_Reinsert_fnc_helmetArt) select 4;
	if (_modelClass isNotEqualTo "") then {
		private _object = _modelClass createVehicleLocal [0, 0, 0];
		_object enableSimulation false;
		private _column = _forEachIndex % _columns;
		private _row = floor (_forEachIndex / _columns);
		private _offset = (_column - (_columns - 1) / 2) * _cellW;
		// Turn helmets in the outer columns towards the camera, so all of them are seen from the same angle.
		_object setDir (HELMET_DIR + (_offset atan2 CAMERA_DISTANCE));
		{
			if (_x isNotEqualTo "") then { _object setObjectTexture [_forEachIndex, _x] };
		} forEach getArray (configFile >> "CfgWeapons" >> _helmet >> "hiddenSelectionsTextures");
		{
			if (_x isNotEqualTo "") then { _object setObjectMaterial [_forEachIndex, _x] };
		} forEach getArray (configFile >> "CfgWeapons" >> _helmet >> "hiddenSelectionsMaterials");
		if (_glow > 0) then {
			{
				_object setObjectMaterial [_forEachIndex, format ["BUZZ_Reinsert\materials\glow_%1.rvmat", _glow]];
			} forEach getArray (configOf _object >> "hiddenSelections");
		};

		[_object, STAGE vectorAdd [
			_offset,
			0,
			((_rows - 1) / 2 - _row) * ROW_DISTANCE
		]] call _fnc_centre;
		BUZZ_Reinsert_stageHelmets pushBack _object;
	};
} forEach _helmets;

[_viewW / _cellW, _viewH / CELL_HEIGHT, ROW_DISTANCE / CELL_HEIGHT]
