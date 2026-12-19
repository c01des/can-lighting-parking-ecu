// Minimal Arduino API for running the original sketches on a PC.
//
// Only the functions used by the four sketches in firmware/ are provided.
// Every call acts on the "current node" (see Node below), so several boards
// can live in one program. Time is virtual: delay() moves the node clock
// forward, it does not sleep.
#ifndef ARDUINO_MOCK_H
#define ARDUINO_MOCK_H

#include <cstdint>
#include <cstdlib>
#include <deque>
#include <map>
#include <string>
#include <vector>

typedef uint8_t byte;

const int LOW = 0;
const int HIGH = 1;
const int INPUT = 0;
const int OUTPUT = 1;

// ---------------------------------------------------------------- String
// Small subset of the Arduino String class, built on std::string.
class String {
public:
    String() {}
    String(const char* s) : s_(s) {}
    String(const std::string& s) : s_(s) {}

    unsigned int length() const { return (unsigned int)s_.size(); }
    char charAt(unsigned int i) const { return i < s_.size() ? s_[i] : 0; }
    long toInt() const { return std::atol(s_.c_str()); }  // same rule as Arduino: leading digits only
    void trim();
    String& operator+=(char c) { s_ += c; return *this; }
    bool operator==(const char* other) const { return s_ == other; }
    const std::string& str() const { return s_; }

private:
    std::string s_;
};

// ---------------------------------------------------------------- CAN frame
struct CanFrame {
    unsigned long id;
    byte len;
    byte data[8];
};

// ---------------------------------------------------------------- Node
// One simulated Arduino Mega with one MCP2515 module.
struct PinEvent {
    unsigned long t_ms;  // node clock when the pin changed
    int pin;
    int level;
};

struct Node {
    std::string name;
    int pin_mode[70] = {0};        // INPUT by default, as on the AVR
    int pin_level[70] = {0};       // output latch
    int can_int_pin = 2;           // MCP2515 INT wired to D2 (report, section 1.3)
    std::string serial_in;         // bytes the PC sends to the board
    std::string serial_out;        // text the board prints
    std::deque<CanFrame> can_rx;   // frames waiting in the MCP2515 buffer
    std::map<int, double> echo_cm; // echo pin -> obstacle distance in cm (< 0 means none)
    unsigned long long t_us = 0;   // virtual clock in microseconds
    std::vector<PinEvent> pin_log;

    unsigned long millis() const { return (unsigned long)(t_us / 1000); }
};

// The node whose code is running now. Set by the simulator before setup()/loop().
extern Node* g_node;

// All nodes on the CAN bus.
extern std::vector<Node*> g_bus;

// ---------------------------------------------------------------- Serial
class SerialMock {
public:
    void begin(long) {}
    int available();
    String readStringUntil(char end);
    void print(const String& v);
    void print(const char* v);
    void print(long v);
    void println(const String& v);
    void println(const char* v);
    void println(long v);
};
extern SerialMock Serial;

// ---------------------------------------------------------------- I/O and time
void pinMode(int pin, int mode);
void digitalWrite(int pin, int level);
int digitalRead(int pin);
unsigned long pulseIn(int pin, int level, unsigned long timeout_us);
void delay(unsigned long ms);
void delayMicroseconds(unsigned int us);

// Speed of sound used to turn a distance into an echo time.
// Same value as the firmware (0.034 cm/us), so the simulator checks the
// logic, not the accuracy of the sensor.
const double SIM_SOUND_CM_PER_US = 0.034;

#endif
