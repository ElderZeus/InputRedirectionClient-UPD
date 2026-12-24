#pragma once

// Builds a 20-byte input state packet from the current global state and sends
// it to the 3DS over UDP (port 4950). Does nothing when the target address is
// unset or invalid.
void sendFrame();