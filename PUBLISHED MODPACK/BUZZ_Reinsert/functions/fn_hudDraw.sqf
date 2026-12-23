#define COLUMNS 3
#define ROWS 2
#define MAX_TILES 6

params ["_troopers", "_left", "_top"];

"BUZZ_Reinsert" cutRsc ["BUZZ_Reinsert_HUD", "PLAIN", 0, false];
private _display = uiNamespace getVariable ["BUZZ_Reinsert_display", displayNull];
if (isNull _display) exitWith {};

private _gridW = (((safezoneW / safezoneH) min 1.2) / 40) * BUZZ_Reinsert_scale;
private _gridH = ((((safezoneW / safezoneH) min 1.2) / 1.2) / 25) * BUZZ_Reinsert_scale;
private _square = pixelH / pixelW;	// height of a square that is 1 wide
private _alpha = BUZZ_Reinsert_opacity;

private _width = 10 * _gridW;
private _headerH = 0.9 * _gridH;
private _gapW = 0.15 * _gridW;
private _gapH = 0.15 * _gridH;
private _tileW = (_width - (COLUMNS - 1) * _gapW) / COLUMNS;
private _imageH = 2.6 * _gridH;
private _nameH = 0.65 * _gridH;

private _fnc_text = {
	params ["_text", "_position", "_height", "_color", "_background", ["_class", "RscText"]];
	private _ctrl = _display ctrlCreate [_class, -1];
	_ctrl ctrlSetPosition _position;
	_ctrl ctrlSetFont "RobotoCondensed";
	_ctrl ctrlSetFontHeight _height;
	_ctrl ctrlSetTextColor _color;
	_ctrl ctrlSetBackgroundColor _background;
	_ctrl ctrlSetText _text;
	_ctrl ctrlCommit 0;
};

// Shows the cropped part of a texture, as large as fits and centred in the area.
private _fnc_image = {
	params ["_texture", "_crop", "_area"];
	_crop params ["_cropX", "_cropY", "_cropW", "_cropH"];
	_area params ["_areaX", "_areaY", "_areaW", "_areaH"];
	private _w = _areaW;
	private _h = _w * _square * _cropH / _cropW;
	if (_h > _areaH) then {
		_h = _areaH;
		_w = _h * _cropW / (_cropH * _square);
	};

	private _group = _display ctrlCreate ["RscControlsGroupNoScrollbars", -1];
	_group ctrlSetPosition [_areaX + (_areaW - _w) / 2, _areaY + (_areaH - _h) / 2, _w, _h];
	_group ctrlCommit 0;
	private _picture = _display ctrlCreate ["RscPicture", -1, _group];
	_picture ctrlSetPosition [-_cropX * _w / _cropW, -_cropY * _h / _cropH, _w / _cropW, _h / _cropH];
	_picture ctrlSetText _texture;
	_picture ctrlSetTextColor [1, 1, 1, _alpha];
	_picture ctrlCommit 0;
};

// Shows one helmet from the 3D stage. The camera picture has the screen's aspect ratio.
private _fnc_helmet = {
	params ["_index", "_area"];
	_area params ["_x", "_y", "_w", "_h"];
	private _pictureW = _w * (_stage select 0);
	private _pictureH = _h * (_stage select 1);

	private _group = _display ctrlCreate ["RscControlsGroupNoScrollbars", -1];
	_group ctrlSetPosition _area;
	_group ctrlCommit 0;
	private _picture = _display ctrlCreate ["RscPicture", -1, _group];
	_picture ctrlSetPosition [
		_w * (COLUMNS / 2 - _index % COLUMNS) - _pictureW / 2,
		_h * (0.5 + ((ROWS - 1) / 2 - floor (_index / COLUMNS)) * (_stage select 2)) - _pictureH / 2,
		_pictureW, _pictureH
	];
	_picture ctrlSetText "#(argb,1024,1024,1)r2t(buzz_reinsert_pip,1)";
	_picture ctrlSetTextColor [1, 1, 1, _alpha];
	_picture ctrlCommit 0;
};

// ---- Header ----
private _count = count _troopers;
[format ["REINSERTS WAITING: %1", _count], [_left, _top, _width, _headerH], 0.8 * _gridH, [1, 0.8, 0.15, _alpha], [0, 0, 0, 0.6 * _alpha]] call _fnc_text;

// ---- Troopers ----
private _tiles = if (_count > MAX_TILES) then { MAX_TILES - 1 } else { _count };
private _helmets = (_troopers select [0, _tiles]) apply { _x select 1 };
private _tileAspect = _tileW * _square / _imageH;
private _stage = [_helmets, COLUMNS, ROWS, _tileAspect] call BUZZ_Reinsert_fnc_stageShow;

for "_i" from 0 to ((_count min MAX_TILES) - 1) do {
	private _x0 = _left + (_i % COLUMNS) * (_tileW + _gapW);
	private _y0 = _top + _headerH + _gapH + floor (_i / COLUMNS) * (_imageH + _nameH + _gapH);

	if (_i < _tiles) then {
		(_troopers select _i) params ["_name", "_helmet"];
		([_helmet] call BUZZ_Reinsert_fnc_helmetArt) params ["_icon", "_texture", "_crop", "_face", "_modelClass"];
		["", [_x0, _y0, _tileW, _imageH], _nameH, [1, 1, 1, _alpha], [0, 0, 0, 0.45 * _alpha]] call _fnc_text;

		switch (true) do {
			case (_stage isNotEqualTo [] && { _modelClass isNotEqualTo "" }): {
				[_i, [_x0, _y0, _tileW, _imageH]] call _fnc_helmet;
			};
			case (_texture isEqualTo ""): {
				[_icon, [0, 0, 1, 1], [_x0, _y0, _tileW, _imageH]] call _fnc_image;
			};
			case (_face): {
				[_texture, _crop, [_x0, _y0, _tileW, _imageH]] call _fnc_image;
			};
			default {
				[_icon, [0, 0, 1, 1], [_x0, _y0, _tileW / 2, _imageH]] call _fnc_image;
				[_texture, _crop, [_x0 + _tileW / 2, _y0, _tileW / 2, _imageH]] call _fnc_image;
			};
		};

		// Shrink long names until they fit. Text controls have a fixed 0.008 margin on each side.
		private _nameWidth = _name getTextWidth ["RobotoCondensed", _nameH];
		private _nameSize = _nameH * (1 min ((_tileW - 0.018) / (_nameWidth max 0.001)));
		[_name, [_x0, _y0 + _imageH, _tileW, _nameH], _nameSize, [1, 1, 1, _alpha], [0, 0, 0, 0.6 * _alpha], "BUZZ_Reinsert_CentredText"] call _fnc_text;
	} else {
		[format ["+%1 more", _count - _tiles], [_x0, _y0, _tileW, _imageH + _nameH], 0.8 * _gridH, [1, 0.8, 0.15, _alpha], [0, 0, 0, 0.45 * _alpha], "BUZZ_Reinsert_CentredText"] call _fnc_text;
	};
};
