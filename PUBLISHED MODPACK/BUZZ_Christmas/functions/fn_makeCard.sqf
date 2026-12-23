params ["_display", "_parent", "_entry", "_x", "_y", "_w", "_h"];
_entry params ["", "", "_amount", "_rarity", "_name", "_picture"];

private _color = getArray (configFile >> "CfgBUZZChristmas" >> "Rarities" >> _rarity >> "color");
_color params ["_r", "_g", "_b"];
private _gap = _w * 0.02;

private _back = _display ctrlCreate ["BUZZ_Christmas_RscText", -1, _parent];
_back ctrlSetPosition [_x + _gap, _y + _gap, _w - 2 * _gap, _h - 2 * _gap];
_back ctrlSetBackgroundColor [0.08 + _r * 0.16, 0.08 + _g * 0.16, 0.08 + _b * 0.16, 0.75];
_back ctrlCommit 0;

private _image = _display ctrlCreate ["BUZZ_Christmas_RscPicture", -1, _parent];
_image ctrlSetPosition [_x + _w * 0.1, _y + _h * 0.06, _w * 0.8, _h * 0.58];
_image ctrlSetText _picture;
_image ctrlCommit 0;

private _label = _display ctrlCreate ["BUZZ_Christmas_RscCardName", -1, _parent];
_label ctrlSetPosition [_x + _gap, _y + _h * 0.64, _w - 2 * _gap, _h * 0.29];
_label ctrlSetText ([_name, format ["%1 x%2", _name, _amount]] select (_amount > 1));
_label ctrlCommit 0;

private _bar = _display ctrlCreate ["BUZZ_Christmas_RscText", -1, _parent];
_bar ctrlSetPosition [_x + _gap, _y + _h * 0.95 - _gap, _w - 2 * _gap, _h * 0.05];
_bar ctrlSetBackgroundColor _color;
_bar ctrlCommit 0;
