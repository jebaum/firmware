#include "tests.h"
#include "lufa/HIDClassCommon.h"
#include "secondary_role_driver.h"

// Secondary role test: positive safetyMargin (release-order based)
// Release as secondary role, but resolve as primary due to positive safety margin.
// Key u has primary=u, secondary=LS
// Press u, press i, release i, 20ms, release u -> u i
static const test_action_t test_secondary_role_positive_safety[] = {
    TEST_SET_CONFIG("secondaryRole.defaultStrategy advanced"),
    TEST_SET_CONFIG("secondaryRole.advanced.timeout 350"),
    TEST_SET_CONFIG("secondaryRole.advanced.timeoutAction secondary"),
    TEST_SET_CONFIG("secondaryRole.advanced.safetyMargin 50"),
    TEST_SET_CONFIG("secondaryRole.advanced.triggeringEvent release"),
    TEST_SET_SECONDARY_ROLE("u", HID_KEYBOARD_SC_U, SecondaryRole_LeftShift),
    TEST_SET_ACTION("i", "i"),
    TEST_PRESS______("u"),
    TEST_DELAY__(20),
    TEST_PRESS______("i"),
    TEST_DELAY__(60),
    TEST_RELEASE__U("i"),
    TEST_DELAY__(20),
    TEST_RELEASE__U("u"),
    TEST_DELAY__(50),
    TEST_EXPECT__________("u"),
    TEST_EXPECT__________("u i"),
    TEST_EXPECT__________("u "),
    TEST_EXPECT__________(""),

    TEST_END()
};

// Secondary role test: negative safetyMargin (biased towards secondary role)
// Release as a primary role, but resolve as secondary due to negative safety margin.
// Key u has primary=u, secondary=LS
// Press u, press i, release u, release i -> LS LS-i i
static const test_action_t test_secondary_role_negative_safety[] = {
    // Configure with negative safetyMargin - biased towards secondary role
    TEST_SET_CONFIG("secondaryRole.defaultStrategy advanced"),
    TEST_SET_CONFIG("secondaryRole.advanced.timeout 350"),
    TEST_SET_CONFIG("secondaryRole.advanced.timeoutAction secondary"),
    TEST_SET_CONFIG("secondaryRole.advanced.safetyMargin -50"),
    TEST_SET_CONFIG("secondaryRole.advanced.triggeringEvent release"),
    TEST_DELAY__(50),
    TEST_SET_SECONDARY_ROLE("u", HID_KEYBOARD_SC_U, SecondaryRole_LeftShift),
    TEST_DELAY__(50),
    TEST_SET_ACTION("i", "i"),
    TEST_PRESS______("u"),
    TEST_DELAY__(20),
    TEST_PRESS______("i"),
    TEST_DELAY__(60),
    TEST_RELEASE__U("u"),
    TEST_DELAY__(20),
    TEST_RELEASE__U("i"),
    TEST_DELAY__(50),
    TEST_EXPECT__________("LS"),
    TEST_EXPECT__________("LS-i"),
    TEST_EXPECT__________("i"),
    TEST_EXPECT__________(""),
    TEST_END()
};

// Secondary role test: Timeout triggers primary after multitap
// Key u has primary=u, secondary=LS
static const test_action_t test_secondary_role_multitap_to_primary[] = {
    // Configure with negative safetyMargin - biased towards secondary role
    TEST_SET_CONFIG("secondaryRole.defaultStrategy advanced"),
    TEST_SET_CONFIG("secondaryRole.advanced.timeout 100"),
    TEST_SET_CONFIG("secondaryRole.advanced.timeoutAction secondary"),
    TEST_SET_CONFIG("secondaryRole.advanced.doubletapToPrimary 1"),
    TEST_SET_CONFIG("doubletapTimeout 300"),
    TEST_DELAY__(50),
    TEST_SET_SECONDARY_ROLE("u", HID_KEYBOARD_SC_U, SecondaryRole_LeftShift),

    // First a doubletap
    TEST_PRESS______("u"),
    TEST_DELAY__(50),
    TEST_RELEASE__U("u"),
    TEST_DELAY__(50),
    TEST_EXPECT__________("u"),
    TEST_EXPECT__________(""),
    TEST_PRESS______("u"),
    TEST_DELAY__(50),
    TEST_EXPECT__________("u"),
    TEST_RELEASE__U("u"),
    TEST_DELAY__(100),
    TEST_EXPECT__________(""),

    // Now a tripletap
    TEST_PRESS______("u"),
    TEST_DELAY__(50),
    TEST_RELEASE__U("u"),
    TEST_DELAY__(50),
    TEST_EXPECT__________("u"),
    TEST_EXPECT__________(""),
    TEST_PRESS______("u"),
    TEST_DELAY__(50),
    TEST_RELEASE__U("u"),
    TEST_DELAY__(50),
    TEST_EXPECT__________("u"),
    TEST_EXPECT__________(""),
    TEST_PRESS______("u"),
    TEST_DELAY__(50),
    TEST_EXPECT__________("u"),
    TEST_RELEASE__U("u"),
    TEST_DELAY__(50),
    TEST_EXPECT__________(""),

    TEST_END()
};



// require-prior-idle: u pressed 60ms after i (mid streak) is primary at once,
// even though it's still held when i is released.
static const test_action_t test_secondary_role_prior_idle_streak[] = {
    TEST_SET_CONFIG("secondaryRole.defaultStrategy advanced"),
    TEST_SET_CONFIG("secondaryRole.advanced.timeout 350"),
    TEST_SET_CONFIG("secondaryRole.advanced.timeoutAction secondary"),
    TEST_SET_CONFIG("secondaryRole.advanced.safetyMargin 0"),
    TEST_SET_CONFIG("secondaryRole.advanced.triggeringEvent release"),
    TEST_SET_CONFIG("secondaryRole.advanced.requirePriorIdle 150"),
    TEST_SET_SECONDARY_ROLE("u", HID_KEYBOARD_SC_U, SecondaryRole_LeftShift),
    TEST_SET_ACTION("i", "i"),
    TEST_DELAY__(300),
    TEST_PRESS______("i"),
    TEST_DELAY__(60),
    TEST_PRESS______("u"),
    TEST_DELAY__(60),
    TEST_RELEASE__U("i"),
    TEST_DELAY__(60),
    TEST_RELEASE__U("u"),
    TEST_DELAY__(60),
    TEST_EXPECT__________("i"),
    TEST_EXPECT__________("i u"),
    TEST_EXPECT__________("u"),
    TEST_EXPECT__________(""),
    TEST_END()
};

// require-prior-idle: after a pause, u goes through the normal resolver and
// becomes LS when o is tapped inside its hold.
static const test_action_t test_secondary_role_prior_idle_after_pause[] = {
    TEST_SET_CONFIG("secondaryRole.defaultStrategy advanced"),
    TEST_SET_CONFIG("secondaryRole.advanced.timeout 350"),
    TEST_SET_CONFIG("secondaryRole.advanced.timeoutAction secondary"),
    TEST_SET_CONFIG("secondaryRole.advanced.safetyMargin 0"),
    TEST_SET_CONFIG("secondaryRole.advanced.triggeringEvent release"),
    TEST_SET_CONFIG("secondaryRole.advanced.requirePriorIdle 150"),
    TEST_SET_SECONDARY_ROLE("u", HID_KEYBOARD_SC_U, SecondaryRole_LeftShift),
    TEST_SET_ACTION("i", "i"),
    TEST_SET_ACTION("o", "o"),
    TEST_PRESS______("i"),
    TEST_DELAY__(60),
    TEST_RELEASE__U("i"),
    TEST_DELAY__(300),
    TEST_PRESS______("u"),
    TEST_DELAY__(60),
    TEST_PRESS______("o"),
    TEST_DELAY__(60),
    TEST_RELEASE__U("o"),
    TEST_DELAY__(60),
    TEST_RELEASE__U("u"),
    TEST_DELAY__(60),
    TEST_EXPECT__________("i"),
    TEST_EXPECT__________(""),
    TEST_EXPECT__________("LS"),
    TEST_EXPECT__________("LS-o"),
    TEST_EXPECT__________("LS"),
    TEST_EXPECT__________(""),
    TEST_END()
};

// require-prior-idle: j pressed 60ms after u doesn't count as a streak once u
// has become LS, so u+j+o still gives LS+LC+o (a two-modifier home row chord).
static const test_action_t test_secondary_role_prior_idle_mod_chord[] = {
    TEST_SET_CONFIG("secondaryRole.defaultStrategy advanced"),
    TEST_SET_CONFIG("secondaryRole.advanced.timeout 350"),
    TEST_SET_CONFIG("secondaryRole.advanced.timeoutAction secondary"),
    TEST_SET_CONFIG("secondaryRole.advanced.safetyMargin 0"),
    TEST_SET_CONFIG("secondaryRole.advanced.triggeringEvent release"),
    TEST_SET_CONFIG("secondaryRole.advanced.requirePriorIdle 150"),
    TEST_SET_SECONDARY_ROLE("u", HID_KEYBOARD_SC_U, SecondaryRole_LeftShift),
    TEST_SET_SECONDARY_ROLE("j", HID_KEYBOARD_SC_J, SecondaryRole_LeftCtrl),
    TEST_SET_ACTION("o", "o"),
    TEST_DELAY__(300),
    TEST_PRESS______("u"),
    TEST_DELAY__(60),
    TEST_PRESS______("j"),
    TEST_DELAY__(60),
    TEST_PRESS______("o"),
    TEST_DELAY__(60),
    TEST_RELEASE__U("o"),
    TEST_DELAY__(60),
    TEST_RELEASE__U("j"),
    TEST_DELAY__(60),
    TEST_RELEASE__U("u"),
    TEST_DELAY__(60),
    TEST_EXPECT___________MAYBE("LS"),
    TEST_EXPECT__________("LSLC"),
    TEST_EXPECT__________("LSLC-o"),
    TEST_EXPECT__________("LSLC"),
    TEST_EXPECT__________("LS"),
    TEST_EXPECT__________(""),
    TEST_END()
};

static const test_t secondary_role_tests[] = {
    { .name = "positive_safety_margin", .actions = test_secondary_role_positive_safety },
    { .name = "negative_safety_margin", .actions = test_secondary_role_negative_safety },
    { .name = "test_secondary_role_multitap_to_primary", .actions = test_secondary_role_multitap_to_primary },
    { .name = "prior_idle_streak", .actions = test_secondary_role_prior_idle_streak },
    { .name = "prior_idle_after_pause", .actions = test_secondary_role_prior_idle_after_pause },
    { .name = "prior_idle_mod_chord", .actions = test_secondary_role_prior_idle_mod_chord },
};

const test_module_t TestModule_SecondaryRoles = {
    .name = "SecondaryRoles",
    .tests = secondary_role_tests,
    .testCount = sizeof(secondary_role_tests) / sizeof(secondary_role_tests[0])
};
