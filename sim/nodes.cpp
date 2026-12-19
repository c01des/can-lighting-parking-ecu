// Compiles the four ORIGINAL sketches from firmware/ without any change.
//
// Each sketch defines setup() and loop(). To put four sketches in one
// program, each one is included inside its own C++ namespace. The mock
// headers are included first, so the #include lines inside the sketches
// do nothing (include guards) and the sketches use the shared mocks.
#include "arduino_mock/Arduino.h"
#include "arduino_mock/SPI.h"
#include "arduino_mock/mcp_can.h"
#include "nodes.h"

namespace send_lighting {
#include "../firmware/Send-Lighting/Send-Lighting.ino"
}
namespace receiver_lighting {
#include "../firmware/Receiver-Lighting/Receiver-Lighting.ino"
}
namespace send_parking {
#include "../firmware/Send-Stationnement/Send-Stationnement.ino"
}
namespace receiver_parking {
#include "../firmware/Receiver-Stationnement/Receiver-Stationnement.ino"
}

const Sketch SKETCH_SEND_LIGHTING = {"Send-Lighting", send_lighting::setup, send_lighting::loop};
const Sketch SKETCH_RECEIVER_LIGHTING = {"Receiver-Lighting", receiver_lighting::setup, receiver_lighting::loop};
const Sketch SKETCH_SEND_PARKING = {"Send-Stationnement", send_parking::setup, send_parking::loop};
const Sketch SKETCH_RECEIVER_PARKING = {"Receiver-Stationnement", receiver_parking::setup, receiver_parking::loop};

void run_setup(Node& node, const Sketch& sketch) {
    g_node = &node;
    sketch.setup();
}

void run_loop(Node& node, const Sketch& sketch) {
    g_node = &node;
    sketch.loop();
}

void reset_bus() {
    g_bus.clear();
    g_bus_log.clear();
}

void reset_sketch_state() {
    // On a real board these globals get their initial values at power-up.
    // In one PC process they keep their values, so tests reset them here.
    // The values are copied from Receiver-Stationnement.ino.
    receiver_parking::distanceMinimale = 20;
    receiver_parking::capteurAvantActif = true;
    receiver_parking::capteurArriereActif = true;
}
