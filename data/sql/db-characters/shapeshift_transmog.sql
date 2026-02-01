-- Shapeshift Transmog - Character Database Tables

-- Per-account unlocked displays
CREATE TABLE IF NOT EXISTS `custom_shapeshift_unlocks` (
    `account_id`    INT UNSIGNED NOT NULL COMMENT 'Account ID',
    `display_id`    INT UNSIGNED NOT NULL COMMENT 'Display ID from custom_shapeshift_displays',
    PRIMARY KEY (`account_id`, `display_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Shapeshift Transmog - Account Unlocks';

-- Per-character active transmog per form
CREATE TABLE IF NOT EXISTS `custom_shapeshift_active` (
    `character_guid` INT UNSIGNED NOT NULL COMMENT 'Character GUID',
    `form_type`      TINYINT UNSIGNED NOT NULL COMMENT '0=Cat, 1=Bear, 2=Aquatic, 3=Travel, 4=Flight, 5=Moonkin, 6=Tree',
    `display_id`     INT UNSIGNED NOT NULL COMMENT 'Display ID from custom_shapeshift_displays',
    PRIMARY KEY (`character_guid`, `form_type`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Shapeshift Transmog - Active Transmogs Per Character';

-- Cleanup orphaned data (run periodically if desired)
-- DELETE FROM custom_shapeshift_active WHERE NOT EXISTS (SELECT 1 FROM characters WHERE characters.guid = custom_shapeshift_active.character_guid);
