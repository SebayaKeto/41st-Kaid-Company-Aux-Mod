/*
    FST_fnc_shipPadPostInit
    Runs on every machine (CBA XEH postInit).
    Server: listens for the Zeus module's create request.
    Clients: shows feedback to the Zeus and registers the ZEN module.
*/
if (isServer) then {
    ["FST_shipPad_create", { _this call FST_fnc_shipPadCreate; }] call CBA_fnc_addEventHandler;
};

if (hasInterface) then {
    ["FST_shipPad_feedback", {
        params ["_msg"];
        systemChat _msg;
        if (!isNull (findDisplay 312)) then { [objNull, _msg] call BIS_fnc_showCuratorFeedbackMessage; };
    }] call CBA_fnc_addEventHandler;

    call FST_fnc_shipPadRegisterModule;
};
