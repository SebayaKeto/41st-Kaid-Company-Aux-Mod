// Puts the helmets on a small stage high above the map corner and films them with one camera.
// Everything is local to this player. Helmets stand in a grid that matches the display's tiles.
// Returns [picture width, picture height, distance between rows] in tiles, or [] when 3D is not available.
#define STAGE [100, 100, 4000]
#define CAMERA_DISTANCE 8
#define CELL_HEIGHT 0.36
// Rows are further apart than a tile, so pilot helmet hoses do not hang into the tile below.
#define ROW_DISTANCE 0.65
// Helmet models face backwards, so 0 looks straight at the camera.
#define HELMET_DIR 25

params ["_helmets", "_columns", "_rows", "_tileAspect"];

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

// ---- Camera, light and black backdrop ----
if (isNull (missionNamespace getVariable ["BUZZ_Reinsert_stageCamera", objNull])) then {
	BUZZ_Reinsert_stageCamera = "camera" camCreate [0, 0, 0];
	"buzz_reinsert_pip" setPiPEffect [0];

	BUZZ_Reinsert_stageLight = "#lightpoint" createVehicleLocal [0, 0, 0];
	BUZZ_Reinsert_stageLight setPosWorld (STAGE vectorAdd [-1.5, -3, 1.5]);
	BUZZ_Reinsert_stageLight setLightDayLight true;
	BUZZ_Reinsert_stageLight setLightColor [1, 1, 1];
	BUZZ_Reinsert_stageLight setLightAmbient [0.4, 0.4, 0.4];
	BUZZ_Reinsert_stageLight setLightAttenuation [6, 1, 0, 0, 12, 15];

	BUZZ_Reinsert_stageBackdrop = [0, 180] apply {
		private _panel = "UserTexture10m_F" createVehicleLocal [0, 0, 0];
		_panel setDir _x;
		_panel setObjectTexture [0, "#(argb,8,8,3)color(0,0,0,1)"];
		[_panel, STAGE vectorAdd [0, 2, 0]] call _fnc_centre;
		_panel
	};
};

// Far away and zoomed in, so helmets at the edges are not skewed.
private _cellW = CELL_HEIGHT * _tileAspect;
private _screenAspect = getResolution select 4;
private _viewH = ((_rows - 1) * ROW_DISTANCE + CELL_HEIGHT) max (_columns * _cellW / _screenAspect);
private _viewW = _viewH * _screenAspect;
// The camera sees 0.75 * FOV up and down from the centre, per metre of distance.
BUZZ_Reinsert_stageView = [_viewH / 2 / CAMERA_DISTANCE / 0.75, STAGE vectorAdd [0, -CAMERA_DISTANCE, 0]];
call BUZZ_Reinsert_fnc_stageRefresh;

// ---- Helmets ----
{
	private _helmet = _x;
	private _modelClass = ([_helmet] call BUZZ_Reinsert_fnc_helmetArt) select 4;
	if (_modelClass isNotEqualTo "") then {
		private _object = _modelClass createVehicleLocal [0, 0, 0];
		_object enableSimulation false;
		_object setDir HELMET_DIR;
		{
			if (_x isNotEqualTo "") then { _object setObjectTexture [_forEachIndex, _x] };
		} forEach getArray (configFile >> "CfgWeapons" >> _helmet >> "hiddenSelectionsTextures");
		{
			if (_x isNotEqualTo "") then { _object setObjectMaterial [_forEachIndex, _x] };
		} forEach getArray (configFile >> "CfgWeapons" >> _helmet >> "hiddenSelectionsMaterials");

		private _column = _forEachIndex % _columns;
		private _row = floor (_forEachIndex / _columns);
		[_object, STAGE vectorAdd [
			(_column - (_columns - 1) / 2) * _cellW,
			0,
			((_rows - 1) / 2 - _row) * ROW_DISTANCE
		]] call _fnc_centre;
		BUZZ_Reinsert_stageHelmets pushBack _object;
	};
} forEach _helmets;

[_viewW / _cellW, _viewH / CELL_HEIGHT, ROW_DISTANCE / CELL_HEIGHT]
