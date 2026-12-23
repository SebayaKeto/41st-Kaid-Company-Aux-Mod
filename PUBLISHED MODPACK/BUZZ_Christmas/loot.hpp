#define LOOT(CLASS,RARITY,AMOUNT) class CLASS { rarity=#RARITY; amount=AMOUNT; };

class CfgBUZZChristmas
{
	// ---- Rarities ----
	class Rarities
	{
		class Common
		{
			displayName="Common";
			color[]={0.29,0.41,1,1};
			weight=60;
			announce=0;
		};
		class Uncommon
		{
			displayName="Uncommon";
			color[]={0.20,0.72,0.35,1};
			weight=25;
			announce=0;
		};
		class Rare
		{
			displayName="Rare";
			color[]={0.62,0.31,1,1};
			weight=10;
			announce=0;
		};
		class Epic
		{
			displayName="Epic";
			color[]={0.92,0.29,0.29,1};
			weight=4;
			announce=1;
		};
		class Legendary
		{
			displayName="Legendary";
			color[]={1,0.80,0.15,1};
			weight=1;
			announce=1;
		};
	};

	// ---- Loot Tables ----
	class Crates
	{
		class Present_Green
		{
			displayName="Green Present";
			class Items
			{
				LOOT(IDA_BactaBandage,Common,10)
				LOOT(ACE_tourniquet,Common,5)
				LOOT(IDA_BattleStim,Common,2)
				LOOT(BUZZ_SpareAmmo,Uncommon,5)
				LOOT(FST_grenade_Detonator_mag,Uncommon,3)
				LOOT(SZ_Elf_Hat,Rare,1)
				LOOT(SZ_Santa_Hat,Rare,1)
				LOOT(41st_CandyCane_Hammer,Epic,1)
				LOOT(41st_CandyCane_Knife,Epic,1)
				LOOT(SquadShieldMagazine,Epic,1)
				LOOT(WBK_lightsaber_jedi_TwoSided,Legendary,1)
			};
		};
		class Present_Red
		{
			displayName="Red Present";
			class Items
			{
				LOOT(IDA_BactaBandage,Common,10)
				LOOT(ACE_tourniquet,Common,5)
				LOOT(IDA_BattleStim,Common,2)
				LOOT(BUZZ_SpareAmmo,Uncommon,5)
				LOOT(FST_grenade_Detonator_mag,Uncommon,3)
				LOOT(SZ_Elf_Hat,Rare,1)
				LOOT(SZ_Santa_Hat,Rare,1)
				LOOT(41st_CandyCane_Hammer,Epic,1)
				LOOT(41st_CandyCane_Knife,Epic,1)
				LOOT(SquadShieldMagazine,Epic,1)
				LOOT(WBK_lightsaber3_green,Legendary,1)
			};
		};
		class Present_Yellow
		{
			displayName="Yellow Present";
			class Items
			{
				LOOT(IDA_BactaBandage,Common,10)
				LOOT(ACE_tourniquet,Common,5)
				LOOT(IDA_BattleStim,Common,2)
				LOOT(BUZZ_SpareAmmo,Uncommon,5)
				LOOT(FST_grenade_Detonator_mag,Uncommon,3)
				LOOT(SZ_Elf_Hat,Rare,1)
				LOOT(SZ_Santa_Hat,Rare,1)
				LOOT(41st_CandyCane_Hammer,Epic,1)
				LOOT(41st_CandyCane_Knife,Epic,1)
				LOOT(SquadShieldMagazine,Epic,1)
				LOOT(WBK_lightsaber3_yellow,Legendary,1)
			};
		};
	};
};
