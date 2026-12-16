#pragma once

namespace Core {

enum class Mods
{
    None                            = 0,

    Shift                           = GLFW_MOD_SHIFT,
    Control                         = GLFW_MOD_CONTROL,
    Alt                             = GLFW_MOD_ALT,
    Super                           = GLFW_MOD_SUPER,               // Phím hệ thống window ⊞

    CapsLock                        = GLFW_MOD_CAPS_LOCK,
    NumLock                         = GLFW_MOD_NUM_LOCK,

    ShiftControl                    = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL,
    ShiftAlt                        = GLFW_MOD_SHIFT | GLFW_MOD_ALT,
    ShiftSuper                      = GLFW_MOD_SHIFT | GLFW_MOD_SUPER,
    ShiftCapsLock                   = GLFW_MOD_SHIFT | GLFW_MOD_CAPS_LOCK,
    ShiftNumLock                    = GLFW_MOD_SHIFT | GLFW_MOD_NUM_LOCK,

    ControlAlt                      = GLFW_MOD_CONTROL | GLFW_MOD_ALT,
    ControlSuper                    = GLFW_MOD_CONTROL | GLFW_MOD_SUPER,
    ControlCapsLock                 = GLFW_MOD_CONTROL | GLFW_MOD_CAPS_LOCK,
    ControlNumLock                  = GLFW_MOD_CONTROL | GLFW_MOD_NUM_LOCK,

    AltSuper                        = GLFW_MOD_ALT | GLFW_MOD_SUPER,
    AltCapsLock                     = GLFW_MOD_ALT | GLFW_MOD_CAPS_LOCK,
    AltNumLock                      = GLFW_MOD_ALT | GLFW_MOD_NUM_LOCK,

    SuperCapsLock                   = GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK,
    SuperNumLock                    = GLFW_MOD_SUPER | GLFW_MOD_NUM_LOCK,

    CapsLockNumLock                 = GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    ShiftControlAlt                 = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_ALT,
    ShiftControlSuper               = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_SUPER,
    ShiftControlCapsLock            = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_CAPS_LOCK,
    ShiftControlNumLock             = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_NUM_LOCK,

    ShiftAltSuper                   = GLFW_MOD_SHIFT | GLFW_MOD_ALT | GLFW_MOD_SUPER,
    ShiftAltCapsLock                = GLFW_MOD_SHIFT | GLFW_MOD_ALT | GLFW_MOD_CAPS_LOCK,
    ShiftAltNumLock                 = GLFW_MOD_SHIFT | GLFW_MOD_ALT | GLFW_MOD_NUM_LOCK,

    ShiftSuperCapsLock              = GLFW_MOD_SHIFT | GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK,
    ShiftSuperNumLock               = GLFW_MOD_SHIFT | GLFW_MOD_SUPER | GLFW_MOD_NUM_LOCK,

    ShiftCapsLockNumLock            = GLFW_MOD_SHIFT | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    ControlAltSuper                 = GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_SUPER,
    ControlAltCapsLock              = GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_CAPS_LOCK,
    ControlAltNumLock               = GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_NUM_LOCK,

    ControlSuperCapsLock            = GLFW_MOD_CONTROL | GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK,
    ControlSuperNumLock             = GLFW_MOD_CONTROL | GLFW_MOD_SUPER | GLFW_MOD_NUM_LOCK,

    ControlCapsLockNumLock          = GLFW_MOD_CONTROL | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    AltSuperCapsLock                = GLFW_MOD_ALT | GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK,
    AltSuperNumLock                 = GLFW_MOD_ALT | GLFW_MOD_SUPER | GLFW_MOD_NUM_LOCK,

    AltCapsLockNumLock              = GLFW_MOD_ALT | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    SuperCapsLockNumLock            = GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    ShiftControlAltSuper            = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_SUPER,
    ShiftControlAltCapsLock         = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_CAPS_LOCK,
    ShiftControlAltNumLock          = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_NUM_LOCK,

    ShiftControlSuperCapsLock       = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK,
    ShiftControlSuperNumLock        = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_SUPER | GLFW_MOD_NUM_LOCK,

    ShiftControlCapsLockNumLock     = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    ShiftAltSuperCapsLock           = GLFW_MOD_SHIFT | GLFW_MOD_ALT | GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK,
    ShiftAltSuperNumLock            = GLFW_MOD_SHIFT | GLFW_MOD_ALT | GLFW_MOD_SUPER | GLFW_MOD_NUM_LOCK,

    ShiftAltCapsLockNumLock         = GLFW_MOD_SHIFT | GLFW_MOD_ALT | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    ShiftSuperCapsLockNumLock       = GLFW_MOD_SHIFT | GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    ControlAltSuperCapsLock         = GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK,
    ControlAltSuperNumLock          = GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_SUPER | GLFW_MOD_NUM_LOCK,

    ControlAltCapsLockNumLock       = GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    ControlSuperCapsLockNumLock     = GLFW_MOD_CONTROL | GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    AltSuperCapsLockNumLock         = GLFW_MOD_ALT | GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    ShiftControlAltSuperCapsLock    = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK,
    ShiftControlAltSuperNumLock     = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_SUPER | GLFW_MOD_NUM_LOCK,

    ShiftControlAltCapsLockNumLock  = GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    ShiftControlSuperCapsLockNumLock= GLFW_MOD_SHIFT | GLFW_MOD_CONTROL | GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    ShiftAltSuperCapsLockNumLock    = GLFW_MOD_SHIFT | GLFW_MOD_ALT | GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    ControlAltSuperCapsLockNumLock  = GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_SUPER | GLFW_MOD_CAPS_LOCK | GLFW_MOD_NUM_LOCK,

    All                             = GLFW_MOD_SHIFT
                                    | GLFW_MOD_CONTROL
                                    | GLFW_MOD_ALT
                                    | GLFW_MOD_SUPER
                                    | GLFW_MOD_CAPS_LOCK
                                    | GLFW_MOD_NUM_LOCK
};

inline std::ostream& operator<<(std::ostream& os, Mods code)
{
    return os << static_cast<int>(code);
}

} // namespace 
