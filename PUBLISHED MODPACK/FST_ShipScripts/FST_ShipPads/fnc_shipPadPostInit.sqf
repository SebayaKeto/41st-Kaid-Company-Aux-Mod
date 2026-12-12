/*
    FST_fnc_shipPadPostInit
    Runs on every machine (CBA XEH postInit).
    Server: listens for the Zeus module's create request and spawner deploy/recall requests.
    Clients: shows feedback to the Zeus and registers the ZEN module.
*/
if (isServer) then {
    ["FST_shipPad_create", { _this call FST_fnc_shipPadCreate; }] call CBA_fnc_addEventHandler;
    // Vehicle spawner requests from clients (CBA events instead of remoteExec, so
    // they aren't dropped by CfgRemoteExec / BattlEye filters on dedicated servers).
    ["FST_VS_spawn",  { _this call FST_fnc_serverSpawnVehicle; }]  call CBA_fnc_addEventHandler;
    ["FST_VS_recall", { _this call FST_fnc_recallVehicleServer; }] call CBA_fnc_addEventHandler;
};

if (hasInterface) then {
    ["FST_shipPad_feedback", {
        params ["_msg"];
        systemChat _msg;
        if (!isNull (findDisplay 312)) then { [objNull, _msg] call BIS_fnc_showCuratorFeedbackMessage; };
    }] call CBA_fnc_addEventHandler;

    // Spawner result from the server, shown in the dialog's status line.
    ["FST_VS_status", {
        params ["_text", "_color"];
        private _display = uiNamespace getVariable ["GUI_Display", displayNull];
        if (!isNull _display) then {
            [_display displayCtrl 9856, _text, _color] call FST_fnc_setStatus;
        } else {
            systemChat _text;
        };
    }] call CBA_fnc_addEventHandler;

    call FST_fnc_shipPadRegisterModule;
};
