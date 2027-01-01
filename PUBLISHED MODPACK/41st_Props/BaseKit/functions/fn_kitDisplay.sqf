// Changes what the main screen of a prop shows. An empty name keeps the standard picture.
params ["_prop", ["_name", ""]];
if (_name isEqualTo "") exitWith {};
private _index = (getArray (configOf _prop >> "hiddenSelections")) find "CamoScreen";
if (_index < 0) exitWith {};
private _file = if (getText (configOf _prop >> "FST_kitScreen") == "hs") then {"fst_basekit_hs_%1_ca.paa"} else {"fst_basekit_scr_%1_co.paa"};
_prop setObjectTextureGlobal [_index, "41st_Props\BaseKit\data\" + format [_file, _name]];
