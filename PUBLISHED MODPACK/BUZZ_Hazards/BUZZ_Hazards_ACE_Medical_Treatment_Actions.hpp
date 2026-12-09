class ACE_Medical_Treatment_Actions {
    // PAK hazard limit
    class BasicBandage;
    class PersonalAidKit: BasicBandage {
        condition = "(_patient call ace_medical_status_fnc_isInStableCondition) && {[_patient] call BUZZ_Hazards_fnc_pakAllowed}";
    };
};
