// 29 Nov P26z30: Raider water nofloat.
// 29 Nov: Saber maxFordingDepth=2 + Raider suspension (P26z29).
// 21 Nov: base declared with its 3AS parent Tank_F (Miran "Yes, stage the fix").
// Saber handling (24 Sep rehearsal tune) RE-APPLIED 14 Oct on Miran's request. Keep existing forward speed limits.
class CfgPatches {
 class FST_Saber_Handling {
  author="41st Aux";
  requiredAddons[]={"3AS_SaberTank","FST_SaberTank","FST_Vehicles_Land_SabreAPC"};
  requiredVersion=2.18;units[]={};weapons[]={};
 };
};
class CfgVehicles {
 class Tank_F;
 class 3AS_Saber_01_Base: Tank_F {class complexGearbox;}; // keep 3AS parent (was blanking Tank_F->'', 21 Nov)
 class FST_Saber: 3AS_Saber_01_Base {
  maxSpeed=60;
  peakTorque=7200;
  tankTurnForce=1200000;
  tankTurnForceAngMinSpd=0.2;
  tankTurnForceAngSpd=0.65;
  maxFordingDepth=2; // 29 Nov: 3AS base value (41st_Vehicles sets 0.5). Miran: "and saber"
  class complexGearbox: complexGearbox {
   // Stronger reverse pulling force; every forward and transmission ratio stays.
   GearboxRatios[]={"R2",-2.4,"N",0,"D1",4.8,"D2",3.5,"D3",2.6,"D4",2,"D5",1.5,"D6",1.125,"D7",0.85};
  };
 };
 // 29 Nov (Miran: "And the raider fix too"): Raider (Sabre APC) suspension sized for its in-game mass 80,834 kg (measured).
 // Live: travel 4 cm, spring 28000 = bottomed out (rigid). Now: 15 cm each way, spring holds the hull at today's ride height (~4 cm sag).
 class FST_Vehicle_Land_Base: Tank_F { class Wheels { class L2; class L3; class L4; class L5; class L6; class L7; class R2; class R3; class R4; class R5; class R6; class R7; }; };
 class FST_Vehicle_Land_SabreAPC_base_F: FST_Vehicle_Land_Base {};
 class FST_Vehicle_Land_SabreAPC: FST_Vehicle_Land_SabreAPC_base_F {
  canFloat=0; // 29 Nov P26z30: in-water control (Miran: "lost turning and movement control in the water ... just skidded"), v10 turn test pick: nofloat
  class Wheels: Wheels {
   class L2: L2 { maxDroop=0.15; maxCompression=0.15; springStrength=1650000; springDamperRate=105000; };
   class L3: L3 { maxDroop=0.15; maxCompression=0.15; springStrength=1650000; springDamperRate=105000; };
   class L4: L4 { maxDroop=0.15; maxCompression=0.15; springStrength=1650000; springDamperRate=105000; };
   class L5: L5 { maxDroop=0.15; maxCompression=0.15; springStrength=1650000; springDamperRate=105000; };
   class L6: L6 { maxDroop=0.15; maxCompression=0.15; springStrength=1650000; springDamperRate=105000; };
   class L7: L7 { maxDroop=0.15; maxCompression=0.15; springStrength=1650000; springDamperRate=105000; };
   class R2: R2 { maxDroop=0.15; maxCompression=0.15; springStrength=1650000; springDamperRate=105000; };
   class R3: R3 { maxDroop=0.15; maxCompression=0.15; springStrength=1650000; springDamperRate=105000; };
   class R4: R4 { maxDroop=0.15; maxCompression=0.15; springStrength=1650000; springDamperRate=105000; };
   class R5: R5 { maxDroop=0.15; maxCompression=0.15; springStrength=1650000; springDamperRate=105000; };
   class R6: R6 { maxDroop=0.15; maxCompression=0.15; springStrength=1650000; springDamperRate=105000; };
   class R7: R7 { maxDroop=0.15; maxCompression=0.15; springStrength=1650000; springDamperRate=105000; };
  };
 };
 class FST_Recon_Saber: FST_Saber {
  peakTorque=7200;
  // Its existing separate 120 km/h setting is inherited from the loaded class.
 };
};
