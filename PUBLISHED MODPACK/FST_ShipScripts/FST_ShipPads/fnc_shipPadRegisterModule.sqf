/*
    FST_fnc_shipPadRegisterModule
    Client only. Registers the ZEN module "41st Ship Tools > Landing Pad + Vehicle Spawner".
    The Zeus picks a name/heading/repair radius; the server then places the pad and console.
*/
if (!hasInterface) exitWith {};
if (isNil "zen_custom_modules_fnc_register") exitWith {};
if (missionNamespace getVariable ["FST_shipPad_moduleRegistered", false]) exitWith {};
FST_shipPad_moduleRegistered = true;

["41st Ship Tools", "Landing Pad + Vehicle Spawner", {
    params ["_posASL"];

    ["Landing Pad + Vehicle Spawner", [
        ["EDIT",     ["Pad name", "Shown in the spawner's pad list. Leave empty for 'Ship Pad N'."], ""],
        ["SLIDER",   ["Heading", "Pad direction in degrees. Spawned vehicles face this way. Defaults to your camera heading."], [0, 359, (round (getDir curatorCamera)) min 359, 0]],
        ["CHECKBOX", ["Repair zone", "Pilots can use [Initiate Repairs] within the radius below (engine off, in the driver/pilot seat)."], true],
        ["SLIDER",   ["Repair radius (m)", "Measured from the centre of the pad."], [10, 50, 25, 0]]
    ], {
        params ["_values", "_posASL"];
        _values params ["_name", "_dir", "_repair", "_radius"];
        private _zoneRadius = [0, round _radius] select _repair;
        ["FST_shipPad_create", [_posASL, round _dir, _name, _zoneRadius, clientOwner]] call CBA_fnc_serverEvent;
    }, {}, _posASL] call zen_dialog_fnc_create;
}, "\a3\ui_f\data\igui\cfg\simpletasks\types\heli_ca.paa"] call zen_custom_modules_fnc_register;
