#include "ShapeshiftTransmog.h"
#include "DatabaseEnv.h"
#include "Log.h"
#include "ObjectMgr.h"

ShapeshiftTransmog* ShapeshiftTransmog::instance()
{
    static ShapeshiftTransmog instance;
    return &instance;
}

void ShapeshiftTransmog::LoadConfig(bool reload)
{
    if (reload)
        LOG_INFO("module", "ShapeshiftTransmog: Reloading configuration...");

    IsEnabled = sConfigMgr->GetOption<bool>("ShapeshiftTransmog.Enable", true);
    NpcEntry = sConfigMgr->GetOption<uint32>("ShapeshiftTransmog.NpcEntry", 190020);
    NpcText = sConfigMgr->GetOption<uint32>("ShapeshiftTransmog.NpcText", 601090);
    ItemsPerPage = sConfigMgr->GetOption<uint32>("ShapeshiftTransmog.ItemsPerPage", 15);

    if (ItemsPerPage < 5)
        ItemsPerPage = 5;
    if (ItemsPerPage > 20)
        ItemsPerPage = 20;

    LOG_INFO("module", "ShapeshiftTransmog: Configuration loaded. Enabled: {}", IsEnabled ? "Yes" : "No");
}

void ShapeshiftTransmog::LoadDisplays()
{
    uint32 oldMSTime = getMSTime();
    displayInfoMap.clear();

    QueryResult result = WorldDatabase.Query(
        "SELECT display_id, form_flags, scale, name_default, "
        "name_koKR, name_frFR, name_deDE, name_zhCN, name_zhTW, "
        "name_esES, name_esMX, name_ruRU "
        "FROM custom_shapeshift_displays"
    );

    if (!result)
    {
        LOG_INFO("module", "ShapeshiftTransmog: Loaded 0 shapeshift displays. Table `custom_shapeshift_displays` is empty or doesn't exist.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();
        uint32 displayId = fields[0].Get<uint32>();
        uint32 formFlags = fields[1].Get<uint32>();
        float scale = fields[2].Get<float>();
        std::string name = fields[3].Get<std::string>();

        ShapeshiftDisplayInfo info;
        info.displayId = displayId;
        info.formFlags = formFlags;
        info.scale = scale > 0.0f ? scale : 1.0f;
        info.name = name;

        // Load localized names
        if (!fields[4].IsNull()) info.localizedNames[LOCALE_koKR] = fields[4].Get<std::string>();
        if (!fields[5].IsNull()) info.localizedNames[LOCALE_frFR] = fields[5].Get<std::string>();
        if (!fields[6].IsNull()) info.localizedNames[LOCALE_deDE] = fields[6].Get<std::string>();
        if (!fields[7].IsNull()) info.localizedNames[LOCALE_zhCN] = fields[7].Get<std::string>();
        if (!fields[8].IsNull()) info.localizedNames[LOCALE_zhTW] = fields[8].Get<std::string>();
        if (!fields[9].IsNull()) info.localizedNames[LOCALE_esES] = fields[9].Get<std::string>();
        if (!fields[10].IsNull()) info.localizedNames[LOCALE_esMX] = fields[10].Get<std::string>();
        if (!fields[11].IsNull()) info.localizedNames[LOCALE_ruRU] = fields[11].Get<std::string>();

        displayInfoMap[displayId] = info;
        ++count;
    } while (result->NextRow());

    LOG_INFO("module", "ShapeshiftTransmog: Loaded {} shapeshift displays in {} ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void ShapeshiftTransmog::LoadUnlocks()
{
    uint32 oldMSTime = getMSTime();
    unlockedDisplays.clear();

    QueryResult result = CharacterDatabase.Query(
        "SELECT account_id, display_id FROM custom_shapeshift_unlocks"
    );

    if (!result)
    {
        LOG_INFO("module", "ShapeshiftTransmog: Loaded 0 shapeshift unlocks. Table `custom_shapeshift_unlocks` is empty or doesn't exist.");
        return;
    }

    uint32 count = 0;
    do
    {
        Field* fields = result->Fetch();
        uint32 accountId = fields[0].Get<uint32>();
        uint32 displayId = fields[1].Get<uint32>();

        // Only load if the display exists
        if (displayInfoMap.find(displayId) != displayInfoMap.end())
        {
            unlockedDisplays[accountId].insert(displayId);
            ++count;
        }
    } while (result->NextRow());

    LOG_INFO("module", "ShapeshiftTransmog: Loaded {} shapeshift unlocks in {} ms", count, GetMSTimeDiffToNow(oldMSTime));
}

void ShapeshiftTransmog::LoadActiveDisplays(ObjectGuid playerGUID)
{
    activeDisplays.erase(playerGUID);

    QueryResult result = CharacterDatabase.Query(
        "SELECT form_type, display_id FROM custom_shapeshift_active WHERE character_guid = {}",
        playerGUID.GetCounter()
    );

    if (!result)
        return;

    do
    {
        Field* fields = result->Fetch();
        uint8 formType = fields[0].Get<uint8>();
        uint32 displayId = fields[1].Get<uint32>();

        if (formType < SSTMOG_TYPE_MAX && displayInfoMap.find(displayId) != displayInfoMap.end())
        {
            activeDisplays[playerGUID][formType] = displayId;
        }
    } while (result->NextRow());
}

void ShapeshiftTransmog::UnloadActiveDisplays(ObjectGuid playerGUID)
{
    activeDisplays.erase(playerGUID);
    pageCache.erase(playerGUID);
    selectedFormCache.erase(playerGUID);
}

bool ShapeshiftTransmog::AddDisplay(uint32 displayId, uint32 formFlags, const std::string& name, float scale)
{
    if (displayInfoMap.find(displayId) != displayInfoMap.end())
        return false;

    if (scale <= 0.0f)
        scale = 1.0f;

    ShapeshiftDisplayInfo info;
    info.displayId = displayId;
    info.formFlags = formFlags;
    info.scale = scale;
    info.name = name;
    displayInfoMap[displayId] = info;

    WorldDatabase.Execute(
        "INSERT INTO custom_shapeshift_displays (display_id, form_flags, scale, name_default) VALUES ({}, {}, {}, '{}')",
        displayId, formFlags, scale, name
    );

    return true;
}

bool ShapeshiftTransmog::RemoveDisplay(uint32 displayId)
{
    if (displayInfoMap.find(displayId) == displayInfoMap.end())
        return false;

    displayInfoMap.erase(displayId);

    WorldDatabase.Execute("DELETE FROM custom_shapeshift_displays WHERE display_id = {}", displayId);
    CharacterDatabase.Execute("DELETE FROM custom_shapeshift_unlocks WHERE display_id = {}", displayId);
    CharacterDatabase.Execute("DELETE FROM custom_shapeshift_active WHERE display_id = {}", displayId);

    return true;
}

ShapeshiftDisplayInfo const* ShapeshiftTransmog::GetDisplayInfo(uint32 displayId) const
{
    auto it = displayInfoMap.find(displayId);
    if (it != displayInfoMap.end())
        return &it->second;
    return nullptr;
}

std::vector<ShapeshiftDisplayInfo const*> ShapeshiftTransmog::GetDisplaysForForm(ShapeshiftTransmogFormType formType) const
{
    std::vector<ShapeshiftDisplayInfo const*> result;
    uint32 flag = GetFormFlag(formType);

    for (auto const& pair : displayInfoMap)
    {
        if (pair.second.formFlags & flag)
            result.push_back(&pair.second);
    }

    return result;
}

bool ShapeshiftTransmog::UnlockDisplay(uint32 accountId, uint32 displayId)
{
    if (displayInfoMap.find(displayId) == displayInfoMap.end())
        return false;

    if (unlockedDisplays[accountId].find(displayId) != unlockedDisplays[accountId].end())
        return false; // Already unlocked

    unlockedDisplays[accountId].insert(displayId);

    CharacterDatabase.Execute(
        "INSERT INTO custom_shapeshift_unlocks (account_id, display_id) VALUES ({}, {})",
        accountId, displayId
    );

    return true;
}

bool ShapeshiftTransmog::LockDisplay(uint32 accountId, uint32 displayId)
{
    auto accIt = unlockedDisplays.find(accountId);
    if (accIt == unlockedDisplays.end())
        return false;

    auto dispIt = accIt->second.find(displayId);
    if (dispIt == accIt->second.end())
        return false;

    accIt->second.erase(dispIt);

    CharacterDatabase.Execute(
        "DELETE FROM custom_shapeshift_unlocks WHERE account_id = {} AND display_id = {}",
        accountId, displayId
    );

    return true;
}

bool ShapeshiftTransmog::HasUnlockedDisplay(uint32 accountId, uint32 displayId) const
{
    auto accIt = unlockedDisplays.find(accountId);
    if (accIt == unlockedDisplays.end())
        return false;

    return accIt->second.find(displayId) != accIt->second.end();
}

bool ShapeshiftTransmog::UnlockAllDisplays(uint32 accountId)
{
    uint32 count = 0;
    for (auto const& pair : displayInfoMap)
    {
        if (UnlockDisplay(accountId, pair.first))
            ++count;
    }
    return count > 0;
}

bool ShapeshiftTransmog::LockAllDisplays(uint32 accountId)
{
    auto accIt = unlockedDisplays.find(accountId);
    if (accIt == unlockedDisplays.end() || accIt->second.empty())
        return false;

    accIt->second.clear();

    CharacterDatabase.Execute(
        "DELETE FROM custom_shapeshift_unlocks WHERE account_id = {}",
        accountId
    );

    // Also clear active displays for all characters on this account
    // This would require looking up all characters, so just leave active as-is
    // They'll fail silently when the form changes

    return true;
}

std::vector<ShapeshiftDisplayInfo const*> ShapeshiftTransmog::GetUnlockedDisplaysForForm(uint32 accountId, ShapeshiftTransmogFormType formType) const
{
    std::vector<ShapeshiftDisplayInfo const*> result;

    auto accIt = unlockedDisplays.find(accountId);
    if (accIt == unlockedDisplays.end())
        return result;

    uint32 flag = GetFormFlag(formType);

    for (uint32 displayId : accIt->second)
    {
        auto dispIt = displayInfoMap.find(displayId);
        if (dispIt != displayInfoMap.end() && (dispIt->second.formFlags & flag))
            result.push_back(&dispIt->second);
    }

    // Sort by name
    std::sort(result.begin(), result.end(), [](ShapeshiftDisplayInfo const* a, ShapeshiftDisplayInfo const* b) {
        return a->name < b->name;
    });

    return result;
}

bool ShapeshiftTransmog::SetActiveDisplay(Player* player, ShapeshiftTransmogFormType formType, uint32 displayId)
{
    if (!player || formType >= SSTMOG_TYPE_MAX)
        return false;

    // Verify player has this display unlocked
    uint32 accountId = player->GetSession()->GetAccountId();
    if (!HasUnlockedDisplay(accountId, displayId))
        return false;

    // Verify display is valid for this form
    auto dispInfo = GetDisplayInfo(displayId);
    if (!dispInfo || !dispInfo->IsValidForForm(formType))
        return false;

    ObjectGuid playerGUID = player->GetGUID();
    activeDisplays[playerGUID][formType] = displayId;

    CharacterDatabase.Execute(
        "REPLACE INTO custom_shapeshift_active (character_guid, form_type, display_id) VALUES ({}, {}, {})",
        playerGUID.GetCounter(), formType, displayId
    );

    // If player is currently in this form, update the display and scale
    ShapeshiftForm currentForm = player->GetShapeshiftForm();
    if (GetFormTypeFromShapeshiftForm(currentForm) == formType)
    {
        player->SetDisplayId(displayId);
        player->SetObjectScale(dispInfo->scale);
    }

    return true;
}

bool ShapeshiftTransmog::ClearActiveDisplay(Player* player, ShapeshiftTransmogFormType formType)
{
    if (!player || formType >= SSTMOG_TYPE_MAX)
        return false;

    ObjectGuid playerGUID = player->GetGUID();

    auto playerIt = activeDisplays.find(playerGUID);
    if (playerIt == activeDisplays.end())
        return false;

    auto formIt = playerIt->second.find(formType);
    if (formIt == playerIt->second.end())
        return false;

    playerIt->second.erase(formIt);

    CharacterDatabase.Execute(
        "DELETE FROM custom_shapeshift_active WHERE character_guid = {} AND form_type = {}",
        playerGUID.GetCounter(), formType
    );

    return true;
}

uint32 ShapeshiftTransmog::GetActiveDisplay(ObjectGuid playerGUID, ShapeshiftTransmogFormType formType) const
{
    auto playerIt = activeDisplays.find(playerGUID);
    if (playerIt == activeDisplays.end())
        return 0;

    auto formIt = playerIt->second.find(formType);
    if (formIt == playerIt->second.end())
        return 0;

    return formIt->second;
}

void ShapeshiftTransmog::ClearAllActiveDisplays(Player* player)
{
    if (!player)
        return;

    ObjectGuid playerGUID = player->GetGUID();
    activeDisplays.erase(playerGUID);

    CharacterDatabase.Execute(
        "DELETE FROM custom_shapeshift_active WHERE character_guid = {}",
        playerGUID.GetCounter()
    );
}

ShapeshiftTransmogFormType ShapeshiftTransmog::GetFormTypeFromShapeshiftForm(ShapeshiftForm form)
{
    switch (form)
    {
        case FORM_CAT:
            return SSTMOG_TYPE_CAT;
        case FORM_BEAR:
        case FORM_DIREBEAR:
            return SSTMOG_TYPE_BEAR;
        case FORM_AQUA:
            return SSTMOG_TYPE_AQUATIC;
        case FORM_TRAVEL:
            return SSTMOG_TYPE_TRAVEL;
        case FORM_FLIGHT:
        case FORM_FLIGHT_EPIC:
            return SSTMOG_TYPE_FLIGHT;
        case FORM_MOONKIN:
            return SSTMOG_TYPE_MOONKIN;
        case FORM_TREE:
            return SSTMOG_TYPE_TREE;
        default:
            return SSTMOG_TYPE_MAX; // Invalid/unsupported
    }
}

ShapeshiftForm ShapeshiftTransmog::GetShapeshiftFormFromFormType(ShapeshiftTransmogFormType formType)
{
    switch (formType)
    {
        case SSTMOG_TYPE_CAT:
            return FORM_CAT;
        case SSTMOG_TYPE_BEAR:
            return FORM_BEAR;
        case SSTMOG_TYPE_AQUATIC:
            return FORM_AQUA;
        case SSTMOG_TYPE_TRAVEL:
            return FORM_TRAVEL;
        case SSTMOG_TYPE_FLIGHT:
            return FORM_FLIGHT;
        case SSTMOG_TYPE_MOONKIN:
            return FORM_MOONKIN;
        case SSTMOG_TYPE_TREE:
            return FORM_TREE;
        default:
            return FORM_NONE;
    }
}

const char* ShapeshiftTransmog::GetFormName(ShapeshiftTransmogFormType formType, LocaleConstant /*locale*/)
{
    // TODO: Add localization support
    switch (formType)
    {
        case SSTMOG_TYPE_CAT:
            return "Cat Form";
        case SSTMOG_TYPE_BEAR:
            return "Bear Form";
        case SSTMOG_TYPE_AQUATIC:
            return "Aquatic Form";
        case SSTMOG_TYPE_TRAVEL:
            return "Travel Form";
        case SSTMOG_TYPE_FLIGHT:
            return "Flight Form";
        case SSTMOG_TYPE_MOONKIN:
            return "Moonkin Form";
        case SSTMOG_TYPE_TREE:
            return "Tree of Life";
        default:
            return "Unknown Form";
    }
}

uint32 ShapeshiftTransmog::GetFormFlag(ShapeshiftTransmogFormType formType)
{
    if (formType >= SSTMOG_TYPE_MAX)
        return 0;
    return 1 << formType;
}

uint32 ShapeshiftTransmog::GetTransmoggedDisplayId(Player* player, ShapeshiftForm form) const
{
    auto dispInfo = GetTransmoggedDisplayInfo(player, form);
    return dispInfo ? dispInfo->displayId : 0;
}

ShapeshiftDisplayInfo const* ShapeshiftTransmog::GetTransmoggedDisplayInfo(Player* player, ShapeshiftForm form) const
{
    if (!player || !IsEnabled)
        return nullptr;

    ShapeshiftTransmogFormType formType = GetFormTypeFromShapeshiftForm(form);
    if (formType >= SSTMOG_TYPE_MAX)
        return nullptr;

    uint32 displayId = GetActiveDisplay(player->GetGUID(), formType);
    if (displayId == 0)
        return nullptr;

    // Verify the player still has this unlocked
    uint32 accountId = player->GetSession()->GetAccountId();
    if (!HasUnlockedDisplay(accountId, displayId))
        return nullptr;

    // Verify display is still valid for this form
    auto dispInfo = GetDisplayInfo(displayId);
    if (!dispInfo || !dispInfo->IsValidForForm(formType))
        return nullptr;

    return dispInfo;
}
