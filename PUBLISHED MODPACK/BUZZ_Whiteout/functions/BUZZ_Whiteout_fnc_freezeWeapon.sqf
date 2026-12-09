// Freeze weapon
params ["_unit", "_weapon"];
private _frozen = _unit getVariable ["BUZZ_Whiteout_frozenWeapons", []];
if (_weapon in _frozen) exitWith {};
_unit setVariable ["BUZZ_Whiteout_frozenWeapons", _frozen + [_weapon]];

// Stop the current burst
private _ammo = _unit ammo _weapon;
_unit setAmmo [_weapon, 0];
[{(_this select 0) setAmmo [_this select 1, _this select 2]}, [_unit, _weapon, _ammo]] call CBA_fnc_execNextFrame;

playSound3D ["a3\sounds_f\weapons\Other\dry9.wss", objNull, false, eyePos _unit, 1, 0.8, 15];
if (_unit == player) then {
    ["Weapon Frozen", "Frozen condensate in the barrel.", "Clear it: ACE Self > Cold > Clear Frozen Condensate"] call CBA_fnc_notify;
};

// Block firing
if ((_unit getVariable ["BUZZWO_frozenActionID", -1]) == -1 && {!isNil "ace_common_fnc_addActionEventHandler"}) then {
    private _id = [_unit, "DefaultAction",
        {(currentWeapon (_this select 1)) in ((_this select 1) getVariable ["BUZZ_Whiteout_frozenWeapons", []])},
        {
            params ["", "_unit"];
            playSound3D ["a3\sounds_f\weapons\Other\dry9.wss", objNull, false, eyePos _unit, 1, 0.8, 15];
            if (CBA_missionTime > (_unit getVariable ["BUZZ_Whiteout_frozenHintAt", -1])) then {
                _unit setVariable ["BUZZ_Whiteout_frozenHintAt", CBA_missionTime + 5];
                ["Weapon Frozen", "Frozen condensate in the barrel."] call CBA_fnc_notify;
            };
        }
    ] call ace_common_fnc_addActionEventHandler;
    _unit setVariable ["BUZZWO_frozenActionID", _id];
};
