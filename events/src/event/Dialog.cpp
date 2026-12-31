// "Dialog" event system: text boxes.
#include "event/FlowRunner.h"
#include "event/Handlers.h"
#include "game/Hud.h"
#include "game/LoadManager.h"
#include "game/World.h"

namespace event { namespace dialog {

// 0x07e8b30 _ZN5event6dialog13GetLastResultERKNS_8QueryArgE
int GetLastResult(const QueryArg&) {
    DialogManager::instance();
    LockedScreen<DialogScreen> dialog = ScreenManager::instance().find<DialogScreen>();
    uint8_t result = dialog.get()->mResult;
    return result == 2;
}

// 0x07e8cf0 _ZN5event6dialog14GetLastResult4ERKNS_8QueryArgE
int GetLastResult4(const QueryArg&) {
    DialogManager::instance();
    LockedScreen<DialogScreen> dialog = ScreenManager::instance().find<DialogScreen>();
    uint8_t result = dialog.get()->mResult;
    switch (result) {
    case 2: return 1;
    case 3: return 2;
    case 4: return 3;
    }
    return 0;
}

// 0x07e8ad0 _ZN5event6dialog18ShowItemGetMessageERKNS_9ActionArgE
ActionResult ShowItemGetMessage(const ActionArg& arg) {
    ore::StringView symbol = arg.params().getString("itemSymbol");
    return showItemGetMessage(symbol);
}

// 0x07e7bd0 _ZZN5event6dialog16ShowSystemDialogERKNS_9ActionArgEENK3$_2clEv
// 0x07e8290 _ZNSt3__110__function6__funcIZZN5event6dialog16ShowSystemDialogERKNS2_9ActionArgEENK3$_2clEvEUlvE0_NS_9allocatorIS8_EEFvvEEclEv
// 0x07e8440 _ZNSt3__110__function6__funcIZZN5event6dialog16ShowSystemDialogERKNS2_9ActionArgEENK3$_2clEvEUlvE_NS_9allocatorIS8_EEFbvEEclEv
// 0x07e4be0 _ZN5event6dialog16ShowSystemDialogERKNS_9ActionArgE
ActionResult ShowSystemDialog(const ActionArg& arg) {
    ore::StringView name = arg.params().getString("message");
    Message message = DialogManager::instance().findMessage(name);
    if (!message.mText) return nullptr;
    auto shown = waitFor(ScreenManager::instance().open(MessageScreen::KIND), [] {});
    ActionResult result = runAfter(shown, [message]() -> ActionResult {
        TaskManager& tasks = World::instance().mTasks;
        LockedScreen<MessageScreen> screen = ScreenManager::instance().find<MessageScreen>();
        if (!screen) return nullptr;
        screen.get()->setMessage(message);
        return tasks.wait(
            [] {
                if (LoadManager::instance().isIdle()) return true;
                LockedScreen<MessageScreen> screen = ScreenManager::instance().find<MessageScreen>();
                if (!screen) return true;
                return !screen.get()->mIsOpen;
            },
            [] {
                LockedScreen<MessageScreen> screen = ScreenManager::instance().find<MessageScreen>();
                if (screen) screen.get()->start();
            },
            false, TaskOptions());
    }, [] { return std::shared_ptr<ActionTask>(); });
    whenEnded(LoadManager::instance().current(), [] { ScreenManager::instance().close(MessageScreen::KIND); });
    return result;
}

// 0x07e4840 _ZZN5event6dialog6ShowTLERKNS_9ActionArgEENK3$_4clEv
// 0x07e45a0 _ZZN5event6dialog6ShowTLERKNS_9ActionArgEENK3$_5clEv
// 0x07e4320 _ZN5event6dialog6ShowTLERKNS_9ActionArgE
ActionResult ShowTL(const ActionArg& arg) {
    ore::StringView name = arg.params().getString("message");
    int trigger = arg.trigger();
    if (trigger != ActionContext::cTrigger_Enter && trigger != ActionContext::cTrigger_Leave) return nullptr;
    runClip(
        arg.runner(), arg,
        [name] {
            Message message = DialogManager::instance().findMessage(name);
            if (message.mText) {
                DialogManager::instance();
                LockedScreen<DialogScreen> dialog = ScreenManager::instance().find<DialogScreen>();
                dialog.get()->show(message, true);
            }
        },
        nullptr,
        [] {
            DialogManager::instance();
            LockedScreen<DialogScreen> dialog = ScreenManager::instance().find<DialogScreen>();
            dialog.get()->close();
        });
    return nullptr;
}

// 0x07e3950 _ZZN5event6dialog4ShowERKNS_9ActionArgEENK3$_6clEv
// 0x07e3420 _ZN5event6dialog4ShowERKNS_9ActionArgE
ActionResult Show(const ActionArg& arg) {
    ore::StringView name = arg.params().getString("message");
    Message message = DialogManager::instance().findMessage(name);
    if (!message.mText) return nullptr;
    DialogManager::instance();
    LockedScreen<DialogScreen> dialog = ScreenManager::instance().find<DialogScreen>();
    return waitFor(dialog.get()->show(message, true), [] {
        DialogManager::instance();
        LockedScreen<DialogScreen> dialog = ScreenManager::instance().find<DialogScreen>();
        dialog.get()->cancel();
    });
}

// 0x07e40d0 _ZZN5event6dialog8ShowKeepERKNS_9ActionArgEENK3$_7clEv
// 0x07e3ba0 _ZN5event6dialog8ShowKeepERKNS_9ActionArgE
ActionResult ShowKeep(const ActionArg& arg) {
    ore::StringView name = arg.params().getString("message");
    Message message = DialogManager::instance().findMessage(name);
    if (!message.mText) return nullptr;
    DialogManager::instance();
    LockedScreen<DialogScreen> dialog = ScreenManager::instance().find<DialogScreen>();
    return waitFor(dialog.get()->show(message, false), [] {
        DialogManager::instance();
        LockedScreen<DialogScreen> dialog = ScreenManager::instance().find<DialogScreen>();
        dialog.get()->cancel();
    });
}

}}  // namespace event::dialog
