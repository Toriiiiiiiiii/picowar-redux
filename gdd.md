# Picowar - Game Design Document

## Contents

1. [Introduction](#introduction)
2. [Battle Overview](#battle-overview)


## Introduction

*Picowar* is a large-scale RTS game written in C++. The player takes control over a platoon and fights for control over an area of land against an AI opponent. There is great opportunity for multiplayer gameplay but there are no plans for this as of yet.

The game will feature an in-depth control system and have detailed squad AI with real soldiers that all want to stay alive. The soldiers will be capable of thinking for themselves to an extent, taking cover where possible to ensure their own safety. Each soldier will have their own personality that impacts how they act in combat, as well as how they respond to certain events such as a squadmate being hit or taking suppressive fire. Each squad will be split into two fire teams, which support each other during assaults. If the squad leader is wounded or KIA, a fireteam leader will take over the squad leader's role. Each squad has its own morale, which is affected by different factors such as ammunition and losses. If a squad runs out of morale, they are very likely to surrender if they hit contact. It is therefore crucial that the player doesn't neglect their frontline troops, and ensures that they rotate units to keep their lines strong.

## Battle Overview
