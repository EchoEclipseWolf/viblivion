#pragma once

namespace port {
// The XInput-style list includes only game controllers. Gameplay uses the
// full joystick list, which can contain other devices before the active pad.
// Returns the open joystick count when there is no matching slot.
unsigned InputXPadJoystick(unsigned pad);
}
