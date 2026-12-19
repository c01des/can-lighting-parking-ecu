// Runs two demo scenarios on the ORIGINAL firmware and saves the results.
//
//   simulate lighting  -> results/lighting_trace.csv, results/lighting_serial.txt
//   simulate parking   -> results/parking_sweep.csv
//
// Usage: simulate <lighting|parking> [output folder, default "results"]
#include "nodes.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <string>

static std::string hex_frame(const CanFrame& f) {
    char buf[64];
    std::snprintf(buf, sizeof buf, "ID=0x%03lX DLC=%d DATA=", f.id, f.len);
    std::string s = buf;
    for (int i = 0; i < f.len; i++) {
        std::snprintf(buf, sizeof buf, "%02X%s", f.data[i], i + 1 < f.len ? " " : "");
        s += buf;
    }
    return s;
}

// Lighting: send 3006 (right), 3007 (left), 3008 (hazard) one after the other.
static int run_lighting(const std::string& out_dir) {
    Node sender, receiver;
    sender.name = SKETCH_SEND_LIGHTING.name;
    receiver.name = SKETCH_RECEIVER_LIGHTING.name;
    reset_bus();
    reset_sketch_state();
    g_bus = {&sender, &receiver};
    run_setup(sender, SKETCH_SEND_LIGHTING);
    run_setup(receiver, SKETCH_RECEIVER_LIGHTING);

    std::ofstream serial(out_dir + "/lighting_serial.txt");
    const char* commands[] = {"3006", "3007", "3008"};
    for (const char* cmd : commands) {
        sender.serial_in += std::string(cmd) + "\n";
        run_loop(sender, SKETCH_SEND_LIGHTING);
        serial << "> PC sends \"" << cmd << "\" to " << sender.name << "\n";
        serial << "  CAN frame: " << hex_frame(g_bus_log.back()) << "\n";
        run_loop(receiver, SKETCH_RECEIVER_LIGHTING);
    }
    serial << "\n--- Serial output of " << sender.name << " ---\n" << sender.serial_out;
    serial << "\n--- Serial output of " << receiver.name << " ---\n" << receiver.serial_out;

    std::ofstream csv(out_dir + "/lighting_trace.csv");
    csv << "t_ms,pin,level\n";
    for (const PinEvent& e : receiver.pin_log) csv << e.t_ms << "," << e.pin << "," << e.level << "\n";

    std::printf("lighting: %zu frames, %zu pin changes, receiver clock %lu ms\n",
                g_bus_log.size(), receiver.pin_log.size(), receiver.millis());
    return 0;
}

// Read the number printed after "Capteur AVANT: " in the receiver output.
static long read_front_distance(const std::string& text) {
    const char* key = "Capteur AVANT: ";
    size_t pos = text.rfind(key);
    if (pos == std::string::npos) return -1;
    return std::atol(text.c_str() + pos + std::strlen(key));
}

// Parking: move a front obstacle from 5 to 40 cm, with the default
// threshold (20 cm) and after sending "0030" (30 cm).
static int run_parking(const std::string& out_dir) {
    std::ofstream csv(out_dir + "/parking_sweep.csv");
    csv << "threshold_cm,true_cm,measured_cm,front_led\n";

    const char* setups[] = {"", "0030"};  // "" keeps the default threshold
    for (const char* threshold_cmd : setups) {
        Node sender, receiver;
        sender.name = SKETCH_SEND_PARKING.name;
        receiver.name = SKETCH_RECEIVER_PARKING.name;
        reset_bus();
        reset_sketch_state();
        g_bus = {&sender, &receiver};
        run_setup(sender, SKETCH_SEND_PARKING);
        run_setup(receiver, SKETCH_RECEIVER_PARKING);
        receiver.echo_cm[5] = -1;  // no rear obstacle

        int threshold = 20;
        if (threshold_cmd[0] != '\0') {
            sender.serial_in += std::string(threshold_cmd) + "\n";
            run_loop(sender, SKETCH_SEND_PARKING);
            run_loop(receiver, SKETCH_RECEIVER_PARKING);
            threshold = std::atoi(threshold_cmd);
        }
        for (int i = 0; i <= 70; i++) {
            double d = 5.0 + 0.5 * i;
            receiver.echo_cm[3] = d;
            receiver.serial_out.clear();
            run_loop(receiver, SKETCH_RECEIVER_PARKING);
            csv << threshold << "," << d << "," << read_front_distance(receiver.serial_out) << ","
                << receiver.pin_level[8] << "\n";
        }
    }
    std::printf("parking: sweep 5 to 40 cm saved for thresholds 20 and 30 cm\n");
    return 0;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::printf("usage: %s <lighting|parking> [output folder]\n", argv[0]);
        return 2;
    }
    std::string out_dir = argc > 2 ? argv[2] : "results";
    if (std::strcmp(argv[1], "lighting") == 0) return run_lighting(out_dir);
    if (std::strcmp(argv[1], "parking") == 0) return run_parking(out_dir);
    std::printf("unknown scenario: %s\n", argv[1]);
    return 2;
}
