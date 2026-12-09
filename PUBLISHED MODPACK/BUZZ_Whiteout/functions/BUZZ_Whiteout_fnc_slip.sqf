// Slip
params ["_unit"];
if (!local _unit || {!alive _unit} || {!isNull objectParent _unit} || {CBA_missionTime < (_unit getVariable ["BUZZ_WO_slipUntil", -1])}) exitWith {};
if (_unit getVariable ["ACE_isUnconscious", false]) exitWith {};
_unit setVariable ["BUZZ_WO_slipUntil", CBA_missionTime + 6];

// Fall on back
[_unit, "AinjPpneMstpSnonWrflDnon"] remoteExecCall ["switchMove", 0];
if (!isPlayer _unit) then {_unit disableAI "ANIM"};
if (_unit == player) then {addCamShake [5, 0.7, 25]};

// Get up
[{
    params ["_unit"];
    if (!isPlayer _unit) then {_unit enableAI "ANIM"};
    if (!alive _unit || {_unit getVariable ["ACE_isUnconscious", false]} || {toLower animationState _unit != "ainjppnemstpsnonwrfldnon"}) exitWith {};
    [_unit, ["AmovPpneMstpSnonWnonDnon", "AmovPpneMstpSrasWrflDnon"] select (primaryWeapon _unit != "")] remoteExecCall ["switchMove", 0];
}, [_unit], 2.5] call CBA_fnc_waitAndExecute;
