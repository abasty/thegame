-- Key bindings configuration for The Game.
-- Controls organized by section (level or entity).
-- Each section maps a key event (key name + pressed state) to a semantic action string.
--
--   key     : name of the key (from Irrlicht's EKEY_CODE enum, e.g. "KEY_UP")
--   pressed : true = key pressed down, false = key released
--   action  : semantic action string dispatched as a user event to handlers

controls_sections = {
    -- Global (always active)
    global = {
        { key = "KEY_ESCAPE",  pressed = true,  action = "quit"  },
    },

    -- Intro level menu
    intro = {
        { key = "KEY_P",       pressed = true,  action = "menu-start-barrel"  },
        { key = "KEY_F",       pressed = true,  action = "menu-fullscreen"     },
    },

    -- Level controls (Barrel and Simple levels)
    level = {
        { key = "KEY_P",       pressed = true,  action = "pause-toggle"  },
    },

    -- Spacecraft (player ship)
    spacecraft = {
        -- Reactor throttle
        { key = "KEY_Z",       pressed = true,  action = "speed-up"        },
        { key = "KEY_Z",       pressed = false, action = "speed-stop"      },
        { key = "KEY_S",       pressed = true,  action = "speed-down"      },
        { key = "KEY_S",       pressed = false, action = "speed-stop"      },
        -- Roll (forward axis)
        { key = "KEY_A",       pressed = true,  action = "roll-left-start"   },
        { key = "KEY_A",       pressed = false, action = "roll-left-stop"    },
        { key = "KEY_E",       pressed = true,  action = "roll-right-start"  },
        { key = "KEY_E",       pressed = false, action = "roll-right-stop"   },
        -- Weapon
        { key = "KEY_SPACE",   pressed = true,  action = "weapon-fire"     },
        { key = "KEY_SPACE",   pressed = false, action = "weapon-stop"     },
        { key = "KEY_LBUTTON", pressed = true,  action = "weapon-fire"     },
        { key = "KEY_LBUTTON", pressed = false, action = "weapon-stop"     },
        -- Target lock
        { key = "KEY_RBUTTON", pressed = true,  action = "target-lock"     },
        -- Camera
        { key = "KEY_KEY_C",   pressed = false, action = "cockpit-toggle"  },
    },
}
