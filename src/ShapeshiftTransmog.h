#ifndef DEF_SHAPESHIFT_TRANSMOG_H
#define DEF_SHAPESHIFT_TRANSMOG_H

#include "Player.h"
#include "Config.h"
#include "ScriptMgr.h"
#include "ScriptedGossip.h"
#include <unordered_map>
#include <unordered_set>
#include <vector>

// Form flags for bitmask - which forms a display can be used for
enum ShapeshiftTransmogFormFlags : uint32
{
    SSTMOG_FORM_FLAG_NONE       = 0x00,
    SSTMOG_FORM_FLAG_CAT        = 0x01,
    SSTMOG_FORM_FLAG_BEAR       = 0x02,
    SSTMOG_FORM_FLAG_AQUATIC    = 0x04,
    SSTMOG_FORM_FLAG_TRAVEL     = 0x08,
    SSTMOG_FORM_FLAG_FLIGHT     = 0x10,
    SSTMOG_FORM_FLAG_MOONKIN    = 0x20,
    SSTMOG_FORM_FLAG_TREE       = 0x40,
    SSTMOG_FORM_FLAG_ALL        = 0x7F
};

// Gossip menu sender IDs
enum ShapeshiftTransmogGossipSender
{
    SSTMOG_SENDER_MAIN_MENU     = 100,
    SSTMOG_SENDER_SELECT_FORM   = 101,
    SSTMOG_SENDER_SELECT_DISPLAY= 102,
    SSTMOG_SENDER_CONFIRM       = 103,
    SSTMOG_SENDER_REMOVE        = 104,
    SSTMOG_SENDER_PAGE_NEXT     = 105,
    SSTMOG_SENDER_PAGE_PREV     = 106
};

// Form types for storage - maps to actual ShapeshiftForm enum
enum ShapeshiftTransmogFormType : uint8
{
    SSTMOG_TYPE_CAT      = 0,
    SSTMOG_TYPE_BEAR     = 1,
    SSTMOG_TYPE_AQUATIC  = 2,
    SSTMOG_TYPE_TRAVEL   = 3,
    SSTMOG_TYPE_FLIGHT   = 4,
    SSTMOG_TYPE_MOONKIN  = 5,
    SSTMOG_TYPE_TREE     = 6,
    SSTMOG_TYPE_MAX      = 7
};

// Display info structure - loaded from database
struct ShapeshiftDisplayInfo
{
    uint32 displayId;
    uint32 formFlags;           // Bitmask of which forms this display can be used for
    float scale;                // Scale modifier (1.0 = default)
    std::string name;           // Default name (enUS)
    std::unordered_map<LocaleConstant, std::string> localizedNames;

    std::string GetName(LocaleConstant locale) const
    {
        auto it = localizedNames.find(locale);
        if (it != localizedNames.end() && !it->second.empty())
            return it->second;
        return name;
    }

    bool IsValidForForm(ShapeshiftTransmogFormType formType) const
    {
        return (formFlags & (1 << formType)) != 0;
    }
};

class ShapeshiftTransmog
{
public:
    static ShapeshiftTransmog* instance();

    // Display info cache (displayId -> info)
    typedef std::unordered_map<uint32, ShapeshiftDisplayInfo> DisplayInfoMap;
    DisplayInfoMap displayInfoMap;

    // Per-account unlocked displays
    typedef std::unordered_map<uint32, std::unordered_set<uint32>> UnlockedDisplaysMap;
    UnlockedDisplaysMap unlockedDisplays; // accountId -> set of displayIds

    // Per-character active displays
    typedef std::unordered_map<uint8, uint32> ActiveDisplaysPerForm; // formType -> displayId
    typedef std::unordered_map<ObjectGuid, ActiveDisplaysPerForm> ActiveDisplaysMap;
    ActiveDisplaysMap activeDisplays; // playerGUID -> (formType -> displayId)

    // Pagination cache for gossip
    typedef std::unordered_map<ObjectGuid, uint32> PaginationCache;
    PaginationCache pageCache; // playerGUID -> current page

    // Selected form cache for gossip
    typedef std::unordered_map<ObjectGuid, uint8> SelectedFormCache;
    SelectedFormCache selectedFormCache; // playerGUID -> selected form type

    // Config
    bool IsEnabled;
    uint32 NpcEntry;
    uint32 NpcText;
    uint32 ItemsPerPage;

    // Methods
    void LoadConfig(bool reload);
    void LoadDisplays();
    void LoadUnlocks();
    void LoadActiveDisplays(ObjectGuid playerGUID);
    void UnloadActiveDisplays(ObjectGuid playerGUID);

    // Display management
    bool AddDisplay(uint32 displayId, uint32 formFlags, const std::string& name, float scale = 1.0f);
    bool RemoveDisplay(uint32 displayId);
    ShapeshiftDisplayInfo const* GetDisplayInfo(uint32 displayId) const;
    std::vector<ShapeshiftDisplayInfo const*> GetDisplaysForForm(ShapeshiftTransmogFormType formType) const;

    // Unlock management
    bool UnlockDisplay(uint32 accountId, uint32 displayId);
    bool LockDisplay(uint32 accountId, uint32 displayId);
    bool HasUnlockedDisplay(uint32 accountId, uint32 displayId) const;
    bool UnlockAllDisplays(uint32 accountId);
    bool LockAllDisplays(uint32 accountId);
    std::vector<ShapeshiftDisplayInfo const*> GetUnlockedDisplaysForForm(uint32 accountId, ShapeshiftTransmogFormType formType) const;

    // Active transmog management
    bool SetActiveDisplay(Player* player, ShapeshiftTransmogFormType formType, uint32 displayId);
    bool ClearActiveDisplay(Player* player, ShapeshiftTransmogFormType formType);
    uint32 GetActiveDisplay(ObjectGuid playerGUID, ShapeshiftTransmogFormType formType) const;
    void ClearAllActiveDisplays(Player* player);

    // Utility
    static ShapeshiftTransmogFormType GetFormTypeFromShapeshiftForm(ShapeshiftForm form);
    static ShapeshiftForm GetShapeshiftFormFromFormType(ShapeshiftTransmogFormType formType);
    static const char* GetFormName(ShapeshiftTransmogFormType formType, LocaleConstant locale = LOCALE_enUS);
    static uint32 GetFormFlag(ShapeshiftTransmogFormType formType);

    // Apply the transmog display to a player
    uint32 GetTransmoggedDisplayId(Player* player, ShapeshiftForm form) const;
    ShapeshiftDisplayInfo const* GetTransmoggedDisplayInfo(Player* player, ShapeshiftForm form) const;

    [[nodiscard]] bool IsShapeshiftTransmogEnabled() const { return IsEnabled; }
};

#define sShapeshiftTransmog ShapeshiftTransmog::instance()

#endif
