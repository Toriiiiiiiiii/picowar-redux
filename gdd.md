# Picowar - Game Design Document

## Contents

1. [Introduction](#introduction)
2. [Battle Overview](#battle-overview)
3. [Bases](#bases)
   * [Main Operating Base](#main-operating-base)
   * [Forward Operating Base](#forward-operating-base)
4. [Construction](#construction)
5. [Defensive Structures](#defensive-structures)
6. [Resources](#resources)
   * [Supply](#supply)
   * [Reserve Manpower](#reserve-manpower)
   * [Army Size](#army-size)
   * [Morale](#morale)
7. [Infantry Units](#infantry-units)
8. [Infantry Behaviour](#infantry-behaviour)
   * [Squad Lead](#squad-lead)
   * [Standard Infantry](#standard-infantry)
   * [Machinegunner](#machine-gunner)
   * [Drone Pilot](#drone-pilot)
   * [Medic](#medic)
9. [Vehicles](#vehicles)
10. [Controlling Units](#controlling-units)
11. [Enemy AI](#enemy-ai)


## Introduction

***This project does not use Generative AI for __anything__. Every line of code, every sound effect, and every texture/sprite was created solely by me. This project is for those who want a realistic, modern indie RTS without any of the AI slop being pumped out today. If Defilade interested you, but the AI put you off, this is the game for you.***

*Picowar* is a large-scale RTS game written in C++. The player takes control over a platoon and fights for control over an area of land against an AI opponent. There is great opportunity for multiplayer gameplay but there are no plans for this as of yet.

The game will feature an in-depth control system and have detailed squad AI with real soldiers that all want to stay alive. The soldiers will be capable of thinking for themselves to an extent, taking cover where possible to ensure their own safety. Each soldier will have their own personality that impacts how they act in combat, as well as how they respond to certain events such as a squadmate being hit or taking suppressive fire. Each squad will be split into two fire teams, which support each other during assaults. If the squad leader is wounded or KIA, a fireteam leader will take over the squad leader's role. Each squad has its own morale, which is affected by different factors such as ammunition and losses. If a squad runs out of morale, they are very likely to surrender if they hit contact. It is therefore crucial that the player doesn't neglect their frontline troops, and ensures that they rotate units to keep their lines strong.

## Battle Overview

Battles take place on a large map (Current plans are for a ~5km by 5km map) that is procedurally generated. The two teams fight for control over a number of objectives scattered around the map. Controlling more objectives reveals intel on the location of the enemy's MOB (Main Operating Base), which they can attack with enough objectives controlled. There are a number of different victory conditions, and they are as follows:

* **Total Victory**: The player controls enough objectives to reveal the location of the enemy MOB and launches a successful attack to take the base.
* **Morale Victory**: The player inflicts enough casualties on the enemy's forces, or completely disrupts the enemy's supply lines. The enemy forces run out of morale and give up.
* **Manpower Victory**: The player completely depletes the enemy's manpower reserves and the enemy becomes completely unable to reinforce their lines. The remaining forces retreat and surrender.
* **Control Victory**: The player gains complete control over all the objectives on the battlefield and pushes the enemy back fully.

Achieving victory in a battle should be a fair challenge for the player, requiring strategy and a combination of different squad types to claim supremacy over the enemy. The player should feel forced to regard the AI as a serious threat, but should not feel that any loss was unfair and unpreventable. At the end of the battle, the player should be able to view various statistics and tactical information to understand how the enemy acted and gain valuable insights into how effective/ineffective they were throughout the battle.

## Bases

There are two types of bases that can be present on the battlefield. Each side gets exactly one **Main Operating Base (MOB)** and can build any number of **Forward Operating Bases (FOB)**.

### Main Operating Base

The MOB is the most important location on the battlefield. Units can *only* be recruited and deployed here, and it is the central supply hub for the battle. A MOB remains completely hidden from the enemy unless the enemy holds a sufficient number of objectives on the battlefield, at which point its location is revealed and it opens up for attack. The primary objective of a battle is to locate and capture the opponents MOB. A number of buildings can be constructed at the MOB, which each serve a different purpose for the battle.

* **Barracks**: A building that allows the player to train and deploy troops to the battlefield.
* **Vehicle Depot**: A building that allows for the construction of vehicles.
* **Supply Depot**: A building that increases the available supply. Important later in a battle when there are more FOBs requiring constant supply.
* **Fire Direction Center**: A building that increases the accuracy of mortars and artillery. Useful later on when assaulting well-fortified positions.
* **Living Quarters**: A building that increases the total number of men that can be deployed to the battlefield.
* **Hospital**: A building that is used to treat soldiers away from the front lines. Greatly increases the chances of a wounded soldier surviving and returning to the fight.
* **Radio Tower**: Increases the range of friendly drones, so long as they can connect to the tower.

### Forward Operating Base

A FOB is an essential piece of infrastructure on the battlefield. Their primary purpose is to provide a resupply point closer to the front lines. In order to be effective, a FOB requires a protected supply line to the MOB or another FOB. FOBs do not get the same level of protection as the MOB: they can be attacked at any time and do not require intel from captured objectives to be revealed to the enemy. There are a limited number of buildings that can also be built around a FOB.

* **Supply Depot**: Used to store an excess of supply. Useful for FOBs closer to the front where troops are in need of constant resupply and rotation.
* **Field Hospital**: Acts as a medical facility closer to the front. Provides triage and sends serious cases to the hospital at the MOB.
* **Repair Station**: Used to repair damaged vehicles closer to the front line.
* **Radio Tower**: Increases the range of friendly drones, so long as they can connect to the tower.

Due to their importance, FOBs should be defended constantly by the player.

## Construction

Construction is an essential feature in picowar. Both the player and AI need to build defences and utilities in order to capture, and then hold, any amount of ground. Any unit can build, however specialised units and vehicles are more effective than the standard infantry squad. Each construction requires a certain amount of supply to build, and those supplies must be physically moved to the construction site before the structure can be built. For example, to build a field hospital at a front line FOB, supply must first be moved from the MOB along a supply line, and then be transported from the FOB to the construction site by another unit.

In order to build a structure, the player must first open up the building UI by pressing `B` or the on-screen button. From there, they can select the structure from a list, which is futher broken down into three categories: MOB, FOB and defence. The player then clicks a point on the map, which will set down the construction site. The closest engineering squad or construction vehicle will then automatically transport the required supplies and construct the building.

## Defensive Structures

In order to protect bases and captured land, defensive structures are essential. These range from foxholes to trenches to large bunkers. Each one serves a purpose, and contribute to holding ground. Like all other structures, they require supplies to be built, and as such many should not be built while under fire.

| Structure | Supply Requirement | Function
|---|---|---
| Foxhole | 0 | Small hole used to provide cover for a single squad.
| Trench | 0 | Long ditch used to provide cover for a number of units.
| Dugout | 0 | Small underground tunnel used to take cover from artillery, drones or mortars
| MG Emplacement | 100 | Static machine gun that provides little cover, but a lot of firepower
| EW Emplacement | 200 | Static radio jammer that disrupts enemy drones within a certain radius, but is very easily located and destroyed.
| AA Emplacement | 1000 | Static anti-air emplacement that can be used to destroy enemy aircraft. Limited effectiveness against drones.
| Razor wire | 50 (per 100m) | Line of razor wire that injures and slows any infantry that tries to cross it.
| Czech Hedgehog | 25 | Cheap anti-tank obstacle used to prevent armoured vehicles.
| AP Mine | 100 | Small cluster of AP mines used to stop infantry assaults.
| AT Mine | 250 | Small cluster of AT miens used to stop armoured assaults.
| Sandbag Bunker | 200 | Bunker that provides good cover from small arms and decent cover against explosions.
| Concrete Bunker | 1000 | Bunker that provides excellent cover from small arms and explosions.
| Guard Tower | 500 | Tower that provides excellent view and high-ground for a single squad, but is easily destroyed.

## Resources

In order to succeed in battle, good resource management is essential. Picowar has four key resources that need to be managed:

* Supply
* Reserve Manpower
* Army Size
* Morale

### Supply

**Supply** is the basic resource that has the most impact on a player's effectiveness in battle. It is the basic currency of the game - supply is needed to build and repair structures, construct vehicles, as well as recruit and maintain troops. Supply is generated at a constant rate from the MOB, until it reaches maximum capacity. To increase the maximum capacity of supply at the MOB or a FOB, supply depots can be built.

Supply is transported from the MOB to all of a player's FOBs through the use of supply lines, which are created automatically when a FOB is built. Additional supply lines can be created by the player by building Supply Trucks at a vehicle depot, which can be assigned to transport supply from one location to another (eg between FOBs). Supply Trucks are completely defenseless, so the player needs to consider defenses for all their supply lines.

If a supply truck is destroyed, all of the supply it carries is lost. This makes it possible for complete disruption of the supply chain, which can cripple an entire army's strength.

### Reserve Manpower

Each army has a total manpower budget. Only so many men can be sent into the fight - if reserve manpower is depleted then no new units can be trained, and no new vehicles can be constructed. This makes hospitals necessary - it is preferable to save wounded men and send them back to the front than it is to recruit new units and waste manpower. This also forces the player to avoid risky assaults where a lot of men may be lost, and forces them to play with better strategy to avoid mass-casualty events.

### Army Size

The player can only have a certain number of men on the field at any given time. The player must take care to ensure their army is well-balanced, and that they make good use of the limited number of squads they can have. Over time, as the player accumulates supply, they can construct Living Quarters at the MOB to increase the Army Size cap, but there is only a limited amount of space at the MOB to do so. The player is therefore forced to plan out their forces ahead of time, instead of spamming out hundreds of basic infantry units for human wave assaults.

### Morale

In Picowar, Morale is not just a bar that triggers a lose-state when it reaches zero. Instead, each deployed unit has its own morale meter that impacts their performance in battle. If a unit's morale reaches zero, they will surrender to the enemy at the first chance they get, desert their post, or (in particularly extreme cases), mutinate and turn hostile. It is crucial to ensure that all units are rotated, and are not exposed to harsh conditions for prolonged periods of time. 

Morale is affected by the following factors:

* **Squad Losses** (High effect on morale): If a soldier falls within a squad, the squad's morale takes a large hit.
* **Friendly Losses** (Low effect on morale): Soldiers falling accross the battlefield has a minor loss of morale for all squads.
* **Supply** (Medium effect on morale): Better supplied units have a higher level of morale in general. If a unit cannot be resupplied, their morale will drop.
* **Taking Fire** (Medium effect on morale): The longer a unit spends under fire, the lower their morale. It recovers over time while away from enemies.
* **Enemy Losses** (Low effect on morale): Enemy soldiers falling has a small morale boost for all units.
* **Map Control** (Medium effect on morale): Units get a morale boost when friendly forces control large portions of the battlefield. The opposite also applies.


## Infantry Units

Infantry forms the backbone of an army in Picowar. Vehicles cannot capture an objective or base - this job falls on the infantry. Each unit consists of a variety of soldier types:

| Soldier Type | Weapons | Other Gear | Behaviour Profile
|---|---|---|---
| Squad Leader | Rifle, Grenades, Smoke Grenades | Radio | Squad Lead
| Fire Team Leader | Rifle, Grenades, Smoke Grenades | Radio | Squad Lead
| Rifleman | Rifle, Grenades, Smoke Grenades | N/A | Standard Infantry
| Automatic Rifleman | LMG, Grenades | N/A | Machinegunner
| Machine Gunner | HMG | N/A | Machinegunner
| Grenadier | Rifle, Grenade Launcher, Grenades, Smoke Grenades | N/A | Standard Infantry
| Drone Pilot | Rifle, Smoke Grenades | Drones | Drone Pilot
| Combat Medic | Rifle, Smoke Grenades | Medical supplies | Medic
| AT Gunner | Rifle, RPG, Smoke Grenades | N/A | Standard Infantry
| Anti-Drone | Rifle, Shotgun, Smoke Grenades | EW Pack | Standard Infantry

Each unit is split into two fireteams, and follows the Squad Leader. If the Squad Leader falls, the Alpha FTL takes over. If Alpha FTL is also down, Bravo FTL takes over. If SL and both FTL fall, the squad surrenders or retreats.

| Unit Name | Fire Team Alpha | Fire Team Bravo
|---|---|---
| Rifle Squad | Fire Team Leader, Rifleman x2, Combat Medic, Automatic Rifleman | Fire Team Leader, Grenadier x2, AT Gunner
| Machinegun Squad | Fire Team Leader, Rifleman, Combat Medic, Machine Gunner | N/A
| Drone Squad | Fire Team Leader, Rifleman, Combat Medic, Drone Pilot | N/A
| Anti-Drone Squad | Fire Team Leader, Rifleman, Combat Medic, Anti-Drone x2 | Fire Team Leader, Rifleman x3
| Anti-Tank Squad | Fire Team Leader, Rifleman, Combat Medic, AT Gunner x2 | Fire Team Leader, Rifleman x3

A squad is composed of either 5 or 10 soldiers, depending on the number of fire teams. Every squad has a Squad Leader.

## Infantry Behaviour

There are 5 different behaviour profiles that each soldier can be assigned. Each one behaves slightly differently. However, two soldiers with the same profile may act differently depending on their weapons and equiment. For example, a Grenadier and AT Gunner act differently despite both having the "Standard Infantry" behaviour profile.

### Squad Lead

A soldier with this behaviour profile is more autonomous than others. They can make certain decisions themselves (eg falling back to resupply or surrendering). A squad lead will attempt to communicate via radio, for example to call in mortars on a target. If no soldiers in a squad has this profile, the squad will disband. Otherwise acts as standard infantry.

### Standard Infantry

The baseline behaviour profile that most soldiers share.
* **On hard contact**, the soldier tries to find cover within a 10m radius. If there is no cover, they then search for concealment within a 10m radius. If there is none, they go prone, throw smoke if possible, and crawl towards the nearest cover (preferred) or concealment within a 100m radius. 
* **On soft contact**, the soldier finds the closest cover within a 100m radius before opening fire.
* **During an assault**, the soldier moves between cover within a 50m radius. If there is no cover, they will throw smokes or go prone. They move towards the target.

### Machinegunner

A soldier that provides suppressive fire support instead of performing assaults.
* **On hard contact**, the soldier dashes towards the nearest cover within a 100m radius. They go prone and suppress in the direction of contact.
* **On soft contact**, the soldier finds concealment before laying down suppressive fire in direction of contact.
* **During an assault**, the soldier holds back in cover and lays down suppressive fire on the target. They do not move towards the target.

### Drone Pilot

A soldier that specialises in drone warfare. In hard and soft contact, they take cover like Standard Infantry. If the contact is over 50m away, they attack with drones. Otherwise, they attack with rifles.

During an assault, the soldier holds back in cover and provides drone support.

### Medic

Acts like Standard Infantry in most cases. However, if someone on the squad is hit they throw smokes and attempt to recover the wounded man. They perform basic first aid and then continue fighting.

## Vehicles

## Controlling Units

## Enemy AI
