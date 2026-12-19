// Access to the four original sketches as simulated nodes.
#ifndef NODES_H
#define NODES_H

#include "arduino_mock/Arduino.h"
#include "arduino_mock/mcp_can.h"

struct Sketch {
    const char* name;
    void (*setup)();
    void (*loop)();
};

extern const Sketch SKETCH_SEND_LIGHTING;
extern const Sketch SKETCH_RECEIVER_LIGHTING;
extern const Sketch SKETCH_SEND_PARKING;
extern const Sketch SKETCH_RECEIVER_PARKING;

// Run the sketch code on one node (sets it as the current node first).
void run_setup(Node& node, const Sketch& sketch);
void run_loop(Node& node, const Sketch& sketch);

// Empty the bus: no nodes, no logged frames.
void reset_bus();

// Restore the initial values of the sketch globals (power-up state).
void reset_sketch_state();

#endif
