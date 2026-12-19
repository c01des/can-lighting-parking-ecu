// Implementation of the Arduino and MCP2515 mocks.
#include "Arduino.h"
#include "mcp_can.h"

#include <cctype>
#include <cmath>
#include <cstring>

Node* g_node = nullptr;
std::vector<Node*> g_bus;
std::vector<CanFrame> g_bus_log;
SerialMock Serial;

// ---------------------------------------------------------------- String
void String::trim() {
    size_t a = 0, b = s_.size();
    while (a < b && std::isspace((unsigned char)s_[a])) a++;
    while (b > a && std::isspace((unsigned char)s_[b - 1])) b--;
    s_ = s_.substr(a, b - a);
}

// ---------------------------------------------------------------- Serial
int SerialMock::available() { return (int)g_node->serial_in.size(); }

String SerialMock::readStringUntil(char end) {
    std::string& in = g_node->serial_in;
    size_t pos = in.find(end);
    std::string line = in.substr(0, pos);
    in.erase(0, pos == std::string::npos ? in.size() : pos + 1);
    return String(line);
}

void SerialMock::print(const String& v) { g_node->serial_out += v.str(); }
void SerialMock::print(const char* v) { g_node->serial_out += v; }
void SerialMock::print(long v) { g_node->serial_out += std::to_string(v); }
void SerialMock::println(const String& v) { print(v); g_node->serial_out += "\n"; }
void SerialMock::println(const char* v) { print(v); g_node->serial_out += "\n"; }
void SerialMock::println(long v) { print(v); g_node->serial_out += "\n"; }

// ---------------------------------------------------------------- I/O and time
void pinMode(int pin, int mode) { g_node->pin_mode[pin] = mode; }

void digitalWrite(int pin, int level) {
    if (g_node->pin_level[pin] != level) {
        g_node->pin_log.push_back({g_node->millis(), pin, level});
    }
    g_node->pin_level[pin] = level;
}

int digitalRead(int pin) {
    // An output pin reads back its own latch, as on the AVR.
    if (g_node->pin_mode[pin] == OUTPUT) return g_node->pin_level[pin];
    // MCP2515 INT is active low: LOW while a frame is waiting.
    if (pin == g_node->can_int_pin) return g_node->can_rx.empty() ? HIGH : LOW;
    return LOW;
}

unsigned long pulseIn(int pin, int level, unsigned long timeout_us) {
    (void)level;
    auto it = g_node->echo_cm.find(pin);
    if (it == g_node->echo_cm.end() || it->second < 0) {
        g_node->t_us += timeout_us;  // no echo: wait for the timeout
        return 0;
    }
    // Round trip time for the obstacle distance.
    unsigned long t = (unsigned long)std::lround(2.0 * it->second / SIM_SOUND_CM_PER_US);
    if (t > timeout_us) {
        g_node->t_us += timeout_us;
        return 0;
    }
    g_node->t_us += t;
    return t;
}

void delay(unsigned long ms) { g_node->t_us += 1000ULL * ms; }
void delayMicroseconds(unsigned int us) { g_node->t_us += us; }

// ---------------------------------------------------------------- MCP2515
byte MCP_CAN::begin(byte id_mode, byte speed, byte clock) {
    (void)id_mode; (void)speed; (void)clock; (void)cs_pin_;
    node_ = g_node;
    return CAN_OK;
}

byte MCP_CAN::sendMsgBuf(unsigned long id, byte ext, byte len, byte* buf) {
    (void)ext;
    CanFrame f{};
    f.id = id;
    f.len = len;
    std::memcpy(f.data, buf, len > 8 ? 8 : len);
    g_bus_log.push_back(f);
    for (Node* n : g_bus) {
        if (n != node_) n->can_rx.push_back(f);
    }
    return CAN_OK;
}

byte MCP_CAN::readMsgBuf(unsigned long* id, byte* len, byte* buf) {
    if (node_->can_rx.empty()) return CAN_NOMSG;
    CanFrame f = node_->can_rx.front();
    node_->can_rx.pop_front();
    *id = f.id;
    *len = f.len;
    std::memcpy(buf, f.data, f.len);
    return CAN_OK;
}
