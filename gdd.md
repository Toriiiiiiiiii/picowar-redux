# Picowar - Game Design Document

## Contents

1. [Introduction](#introduction)
2. [Battle Overview](#battle-overview)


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
