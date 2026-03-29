-- Key bindings configuration for The Game.
-- Each entry maps a key event (key name + pressed state) to a semantic action string.
--
--   key     : name of the key (from Irrlicht's EKEY_CODE enum, e.g. "KEY_UP")
--   pressed : true = key pressed down, false = key released
--   action  : semantic action string dispatched as a user event to handlers
--
-- Supported key names follow the EKEY_CODE enum convention:
--   letters     : KEY_KEY_A .. KEY_KEY_Z
--   digits      : KEY_KEY_0 .. KEY_KEY_9
--   arrows      : KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT
--   modifiers   : KEY_LCONTROL, KEY_RCONTROL, KEY_LSHIFT, KEY_RSHIFT, KEY_LMENU, KEY_RMENU
--   special     : KEY_SPACE, KEY_ESCAPE, KEY_RETURN, KEY_TAB, KEY_BACK
--   navigations : KEY_HOME, KEY_END, KEY_PRIOR, KEY_NEXT, KEY_INSERT, KEY_DELETE
--   function    : KEY_F1 .. KEY_F24
--   numpad      : KEY_NUMPAD0 .. KEY_NUMPAD9

controls = {
    -- Game flow  (ESC quitte quel que soit l'état)
    { key = "KEY_ESCAPE",  pressed = true,  action = "game-quit"      },
    -- Pause / reprise  (aussi : démarrer une partie depuis l'intro avec P)
    { key = "KEY_P",       pressed = true,  action = "game-pause"     },
    -- Réacteur  (pendant l'intro, KEY_S sert à lancer le mode Simple)
    { key = "KEY_Z",       pressed = true,  action = "speed-up"       },
    { key = "KEY_Z",       pressed = false, action = "speed-stop"     },
    { key = "KEY_S",       pressed = true,  action = "speed-down"     },
    { key = "KEY_S",       pressed = false, action = "speed-stop"     },
    -- Roulis (axe avant du vaisseau)
    { key = "KEY_A",       pressed = true,  action = "roll-left-start"  },
    { key = "KEY_A",       pressed = false, action = "roll-left-stop"   },
    { key = "KEY_E",       pressed = true,  action = "roll-right-start" },
    { key = "KEY_E",       pressed = false, action = "roll-right-stop"  },
    -- Armement
    { key = "KEY_SPACE",   pressed = true,  action = "weapon-fire"    },
    { key = "KEY_SPACE",   pressed = false, action = "weapon-stop"    },
    { key = "KEY_LBUTTON", pressed = true,  action = "weapon-fire"    },
    { key = "KEY_LBUTTON", pressed = false, action = "weapon-stop"    },
    -- Verrouillage cible
    { key = "KEY_RBUTTON", pressed = true,  action = "target-lock"    },
    -- Caméra
    { key = "KEY_KEY_C",   pressed = false, action = "cockpit-toggle" },
}
