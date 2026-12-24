# Picowar - Game Design Document

## Contents

1. [Introduction](#introduction)
2. [Battle Overview](#battle-overview)
3. [Bases](#bases)
   * [Main Operating Base](#main-operating-base)
   * [Forward Operating Base](#forward-operating-base)


## Introduction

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
