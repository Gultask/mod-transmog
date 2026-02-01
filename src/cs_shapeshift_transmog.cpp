/*
 * Shapeshift Transmog Command Script
 * Commands for managing shapeshift transmog unlocks and displays
 */

#include "Chat.h"
#include "Player.h"
#include "ScriptMgr.h"
#include "ShapeshiftTransmog.h"
#include "CharacterCache.h"
#include "DatabaseEnv.h"

using namespace Acore::ChatCommands;

class shapeshift_transmog_commandscript : public CommandScript
{
public:
    shapeshift_transmog_commandscript() : CommandScript("shapeshift_transmog_commandscript") { }

    ChatCommandTable GetCommands() const override
    {
        static ChatCommandTable unlockTable =
        {
            { "all", HandleUnlockAll, SEC_GAMEMASTER, Console::Yes },
            { "",    HandleUnlock,    SEC_GAMEMASTER, Console::Yes }
        };

        static ChatCommandTable lockTable =
        {
            { "all", HandleLockAll, SEC_GAMEMASTER, Console::Yes },
            { "",    HandleLock,    SEC_GAMEMASTER, Console::Yes }
        };

        static ChatCommandTable displayTable =
        {
            { "add",    HandleDisplayAdd,    SEC_ADMINISTRATOR, Console::Yes },
            { "remove", HandleDisplayRemove, SEC_ADMINISTRATOR, Console::Yes },
            { "list",   HandleDisplayList,   SEC_GAMEMASTER,    Console::Yes }
        };

        static ChatCommandTable transformogTable =
        {
            { "unlock",  unlockTable                                              },
            { "lock",    lockTable                                                },
            { "display", displayTable                                             },
            { "list",    HandleListUnlocked,   SEC_PLAYER,        Console::No     },
            { "reload",  HandleReload,         SEC_ADMINISTRATOR, Console::Yes    }
        };

        static ChatCommandTable commandTable =
        {
            { "transformmog", transformogTable }
        };

        return commandTable;
    }

    // .transformmog unlock <displayId> [player]
    static bool HandleUnlock(ChatHandler* handler, uint32 displayId, Optional<PlayerIdentifier> player)
    {
        if (!sShapeshiftTransmog->IsShapeshiftTransmogEnabled())
        {
            handler->SendErrorMessage("Shapeshift transmog is disabled.");
            return true;
        }

        auto dispInfo = sShapeshiftTransmog->GetDisplayInfo(displayId);
        if (!dispInfo)
        {
            handler->SendErrorMessage("Display ID {} does not exist.", displayId);
            return false;
        }

        if (!player)
            player = PlayerIdentifier::FromTargetOrSelf(handler);

        if (!player)
            return false;

        uint32 accountId = 0;
        Player* target = player->GetConnectedPlayer();

        if (target)
        {
            accountId = target->GetSession()->GetAccountId();
        }
        else
        {
            auto charInfo = sCharacterCache->GetCharacterCacheByGuid(player->GetGUID());
            if (!charInfo)
            {
                handler->SendErrorMessage("Character not found.");
                return false;
            }
            accountId = charInfo->AccountId;
        }

        if (sShapeshiftTransmog->UnlockDisplay(accountId, displayId))
        {
            handler->PSendSysMessage("Unlocked display '{}' (ID: {}) for {}.",
                dispInfo->name, displayId, player->GetName());

            if (target && target != handler->GetPlayer())
            {
                ChatHandler(target->GetSession()).PSendSysMessage(
                    "You have unlocked a new shapeshift appearance: {} (ID: {})",
                    dispInfo->GetName(target->GetSession()->GetSessionDbLocaleIndex()), displayId);
            }
        }
        else
        {
            handler->PSendSysMessage("{} already has display '{}' (ID: {}) unlocked.",
                player->GetName(), dispInfo->name, displayId);
        }

        return true;
    }

    // .transformmog unlock all [player]
    static bool HandleUnlockAll(ChatHandler* handler, Optional<PlayerIdentifier> player)
    {
        if (!sShapeshiftTransmog->IsShapeshiftTransmogEnabled())
        {
            handler->SendErrorMessage("Shapeshift transmog is disabled.");
            return true;
        }

        if (!player)
            player = PlayerIdentifier::FromTargetOrSelf(handler);

        if (!player)
            return false;

        uint32 accountId = 0;
        Player* target = player->GetConnectedPlayer();

        if (target)
        {
            accountId = target->GetSession()->GetAccountId();
        }
        else
        {
            auto charInfo = sCharacterCache->GetCharacterCacheByGuid(player->GetGUID());
            if (!charInfo)
            {
                handler->SendErrorMessage("Character not found.");
                return false;
            }
            accountId = charInfo->AccountId;
        }

        if (sShapeshiftTransmog->UnlockAllDisplays(accountId))
        {
            handler->PSendSysMessage("Unlocked all shapeshift displays for {}.", player->GetName());

            if (target && target != handler->GetPlayer())
            {
                ChatHandler(target->GetSession()).SendSysMessage(
                    "All shapeshift appearances have been unlocked for you!");
            }
        }
        else
        {
            handler->PSendSysMessage("{} already has all displays unlocked or no displays exist.",
                player->GetName());
        }

        return true;
    }

    // .transformmog lock <displayId> [player]
    static bool HandleLock(ChatHandler* handler, uint32 displayId, Optional<PlayerIdentifier> player)
    {
        if (!sShapeshiftTransmog->IsShapeshiftTransmogEnabled())
        {
            handler->SendErrorMessage("Shapeshift transmog is disabled.");
            return true;
        }

        auto dispInfo = sShapeshiftTransmog->GetDisplayInfo(displayId);
        if (!dispInfo)
        {
            handler->SendErrorMessage("Display ID {} does not exist.", displayId);
            return false;
        }

        if (!player)
            player = PlayerIdentifier::FromTargetOrSelf(handler);

        if (!player)
            return false;

        uint32 accountId = 0;
        Player* target = player->GetConnectedPlayer();

        if (target)
        {
            accountId = target->GetSession()->GetAccountId();
        }
        else
        {
            auto charInfo = sCharacterCache->GetCharacterCacheByGuid(player->GetGUID());
            if (!charInfo)
            {
                handler->SendErrorMessage("Character not found.");
                return false;
            }
            accountId = charInfo->AccountId;
        }

        if (sShapeshiftTransmog->LockDisplay(accountId, displayId))
        {
            handler->PSendSysMessage("Locked display '{}' (ID: {}) for {}.",
                dispInfo->name, displayId, player->GetName());
        }
        else
        {
            handler->PSendSysMessage("{} does not have display '{}' (ID: {}) unlocked.",
                player->GetName(), dispInfo->name, displayId);
        }

        return true;
    }

    // .transformmog lock all [player]
    static bool HandleLockAll(ChatHandler* handler, Optional<PlayerIdentifier> player)
    {
        if (!sShapeshiftTransmog->IsShapeshiftTransmogEnabled())
        {
            handler->SendErrorMessage("Shapeshift transmog is disabled.");
            return true;
        }

        if (!player)
            player = PlayerIdentifier::FromTargetOrSelf(handler);

        if (!player)
            return false;

        uint32 accountId = 0;
        Player* target = player->GetConnectedPlayer();

        if (target)
        {
            accountId = target->GetSession()->GetAccountId();
        }
        else
        {
            auto charInfo = sCharacterCache->GetCharacterCacheByGuid(player->GetGUID());
            if (!charInfo)
            {
                handler->SendErrorMessage("Character not found.");
                return false;
            }
            accountId = charInfo->AccountId;
        }

        if (sShapeshiftTransmog->LockAllDisplays(accountId))
        {
            handler->PSendSysMessage("Locked all shapeshift displays for {}.", player->GetName());
        }
        else
        {
            handler->PSendSysMessage("{} has no displays unlocked.", player->GetName());
        }

        return true;
    }

    // .transformmog display add <displayId> <formFlags> <scale> <name>
    static bool HandleDisplayAdd(ChatHandler* handler, uint32 displayId, uint32 formFlags, float scale, Tail name)
    {
        if (!sShapeshiftTransmog->IsShapeshiftTransmogEnabled())
        {
            handler->SendErrorMessage("Shapeshift transmog is disabled.");
            return true;
        }

        if (name.empty())
        {
            handler->SendErrorMessage("You must provide a name for the display.");
            return false;
        }

        if (scale <= 0.0f)
        {
            handler->SendErrorMessage("Scale must be a positive number.");
            return false;
        }

        std::string displayName = std::string(name);

        if (sShapeshiftTransmog->AddDisplay(displayId, formFlags, displayName, scale))
        {
            handler->PSendSysMessage("Added display '{}' (ID: {}) with form flags 0x{:02X}, scale {:.2f}.",
                displayName, displayId, formFlags, scale);

            // Show which forms it applies to
            std::string forms;
            if (formFlags & SSTMOG_FORM_FLAG_CAT) forms += "Cat, ";
            if (formFlags & SSTMOG_FORM_FLAG_BEAR) forms += "Bear, ";
            if (formFlags & SSTMOG_FORM_FLAG_AQUATIC) forms += "Aquatic, ";
            if (formFlags & SSTMOG_FORM_FLAG_TRAVEL) forms += "Travel, ";
            if (formFlags & SSTMOG_FORM_FLAG_FLIGHT) forms += "Flight, ";
            if (formFlags & SSTMOG_FORM_FLAG_MOONKIN) forms += "Moonkin, ";
            if (formFlags & SSTMOG_FORM_FLAG_TREE) forms += "Tree, ";

            if (!forms.empty())
            {
                forms = forms.substr(0, forms.length() - 2); // Remove trailing ", "
                handler->PSendSysMessage("Valid forms: {}", forms);
            }
        }
        else
        {
            handler->SendErrorMessage("Display ID {} already exists.", displayId);
        }

        return true;
    }

    // .transformmog display remove <displayId>
    static bool HandleDisplayRemove(ChatHandler* handler, uint32 displayId)
    {
        if (!sShapeshiftTransmog->IsShapeshiftTransmogEnabled())
        {
            handler->SendErrorMessage("Shapeshift transmog is disabled.");
            return true;
        }

        auto dispInfo = sShapeshiftTransmog->GetDisplayInfo(displayId);
        if (!dispInfo)
        {
            handler->SendErrorMessage("Display ID {} does not exist.", displayId);
            return false;
        }

        std::string displayName = dispInfo->name;

        if (sShapeshiftTransmog->RemoveDisplay(displayId))
        {
            handler->PSendSysMessage("Removed display '{}' (ID: {}).", displayName, displayId);
        }

        return true;
    }

    // .transformmog display list
    static bool HandleDisplayList(ChatHandler* handler)
    {
        if (!sShapeshiftTransmog->IsShapeshiftTransmogEnabled())
        {
            handler->SendErrorMessage("Shapeshift transmog is disabled.");
            return true;
        }

        if (sShapeshiftTransmog->displayInfoMap.empty())
        {
            handler->SendSysMessage("No shapeshift displays defined.");
            return true;
        }

        handler->SendSysMessage("Available shapeshift displays:");
        handler->SendSysMessage("-----------------------------");

        for (auto const& pair : sShapeshiftTransmog->displayInfoMap)
        {
            auto const& info = pair.second;

            std::string forms;
            if (info.formFlags & SSTMOG_FORM_FLAG_CAT) forms += "C";
            if (info.formFlags & SSTMOG_FORM_FLAG_BEAR) forms += "B";
            if (info.formFlags & SSTMOG_FORM_FLAG_AQUATIC) forms += "Q";
            if (info.formFlags & SSTMOG_FORM_FLAG_TRAVEL) forms += "T";
            if (info.formFlags & SSTMOG_FORM_FLAG_FLIGHT) forms += "F";
            if (info.formFlags & SSTMOG_FORM_FLAG_MOONKIN) forms += "M";
            if (info.formFlags & SSTMOG_FORM_FLAG_TREE) forms += "L";

            handler->PSendSysMessage("  ID: {} | Name: {} | Scale: {:.2f} | Forms: [{}]",
                info.displayId, info.name, info.scale, forms);
        }

        handler->SendSysMessage("-----------------------------");
        handler->SendSysMessage("Form flags: C=Cat, B=Bear, Q=Aquatic, T=Travel, F=Flight, M=Moonkin, L=Tree");

        return true;
    }

    // .transformmog list - Show player's unlocked displays
    static bool HandleListUnlocked(ChatHandler* handler)
    {
        if (!sShapeshiftTransmog->IsShapeshiftTransmogEnabled())
        {
            handler->SendErrorMessage("Shapeshift transmog is disabled.");
            return true;
        }

        Player* player = handler->GetPlayer();
        if (!player)
            return false;

        uint32 accountId = player->GetSession()->GetAccountId();
        LocaleConstant locale = player->GetSession()->GetSessionDbLocaleIndex();

        auto accIt = sShapeshiftTransmog->unlockedDisplays.find(accountId);
        if (accIt == sShapeshiftTransmog->unlockedDisplays.end() || accIt->second.empty())
        {
            handler->SendSysMessage("You have not unlocked any shapeshift appearances.");
            return true;
        }

        handler->SendSysMessage("Your unlocked shapeshift appearances:");
        handler->SendSysMessage("-----------------------------");

        for (uint8 formType = SSTMOG_TYPE_CAT; formType < SSTMOG_TYPE_MAX; ++formType)
        {
            auto displays = sShapeshiftTransmog->GetUnlockedDisplaysForForm(accountId, (ShapeshiftTransmogFormType)formType);
            if (displays.empty())
                continue;

            std::string formName = sShapeshiftTransmog->GetFormName((ShapeshiftTransmogFormType)formType, locale);
            handler->PSendSysMessage("[{}]:", formName);

            uint32 activeDisplay = sShapeshiftTransmog->GetActiveDisplay(player->GetGUID(), (ShapeshiftTransmogFormType)formType);

            for (auto const* dispInfo : displays)
            {
                std::string marker = (dispInfo->displayId == activeDisplay) ? " [ACTIVE]" : "";
                handler->PSendSysMessage("  - {} (ID: {}){}",
                    dispInfo->GetName(locale), dispInfo->displayId, marker);
            }
        }

        return true;
    }

    // .transformmog reload
    static bool HandleReload(ChatHandler* handler)
    {
        sShapeshiftTransmog->LoadConfig(true);
        sShapeshiftTransmog->LoadDisplays();
        sShapeshiftTransmog->LoadUnlocks();

        handler->SendSysMessage("Shapeshift transmog configuration, displays, and unlocks reloaded.");
        return true;
    }
};

void AddSC_shapeshift_transmog_commandscript()
{
    new shapeshift_transmog_commandscript();
}
