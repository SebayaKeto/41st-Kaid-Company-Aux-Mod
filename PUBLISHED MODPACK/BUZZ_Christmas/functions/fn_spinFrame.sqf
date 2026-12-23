params ["_args", "_handle"];
_args params ["_display", "_strip", "_distance", "_cardW", "_reelW", "_start", "_duration", "_lastCard"];
if (isNull _display) exitWith { [_handle] call CBA_fnc_removePerFrameHandler };

private _progress = ((diag_tickTime - _start) / _duration) min 1;
private _offset = _distance * (1 - (1 - _progress) ^ 4);
_strip ctrlSetPositionX -_offset;
_strip ctrlCommit 0;

// ---- Tick ----
private _card = floor ((_offset + _reelW / 2) / _cardW);
if (_card != (_lastCard select 0)) then {
	_lastCard set [0, _card];
	if (diag_tickTime - (_lastCard select 1) > 0.07) then {
		_lastCard set [1, diag_tickTime];
		playSound "BUZZ_Christmas_Tick";
	};
};
if (_progress < 1) exitWith {};

// ---- Claim ----
[_handle] call CBA_fnc_removePerFrameHandler;
_display setVariable ["BUZZ_Christmas_state", "claiming"];
(_display displayCtrl 106) ctrlEnable true;
call BUZZ_Christmas_fnc_claim;
