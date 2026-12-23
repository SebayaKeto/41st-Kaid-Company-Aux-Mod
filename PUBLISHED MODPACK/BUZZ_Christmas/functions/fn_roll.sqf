params ["_loot"];
if (_loot isEqualTo []) exitWith { [] };

private _rarities = [];
private _weights = [];
{
	private _rarity = _x select 3;
	if !(_rarity in _rarities) then {
		_rarities pushBack _rarity;
		_weights pushBack getNumber (configFile >> "CfgBUZZChristmas" >> "Rarities" >> _rarity >> "weight");
	};
} forEach _loot;

private _picked = _rarities selectRandomWeighted _weights;
if (isNil "_picked") then { _picked = selectRandom _rarities };
selectRandom (_loot select { (_x select 3) isEqualTo _picked })
