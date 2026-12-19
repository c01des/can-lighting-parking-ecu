// Tests for the ORIGINAL firmware, run on a PC with the mock layer.
//
// Each test builds a small CAN network, sends a command through the Serial
// port of a sender (like the MATLAB GUI does), and checks the frames on the
// bus and the pins of the receiver.
#include "../sim/nodes.h"

#include <cstdio>
#include <cstring>
#include <string>

static int g_failures = 0;
static int g_checks = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        g_checks++;                                                        \
        if (!(cond)) {                                                     \
            g_failures++;                                                  \
            std::printf("    FAIL line %d: %s\n", __LINE__, #cond);        \
        }                                                                  \
    } while (0)

static bool contains(const std::string& text, const std::string& part) {
    return text.find(part) != std::string::npos;
}

// Count LOW->HIGH transitions of one pin.
static int rising_edges(const Node& n, int pin) {
    int count = 0;
    for (const PinEvent& e : n.pin_log)
        if (e.pin == pin && e.level == HIGH) count++;
    return count;
}

// A fresh network: one sender and one receiver on the bus.
struct Network {
    Node sender, receiver;
    const Sketch& tx;
    const Sketch& rx;

    Network(const Sketch& tx_sketch, const Sketch& rx_sketch) : tx(tx_sketch), rx(rx_sketch) {
        reset_bus();
        reset_sketch_state();
        sender.name = tx.name;
        receiver.name = rx.name;
        g_bus.push_back(&sender);
        g_bus.push_back(&receiver);
        run_setup(sender, tx);
        run_setup(receiver, rx);
        receiver.pin_log.clear();
        receiver.serial_out.clear();
    }

    // Type a command in the PC serial monitor, then let both boards run once.
    void send(const std::string& command) {
        sender.serial_in += command + "\n";
        run_loop(sender, tx);
        run_loop(receiver, rx);
    }
};

// ---------------------------------------------------------------- sender
static void test_sender_builds_frame() {
    Network net(SKETCH_SEND_LIGHTING, SKETCH_RECEIVER_LIGHTING);
    net.sender.serial_in = "3006\n";
    run_loop(net.sender, SKETCH_SEND_LIGHTING);

    CHECK(g_bus_log.size() == 1);
    const CanFrame& f = g_bus_log[0];
    CHECK(f.id == 0x100);
    CHECK(f.len == 8);
    // The 4 command characters are sent as ASCII, the other bytes are 0.
    const byte expected[8] = {'3', '0', '0', '6', 0, 0, 0, 0};
    CHECK(std::memcmp(f.data, expected, 8) == 0);
    CHECK(contains(net.sender.serial_out, "Commande envoyée : 3006"));
}

static void test_sender_rejects_bad_input() {
    Network net(SKETCH_SEND_LIGHTING, SKETCH_RECEIVER_LIGHTING);
    const char* bad[] = {"abcd", "123", "12345", "0000"};
    for (const char* cmd : bad) {
        net.sender.serial_in = std::string(cmd) + "\n";
        run_loop(net.sender, SKETCH_SEND_LIGHTING);
    }
    CHECK(g_bus_log.empty());
    CHECK(contains(net.sender.serial_out, "Commande non valide !"));
}

// ---------------------------------------------------------------- lighting
static void test_lighting_single_led() {
    Network net(SKETCH_SEND_LIGHTING, SKETCH_RECEIVER_LIGHTING);
    net.send("3002");  // front left
    CHECK(net.receiver.pin_level[3] == HIGH);
    net.send("3003");  // rear right
    CHECK(net.receiver.pin_level[4] == HIGH);
    net.send("3000");  // all off
    CHECK(net.receiver.pin_level[3] == LOW);
    CHECK(net.receiver.pin_level[4] == LOW);
    CHECK(contains(net.receiver.serial_out, "Tous les voyants sont éteints"));
}

static void test_lighting_right_blinker() {
    Network net(SKETCH_SEND_LIGHTING, SKETCH_RECEIVER_LIGHTING);
    net.send("3006");
    // Front right (D2) and rear right (D4) blink 5 times, 500 ms on / 500 ms off.
    CHECK(rising_edges(net.receiver, 2) == 5);
    CHECK(rising_edges(net.receiver, 4) == 5);
    CHECK(rising_edges(net.receiver, 3) == 0);
    CHECK(net.receiver.millis() == 5000);
    CHECK(net.receiver.pin_level[2] == LOW);  // ends off
}

static void test_lighting_left_blinker_and_hazard() {
    Network net(SKETCH_SEND_LIGHTING, SKETCH_RECEIVER_LIGHTING);
    net.send("3007");
    CHECK(rising_edges(net.receiver, 3) == 5);  // front left
    CHECK(rising_edges(net.receiver, 5) == 5);  // rear left
    net.send("3008");
    CHECK(rising_edges(net.receiver, 6) == 5);  // right indicator lamp
    CHECK(rising_edges(net.receiver, 7) == 5);  // left indicator lamp
}

static void test_lighting_unknown_command() {
    Network net(SKETCH_SEND_LIGHTING, SKETCH_RECEIVER_LIGHTING);
    net.send("3099");
    CHECK(contains(net.receiver.serial_out, "Commande non reconnue."));
    CHECK(net.receiver.pin_log.empty());
}

// Known issue (see REVIEW.md): D2 is both the MCP2515 INT input and the
// front right LED output. Once 3001 turns D2 HIGH, digitalRead(2) reads the
// LED, not the interrupt line, so the receiver stops reading CAN frames.
static void test_known_issue_pin2_conflict() {
    Network net(SKETCH_SEND_LIGHTING, SKETCH_RECEIVER_LIGHTING);
    net.send("3001");
    CHECK(net.receiver.pin_level[2] == HIGH);
    net.send("3000");                    // should switch everything off...
    CHECK(net.receiver.can_rx.size() == 1);  // ...but the frame is never read
    CHECK(net.receiver.pin_level[2] == HIGH);
}

// ---------------------------------------------------------------- parking
// Receiver-Stationnement: front sensor trig D7 / echo D3 / LED D8,
// rear sensor trig D4 / echo D5 / LED D6, default threshold 20 cm.
static void test_parking_default_threshold() {
    Network net(SKETCH_SEND_PARKING, SKETCH_RECEIVER_PARKING);
    // 17 cm gives an echo of exactly 1000 us, so the printed value is exact.
    net.receiver.echo_cm[3] = 17.0;  // front obstacle at 17 cm
    net.receiver.echo_cm[5] = 25.0;  // rear obstacle at 25 cm
    run_loop(net.receiver, SKETCH_RECEIVER_PARKING);
    CHECK(net.receiver.pin_level[8] == HIGH);  // 17 <= 20 -> front LED on
    CHECK(net.receiver.pin_level[6] == LOW);   // 25 > 20  -> rear LED off
    CHECK(contains(net.receiver.serial_out, "Capteur AVANT: 17 cm"));
    CHECK(contains(net.receiver.serial_out, "Seuil: 20 cm"));
}

static void test_parking_no_echo() {
    Network net(SKETCH_SEND_PARKING, SKETCH_RECEIVER_PARKING);
    net.receiver.echo_cm[3] = -1;  // nothing in front: pulseIn times out
    net.receiver.echo_cm[5] = -1;
    run_loop(net.receiver, SKETCH_RECEIVER_PARKING);
    CHECK(contains(net.receiver.serial_out, "Capteur AVANT: 999 cm"));
    CHECK(net.receiver.pin_level[8] == LOW);
}

static void test_parking_sensor_selection() {
    Network net(SKETCH_SEND_PARKING, SKETCH_RECEIVER_PARKING);
    net.receiver.echo_cm[3] = 5.0;
    net.receiver.echo_cm[5] = 5.0;

    net.send("3011");  // front only
    CHECK(net.receiver.pin_level[8] == HIGH);
    CHECK(net.receiver.pin_level[6] == LOW);

    net.send("3012");  // rear only
    CHECK(net.receiver.pin_level[8] == LOW);
    CHECK(net.receiver.pin_level[6] == HIGH);

    net.send("3013");  // both
    CHECK(net.receiver.pin_level[8] == HIGH);
    CHECK(net.receiver.pin_level[6] == HIGH);

    net.send("3010");  // none
    CHECK(net.receiver.pin_level[8] == LOW);
    CHECK(net.receiver.pin_level[6] == LOW);
}

static void test_parking_change_threshold() {
    Network net(SKETCH_SEND_PARKING, SKETCH_RECEIVER_PARKING);
    net.receiver.echo_cm[3] = 25.0;
    net.receiver.echo_cm[5] = -1;
    // Any value from 10 to 100 sets the threshold. The sender needs 4
    // characters, so 30 cm is typed as "0030".
    net.send("0030");
    CHECK(contains(net.receiver.serial_out, "Distance minimale modifiée à 30 cm."));
    CHECK(net.receiver.pin_level[8] == HIGH);  // 25 <= 30
}

static void test_parking_ignores_other_ids() {
    Network net(SKETCH_SEND_PARKING, SKETCH_RECEIVER_PARKING);
    byte data[8] = {'3', '0', '1', '0', 0, 0, 0, 0};
    net.receiver.can_rx.push_back({0x200, 8, {0}});
    std::memcpy(net.receiver.can_rx.back().data, data, 8);
    run_loop(net.receiver, SKETCH_RECEIVER_PARKING);
    CHECK(!contains(net.receiver.serial_out, "Commande 3010"));
}

// ---------------------------------------------------------------- runner
int main() {
    struct Test { const char* name; void (*fn)(); };
    const Test tests[] = {
        {"sender builds an 8-byte frame with ID 0x100", test_sender_builds_frame},
        {"sender rejects invalid input", test_sender_rejects_bad_input},
        {"lighting: single LEDs and all off", test_lighting_single_led},
        {"lighting: right blinker 3006", test_lighting_right_blinker},
        {"lighting: left blinker 3007 and hazard 3008", test_lighting_left_blinker_and_hazard},
        {"lighting: unknown command", test_lighting_unknown_command},
        {"lighting: known issue, D2 conflict after 3001", test_known_issue_pin2_conflict},
        {"parking: default threshold 20 cm", test_parking_default_threshold},
        {"parking: no echo gives 999 cm", test_parking_no_echo},
        {"parking: sensor selection 3010 to 3013", test_parking_sensor_selection},
        {"parking: threshold change with 0030", test_parking_change_threshold},
        {"parking: frames with another ID are ignored", test_parking_ignores_other_ids},
    };
    for (const Test& t : tests) {
        int before = g_failures;
        t.fn();
        std::printf("[%s] %s\n", g_failures == before ? "PASS" : "FAIL", t.name);
    }
    std::printf("\n%d checks, %d failed\n", g_checks, g_failures);
    return g_failures == 0 ? 0 : 1;
}
