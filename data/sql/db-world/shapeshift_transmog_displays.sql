-- Shapeshift Transmog - Display Definitions
-- This table stores the master list of available shapeshift displays

CREATE TABLE IF NOT EXISTS `custom_shapeshift_displays` (
    `display_id`    INT UNSIGNED NOT NULL COMMENT 'Creature DisplayID',
    `form_flags`    INT UNSIGNED NOT NULL DEFAULT 0 COMMENT 'Bitmask: 1=Cat, 2=Bear, 4=Aquatic, 8=Travel, 16=Flight, 32=Moonkin, 64=Tree',
    `scale`         FLOAT NOT NULL DEFAULT 1.0 COMMENT 'Scale modifier (1.0 = default size)',
    `name_default`  VARCHAR(100) NOT NULL DEFAULT '' COMMENT 'Default name (enUS)',
    `name_koKR`     VARCHAR(100) DEFAULT NULL COMMENT 'Korean name',
    `name_frFR`     VARCHAR(100) DEFAULT NULL COMMENT 'French name',
    `name_deDE`     VARCHAR(100) DEFAULT NULL COMMENT 'German name',
    `name_zhCN`     VARCHAR(100) DEFAULT NULL COMMENT 'Simplified Chinese name',
    `name_zhTW`     VARCHAR(100) DEFAULT NULL COMMENT 'Traditional Chinese name',
    `name_esES`     VARCHAR(100) DEFAULT NULL COMMENT 'Spanish (Spain) name',
    `name_esMX`     VARCHAR(100) DEFAULT NULL COMMENT 'Spanish (Mexico) name',
    `name_ruRU`     VARCHAR(100) DEFAULT NULL COMMENT 'Russian name',
    PRIMARY KEY (`display_id`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COMMENT='Shapeshift Transmog - Available Displays';

-- Form Flags Reference:
-- SSTMOG_FORM_FLAG_CAT     = 0x01 (1)   - Cat Form
-- SSTMOG_FORM_FLAG_BEAR    = 0x02 (2)   - Bear Form (includes Dire Bear)
-- SSTMOG_FORM_FLAG_AQUATIC = 0x04 (4)   - Aquatic Form
-- SSTMOG_FORM_FLAG_TRAVEL  = 0x08 (8)   - Travel Form
-- SSTMOG_FORM_FLAG_FLIGHT  = 0x10 (16)  - Flight Form (includes Swift Flight)
-- SSTMOG_FORM_FLAG_MOONKIN = 0x20 (32)  - Moonkin Form
-- SSTMOG_FORM_FLAG_TREE    = 0x40 (64)  - Tree of Life Form
-- SSTMOG_FORM_FLAG_ALL     = 0x7F (127) - All forms

-- Example entries (uncomment and modify as needed):
-- INSERT INTO `custom_shapeshift_displays` (`display_id`, `form_flags`, `scale`, `name_default`) VALUES
-- (892, 1, 1.0, 'Panther'),                  -- Cat Form only, default scale
-- (643, 3, 1.5, 'Coyote'),                   -- Cat + Bear, scaled up 50%
-- (29415, 2, 1.0, 'Polar Bear'),             -- Bear Form only
-- (4652, 8, 0.8, 'White Stag'),              -- Travel Form, scaled down 20%
-- (21243, 16, 1.0, 'Purple Storm Crow'),     -- Flight Form only
-- (15374, 32, 1.2, 'Owlkin'),                -- Moonkin Form, scaled up 20%
-- (864, 64, 0.7, 'Ancient of Lore');         -- Tree of Life, scaled down 30%
INSERT IGNORE INTO `custom_shapeshift_displays` (`display_id`, `form_flags`, `scale`, `name_default`) VALUES
-- Cat Form
(643, 1, 1.0, 'Coyote'),
(4317, 1, 1.5, 'Blue Serpent'),
(26774, 1, 0.75, 'Bone Spider'),
-- (15013, 1, 0.6, 'Spirit of Bethekk'),
-- Bear Form
-- Cat + Bear Form
(14521, 3, 0.5, 'Purple Silithid'),
(657, 3, 1.4, 'Black Worgen'),
(11180, 3, 1.4, 'White Worgen'),
(26787, 3, 1, 'Bloodmoon Worgen'),
-- Travel Form
(229, 8, 0.8, 'Horse'),
-- Moonkin Form 
(21630, 32, 0.4, 'Hawk Spirit'),
(15991, 32, 1, 'Faerie Dragon');
-- Bear + Moonkin Form
-- (21633, 34, 0.4, 'Dragonhawk Spirit'),