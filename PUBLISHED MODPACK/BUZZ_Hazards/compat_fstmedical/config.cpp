// Merged Bacta Tank and PAK rules
class CfgPatches {
    class BUZZ_Hazards_Compat_FSTMedical {
        name = "BUZZ_Hazards FST Medical";
        author = "Bees";
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        skipWhenMissingDependencies = 1;
        requiredAddons[] = {"BUZZ_Hazards_main", "BUZZ_Radiation_main", "BUZZ_Radiation_Compat_FSTMedical", "FST_Medical"};
    };
};

class ACE_Medical_Treatment_Actions {
    class BasicBandage;
    // PAK: stable, radiation and hazard limits
    class PersonalAidKit: BasicBandage {
        condition = "(_patient call ace_medical_status_fnc_isInStableCondition) && {(_patient getVariable ['BUZZ_Radiation_dose', 0]) < (missionNamespace getVariable ['BUZZ_Radiation_pakMaxDose', 25])} && {[_patient] call BUZZ_Hazards_fnc_pakAllowed}";
    };
    // Bacta: awake, no bleeding, medic still, limits, charge
    class FST_Bacta_Tank: PersonalAidKit {
        condition = "alive _patient && {!(_patient getVariable ['ACE_isUnconscious', false])} && {(_patient getVariable ['ace_medical_woundBleeding', 0]) == 0} && {speed _medic < 1} && {(_patient getVariable ['BUZZ_Radiation_dose', 0]) < (missionNamespace getVariable ['BUZZ_Radiation_pakMaxDose', 25])} && {[_patient] call BUZZ_Hazards_fnc_pakAllowed} && {isNil 'FST_medOps_fnc_bactaCharge' || {[_medic, 'has'] call FST_medOps_fnc_bactaCharge}}";
    };
};
