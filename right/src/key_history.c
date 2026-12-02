#include "config_manager.h"
#include "key_history.h"
#include "postponer.h"

typedef enum {
    DoubletapState_Blocked,
    DoubletapState_First,
    DoubletapState_Multitap,
    DoubletapState_Doubletap,
} doubletap_state_t;

typedef struct {
    const key_state_t *keyState;
    uint8_t keyActivationId;
    uint32_t timestamp;
    doubletap_state_t doubletapState;
} previous_key_event_type_t;

static previous_key_event_type_t lastPress;

// The press before lastPress, for require-prior-idle (typing streak detection).
static const key_state_t *previousPressKey;
static uint32_t previousPressTime;

void KeyHistory_RecordPress(const key_state_t *keyState)
{
    const bool isMultitap = 
        keyState == lastPress.keyState
        && lastPress.doubletapState != DoubletapState_Blocked
        && CurrentPostponedTime < lastPress.timestamp + Cfg.DoubletapTimeout;
    const bool isDoubletap = isMultitap &&
        (lastPress.doubletapState == DoubletapState_First || lastPress.doubletapState == DoubletapState_Multitap);

    previousPressKey = lastPress.keyState;
    previousPressTime = lastPress.timestamp;

    lastPress = (previous_key_event_type_t){
        .keyState = keyState,
        .keyActivationId = keyState->activationId,
        .timestamp = CurrentPostponedTime,
        .doubletapState = isDoubletap ? DoubletapState_Doubletap :
            isMultitap ? DoubletapState_Multitap :
            DoubletapState_First,
    };
}

void KeyHistory_RecordRelease(const key_state_t *keyState)
{
    if (keyState != lastPress.keyState) {
        lastPress.doubletapState = DoubletapState_Blocked;
    }
}

bool KeyHistory_WasLastDoubletap()
{
    return lastPress.doubletapState == DoubletapState_Doubletap;
}

bool KeyHistory_WasLastMultitap()
{
    return lastPress.doubletapState >= DoubletapState_Multitap;
}

// True if keyState's current press came less than idleMs after the press before it,
// and that earlier key isn't being held as a secondary role (a modifier chord).
bool KeyHistory_IsTypingStreak(const key_state_t *keyState, uint16_t idleMs)
{
    const bool isLastPress = lastPress.keyState == keyState
        && lastPress.keyActivationId == keyState->activationId;

    return isLastPress
        && previousPressKey != NULL
        && previousPressKey->secondaryState != SecondaryRoleState_Secondary
        && lastPress.timestamp - previousPressTime < idleMs;
}
