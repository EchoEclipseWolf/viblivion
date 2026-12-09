#pragma once

namespace port {
    // The XInput-style list includes only game controllers. Gameplay uses the
    // full joystick list, which can contain other devices before the active pad.
    unsigned InputXPadJoystick(unsigned pad);
}
