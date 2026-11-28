// Bacta Tank radiation limit
class CfgPatches {
    class BUZZ_Radiation_Compat_FSTMedical {
        name = "BUZZ_Radiation FST Medical";
        author = "Connor";
        units[] = {};
        weapons[] = {};
        requiredVersion = 2.14;
        skipWhenMissingDependencies = 1;
        requiredAddons[] = {"BUZZ_Radiation_main", "FST_Medical"};
    };
};

class ACE_Medical_Treatment_Actions {
    class BasicBandage;
    class PersonalAidKit: BasicBandage {};
    class FST_Bacta_Tank: PersonalAidKit {
        // Merged 28 Nov (Aux Updater): the 41st Bacta rule v2 (Miran 28 Nov "Bacta shouldnt work if youre uncon/downed": living, AWAKE patient,
        // all bleeding stopped, medic still, no vitals check) AND Bees' radiation dose limit. Bees' original line put back the old isInStableCondition rule.
        condition = "alive _patient && {!(_patient getVariable ['ACE_isUnconscious', false])} && {(_patient getVariable ['ace_medical_woundBleeding', 0]) == 0} && {speed _medic < 1} && {(_patient getVariable ['BUZZ_Radiation_dose', 0]) < (missionNamespace getVariable ['BUZZ_Radiation_pakMaxDose', 25])}";
    };
};
