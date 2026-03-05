#include <Arduino.h>
#include <Wire.h>

#include "../arduino_i2c.hpp"
#include "../ssd1306_transport.hpp"
#include "../ssd1306_core.hpp"
#include "../ssd1306_buffer.hpp"
#include "../ssd1306_display.hpp"

#define SDA_PIN 21
#define SCL_PIN 22

// Button pins
#define BTN_UP 32
#define BTN_DOWN 33
#define BTN_SELECT 34
#define BTN_BACK 35

// Medicine struct
struct Medicine {
    const char* name;
    const char* time;
    const char* dosage;
    bool taken;
};

// Screen enum
enum Screen {
    SCREEN_HOME,
    SCREEN_MEDICINE_LIST,
    SCREEN_MEDICINE_DETAIL,
    SCREEN_REMINDER_ALERT,
    SCREEN_SETTINGS
};

// Global variables
SSD1306_Buffer buffer;
ArduinoI2C* i2c = nullptr;
SSD1306_Transport* transport = nullptr;
SSD1306_Core* core = nullptr;
SSD1306_Display* display = nullptr;

// Medicine database
Medicine medicines[] = {
    {"Aspirin", "08:00", "1 tablet", false},
    {"Vitamin D", "12:00", "1 capsule", false},
    {"Insulin", "20:00", "10 units", false},
    {"Paracetamol", "18:00", "2 tablets", false}
};
const int medicineCount = 4;

// UI State
Screen currentScreen = SCREEN_HOME;
int selectedMedicine = 0;
int scrollOffset = 0;
unsigned long lastButtonPress = 0;
const unsigned long DEBOUNCE_TIME = 200;
unsigned long reminderTime = 0;
bool reminderActive = false;

// Function prototypes
void drawHomeScreen();
void drawMedicineListScreen();
void drawMedicineDetailScreen();
void drawReminderAlert();
void handleButtons();
void markMedicineTaken(int index);

void setup() {
    Serial.begin(115200);
    delay(100);
    Serial.println("\n=== Medicine Reminder UI ===");
    
    // Initialize buttons
    pinMode(BTN_UP, INPUT_PULLUP);
    pinMode(BTN_DOWN, INPUT_PULLUP);
    pinMode(BTN_SELECT, INPUT_PULLUP);
    pinMode(BTN_BACK, INPUT_PULLUP);
    
    // Initialize I2C and display
    Wire.begin(SDA_PIN, SCL_PIN);
    Wire.setClock(500000);
    Serial.println("I2C: 500 kHz (configured)");
    
    i2c = new ArduinoI2C(Wire);
    transport = new SSD1306_Transport(*i2c, 0x3C);
    core = new SSD1306_Core(*transport);
    display = new SSD1306_Display(*core, *transport, buffer);
    
    display->begin();
    display->setBrightness(128);
    
    Serial.println("Display: Initialized");
    Serial.println("UI: Medicine Reminder System Running");
    Serial.println("Controls: UP/DOWN=Navigate, SELECT=Choose, BACK=Return\n");
}

void drawHeader(const char* title) {
    buffer.drawLine(0, 0, 127, 0, true);
    buffer.drawString(35, 2, title, true);
    buffer.drawLine(0, 10, 127, 10, true);
}

void drawHomeScreen() {
    buffer.clear();
    buffer.drawRect(0, 0, 128, 64, true);
    
    buffer.drawString(25, 8, "MEDICINE REMINDER", true);
    
    buffer.drawString(15, 20, "> View Medicines", true);
    buffer.drawString(20, 30, "  Settings", true);
    buffer.drawString(20, 40, "  About", true);
    
    buffer.drawLine(0, 56, 127, 56, true);
    buffer.drawString(15, 58, "SELECT: Choose | BACK: Exit", true);
    
    display->update();
}

void drawMedicineListScreen() {
    buffer.clear();
    drawHeader("MEDICINES");
    
    int startIdx = scrollOffset;
    int endIdx = min(startIdx + 3, medicineCount);
    
    // Draw medicine list with highlight
    for (int i = startIdx; i < endIdx; i++) {
        int yPos = 15 + ((i - startIdx) * 14);
        
        // Highlight selected item
        if (i == selectedMedicine) {
            buffer.drawRect(2, yPos - 2, 124, 12, true);
            buffer.drawString(6, yPos, medicines[i].name, false);
        } else {
            buffer.drawString(6, yPos, medicines[i].name, true);
        }
        
        // Time and status
        buffer.drawString(70, yPos, medicines[i].time, true);
        
        if (medicines[i].taken) {
            buffer.drawString(105, yPos, "[V]", true);
        } else {
            buffer.drawString(105, yPos, "[ ]", true);
        }
    }
    
    buffer.drawLine(0, 56, 127, 56, true);
    buffer.drawString(10, 58, "UP/DN:Nav | SEL:Info | BACK:Home", true);
    
    display->update();
}

void drawMedicineDetailScreen() {
    buffer.clear();
    drawHeader("MEDICINE INFO");
    
    Medicine* med = &medicines[selectedMedicine];
    
    // Draw medicine details
    buffer.drawString(5, 15, "Name:", true);
    buffer.drawString(50, 15, med->name, true);
    
    buffer.drawString(5, 25, "Time:", true);
    buffer.drawString(50, 25, med->time, true);
    
    buffer.drawString(5, 35, "Dosage:", true);
    buffer.drawString(50, 35, med->dosage, true);
    
    buffer.drawString(5, 45, "Status:", true);
    if (med->taken) {
        buffer.drawString(50, 45, "TAKEN", true);
    } else {
        buffer.drawString(50, 45, "PENDING", true);
    }
    
    buffer.drawLine(0, 56, 127, 56, true);
    buffer.drawString(10, 58, "SELECT: Mark Taken | BACK: List", true);
    
    display->update();
}

void drawReminderAlert() {
    buffer.clear();
    
    // Alert box
    buffer.drawRect(10, 5, 108, 45, true);
    buffer.drawString(18, 12, "MEDICINE TIME!", true);
    
    Medicine* med = &medicines[selectedMedicine];
    buffer.drawString(15, 25, "Take your", true);
    buffer.drawString(15, 35, med->name, true);
    
    buffer.drawLine(0, 52, 127, 52, true);
    buffer.drawString(15, 56, "SELECT:OK | BACK:Snooze(2min)", true);
    
    display->update();
}

void markMedicineTaken(int index) {
    medicines[index].taken = true;
    Serial.print("Medicine marked as taken: ");
    Serial.println(medicines[index].name);
}

void handleButtons() {
    unsigned long currentTime = millis();
    
    if (currentTime - lastButtonPress < DEBOUNCE_TIME) {
        return;
    }
    
    // UP button
    if (digitalRead(BTN_UP) == LOW) {
        lastButtonPress = currentTime;
        if (currentScreen == SCREEN_MEDICINE_LIST) {
            if (selectedMedicine > 0) {
                selectedMedicine--;
                if (selectedMedicine < scrollOffset) {
                    scrollOffset--;
                }
            }
        }
        Serial.println("UP pressed");
    }
    
    // DOWN button
    if (digitalRead(BTN_DOWN) == LOW) {
        lastButtonPress = currentTime;
        if (currentScreen == SCREEN_MEDICINE_LIST) {
            if (selectedMedicine < medicineCount - 1) {
                selectedMedicine++;
                if (selectedMedicine >= scrollOffset + 3) {
                    scrollOffset++;
                }
            }
        }
        Serial.println("DOWN pressed");
    }
    
    // SELECT button
    if (digitalRead(BTN_SELECT) == LOW) {
        lastButtonPress = currentTime;
        Serial.println("SELECT pressed");
        
        switch (currentScreen) {
            case SCREEN_HOME:
                currentScreen = SCREEN_MEDICINE_LIST;
                selectedMedicine = 0;
                scrollOffset = 0;
                break;
            case SCREEN_MEDICINE_LIST:
                currentScreen = SCREEN_MEDICINE_DETAIL;
                break;
            case SCREEN_MEDICINE_DETAIL:
                markMedicineTaken(selectedMedicine);
                currentScreen = SCREEN_MEDICINE_LIST;
                break;
            case SCREEN_REMINDER_ALERT:
                reminderActive = false;
                currentScreen = SCREEN_MEDICINE_LIST;
                break;
            default:
                break;
        }
    }
    
    // BACK button
    if (digitalRead(BTN_BACK) == LOW) {
        lastButtonPress = currentTime;
        Serial.println("BACK pressed");
        
        switch (currentScreen) {
            case SCREEN_MEDICINE_LIST:
                currentScreen = SCREEN_HOME;
                break;
            case SCREEN_MEDICINE_DETAIL:
                currentScreen = SCREEN_MEDICINE_LIST;
                break;
            case SCREEN_REMINDER_ALERT:
                currentScreen = SCREEN_MEDICINE_LIST;
                break;
            default:
                break;
        }
    }
}

void simulateReminder() {
    unsigned long currentTime = millis();
    
    // Simulate reminder every 30 seconds
    if (!reminderActive && currentTime - reminderTime >= 30000) {
        reminderTime = currentTime;
        reminderActive = true;
        selectedMedicine = random(0, medicineCount);
        currentScreen = SCREEN_REMINDER_ALERT;
        Serial.println("REMINDER: Time for medicine!");
    }
    
    // Auto-dismiss reminder after 10 seconds
    if (reminderActive && currentTime - reminderTime >= 10000) {
        reminderActive = false;
        currentScreen = SCREEN_MEDICINE_LIST;
    }
}

void loop() {
    // Handle user input
    handleButtons();
    
    // Check for reminders
    simulateReminder();
    
    // Draw current screen
    switch (currentScreen) {
        case SCREEN_HOME:
            drawHomeScreen();
            break;
        case SCREEN_MEDICINE_LIST:
            drawMedicineListScreen();
            break;
        case SCREEN_MEDICINE_DETAIL:
            drawMedicineDetailScreen();
            break;
        case SCREEN_REMINDER_ALERT:
            drawReminderAlert();
            break;
        default:
            drawHomeScreen();
            break;
    }
    
    delay(50);
}
