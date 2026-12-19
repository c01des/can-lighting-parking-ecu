// Minimal MCP2515 driver mock with the same API as the "mcp_can" library
// (Cory Fowler) used by the original sketches.
//
// sendMsgBuf() puts the frame in the receive buffer of every other node:
// a CAN bus is a broadcast medium and the sketches use MCP_ANY (no filter).
#ifndef MCP_CAN_MOCK_H
#define MCP_CAN_MOCK_H

#include "Arduino.h"

const byte CAN_OK = 0;
const byte CAN_FAILINIT = 1;
const byte CAN_NOMSG = 4;

const byte MCP_ANY = 0;
const byte CAN_500KBPS = 15;
const byte MCP_16MHZ = 1;
const byte MCP_NORMAL = 0;

class MCP_CAN {
public:
    explicit MCP_CAN(int cs_pin) : cs_pin_(cs_pin) {}

    // Binds this driver to the node that is running setup().
    byte begin(byte id_mode, byte speed, byte clock);
    void setMode(byte mode) { (void)mode; }
    byte sendMsgBuf(unsigned long id, byte ext, byte len, byte* buf);
    // Like the real library: returns CAN_NOMSG and leaves buf untouched
    // when the receive buffer is empty.
    byte readMsgBuf(unsigned long* id, byte* len, byte* buf);

private:
    int cs_pin_;
    Node* node_ = nullptr;
};

// Every frame sent on the bus, in order (for logs and tests).
extern std::vector<CanFrame> g_bus_log;

#endif
