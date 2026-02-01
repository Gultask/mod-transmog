-- Shapeshift Transmog NPC - Image of Naralex
-- Entry: 190020 (configurable in ShapeshiftTransmog.NpcEntry)

SET @ENTRY := 190020;
SET @NPCTEXT := 601090;

-- Delete existing if present
DELETE FROM `creature_template` WHERE `entry` = @ENTRY;

-- Insert NPC template
INSERT INTO `creature_template` (`entry`, `difficulty_entry_1`, `difficulty_entry_2`, `difficulty_entry_3`, `KillCredit1`, `KillCredit2`, `name`, `subname`, `IconName`, `gossip_menu_id`, `minlevel`, `maxlevel`, `exp`, `faction`, `npcflag`, `speed_walk`, `speed_run`, `scale`, `rank`, `dmgschool`, `DamageModifier`, `BaseAttackTime`, `RangeAttackTime`, `BaseVariance`, `RangeVariance`, `unit_class`, `unit_flags`, `unit_flags2`, `dynamicflags`, `family`, `type`, `type_flags`, `lootid`, `pickpocketloot`, `skinloot`, `PetSpellDataId`, `VehicleId`, `mingold`, `maxgold`, `AIName`, `MovementType`, `HoverHeight`, `HealthModifier`, `ManaModifier`, `ArmorModifier`, `ExperienceModifier`, `RacialLeader`, `movementId`, `RegenHealth`, `mechanic_immune_mask`, `spell_school_immune_mask`, `flags_extra`, `ScriptName`, `VerifiedBuild`) VALUES
(@ENTRY, 0, 0, 0, 0, 0, 'Image of Naralex', 'Shapeshift Transmog', 'Speak', 0, 80, 80, 2, 35, 1, 1, 1.14286, 1, 0, 0, 1, 2000, 2000, 1, 1, 1, 33536, 2048, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0, 0, '', 0, 1, 1, 1, 1, 1, 0, 0, 1, 0, 0, 2, 'npc_shapeshift_transmogrifier', 0);

-- NPC model (Naralex in Night Elf form - druidy appearance)
DELETE FROM `creature_template_model` WHERE `CreatureID` = @ENTRY;
INSERT INTO `creature_template_model` (`CreatureID`, `Idx`, `CreatureDisplayID`, `DisplayScale`, `Probability`, `VerifiedBuild`) VALUES
(190020, 0, 4216, 1, 100, 0);

-- NPC text for gossip
DELETE FROM `npc_text` WHERE `ID` = @NPCTEXT;
INSERT INTO `npc_text` (`ID`, `text0_0`, `text0_1`, `BroadcastTextID0`, `lang0`, `Probability0`, `em0_0`, `em0_1`, `em0_2`, `em0_3`, `em0_4`, `em0_5`) VALUES
(@NPCTEXT, 'I can assist you with attuning your form to the various schools of druidic magic, if you please. Through my connection to the Emerald Dream, I have witnessed many forms of the wild.', '', 0, 0, 1, 0, 0, 0, 0, 0, 0);

-- Optional: Spawn location (example: near Moonglade flight master)
-- Uncomment and adjust coordinates as needed:
-- SET @CGUID := (SELECT IFNULL(MAX(guid), 0) + 1 FROM creature);
-- DELETE FROM `creature` WHERE `id1` = @ENTRY;
-- INSERT INTO `creature` (`guid`, `id1`, `map`, `spawnMask`, `phaseMask`, `position_x`, `position_y`, `position_z`, `orientation`) VALUES
-- (@CGUID, @ENTRY, 1, 1, 1, 7863.5, -2560.0, 487.0, 0.0);
