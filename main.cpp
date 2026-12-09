/**
- @file main.cpp @brief mySmart Home console application for device control and
- energy tracking.
- @author Mahdi Husain, Amjad Saeed, Sofia Shehabi, Abdulla Abdulla
- @date 2026-12-07
 */

#include <ctime>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

const int UI_WIDTH = 54;

/**
- @brief Prints a horizontal divider line.
 */
void printLine(char ch = '=', int width = UI_WIDTH) {
  cout << string(width, ch) << endl;
}

/**
- @brief Prints a string centered within the given width.
 */
void printCentered(const string &text, int width = UI_WIDTH) {
  int pad = (width - (int)text.length()) / 2;
  if (pad > 0) {
    cout << string(pad, ' ');
  }
  cout << text << endl;
}

/**
- @brief Structure to store the information of each smart home device.
 */
struct Device {
  string ID;
  bool Status;
  time_t OnTime;
  time_t OffTime;
  int PowerConsumption;
  double AccumulatedHours;
};

/**
- @brief Structure to represent a room and its connected devices.
 */
struct Room {
  int ID;
  vector<Device> Devices;
};

/**
- @brief Checks if the entered choice between the correct range.
- @param choice The user's entered choice.
- @param max The maximum allowed value.
- @return bool
 */
bool isInRange(int choice, int max) {
  if (choice > 0 && choice <= max) {
    return true;
  }
  return false;
}

/**
- @brief Pauses the program until the user presses Enter.
- @return void
 */
void waitEnter() {
  cout << endl;
  printCentered("Press Enter to continue...");
  cin.get();
}

/**
- @brief Reads an integer by the user and checks if its valid or not.
- @return int
 */
int getInt() {
  int value;
  while (!(cin >> value)) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid input, enter a number: ";
  }
  cin.ignore(numeric_limits<streamsize>::max(), '\n');
  return value;
}

/**
- @brief Clears the console screen.
- @return void
 */


void clearCout() {
    #ifdef _WIN32
    system("cls");
    #else
    std::cout << "\033[2J\033[H" << std::flush;
    #endif // WIN32
}

// Function declarations.
int MainMenu();
int GetRoomCount();
bool Authenticate_User();
double getDeviceHours(const Device &d);
void EnquireStatus(vector<Room> *rooms);
void Reports(vector<Room> *rooms);
void Trends(vector<Room> *rooms);
void TimerMode(vector<Room> *rooms);
void SettingsMenu(vector<Room> *Rooms);
void InitializeMenu(vector<Room> *Rooms);
void ModeSelectionMenu(vector<Room> *rooms);
void ManualMode(vector<Room> *rooms);
void SelectRoom(vector<Room> *Rooms);

/**
- @brief Controls the main application and connects all program functions.
- @return void
 */
void App() {
  vector<Room> Rooms = {};
  while (true) {
    int choice = MainMenu();

    // Validate the main menu selection range.
    if (choice < 1 || choice > 4) {
      cout << endl;
      printCentered("Please select a choice between 1-4");
      waitEnter();
      continue;
    }

    // Execute the selected main menu option.
    switch (choice) {
    case 1:
      if (!Authenticate_User()) {
        cout << endl;
        cout << "Unable to authenticate credentials This is possibly due to "
                "incorrect entry of password"
             << endl;
        waitEnter();
        continue;
      }
      SettingsMenu(&Rooms);
      break;
    case 2:
      EnquireStatus(&Rooms);
      break;
    case 3:
      Reports(&Rooms);
      break;
    case 4:
      Trends(&Rooms);
      break;
    }
  }
}

/**
- @brief Main entry point of the program.
- @return int
 */
int main() {
  App();
  return 0;
}

/**
- @brief Displays the main menu and current date and time.
- @return int
 */
int MainMenu() {
  clearCout();
  int choice = 0;

  printLine('=');
  printCentered("Welcome to mySmart Home");
  printCentered("Main Menu:");
  printLine('=');

  cout << "\n  Press\n"
       << "    1. Settings\n"
       << "    2. Enquire device status\n"
       << "    3. Reports\n"
       << "    4. Trends\n"
       << endl;

  // Get the current date and time.
  std::time_t now = std::time(nullptr);
  char dateBuf[32], timeBuf[32];
#ifdef _WIN32
  std::strftime(dateBuf, sizeof(dateBuf), "%#m/%#d/%Y", std::localtime(&now));
  std::strftime(timeBuf, sizeof(timeBuf), "%#I:%M %p", std::localtime(&now));
#else
  std::strftime(dateBuf, sizeof(dateBuf), "%-m/%-d/%Y", std::localtime(&now));
  std::strftime(timeBuf, sizeof(timeBuf), "%-I:%M %p", std::localtime(&now));
#endif
  printLine('-');
  printCentered(dateBuf);
  printCentered(timeBuf);
  printLine('=');

  choice = getInt();
  return choice;
}

/**
- @brief Checks the user's password and allows a maximum of three attempts.
- @return bool
 */
bool Authenticate_User() {
  clearCout();
  int password = 0;

  printLine('=');
  printCentered("Enter Password:");
  printLine('=');

  // Allow the user to take a maximum of three attempts if the password isn't
  // correct.
  for (int i = 3; i > 0; i--) {
    password = getInt();

    // Check whether the entered password is correct.
    if (password == 5680) {
      return true;
    }
    cout << "Incorrect Password " << "'" << i - 1 << "'" << " attempts"
         << " remaining" << endl;
  }

  return false;
}

/**
- @brief Displays the settings menu and handles the selected operation.
- @param rooms Pointer to the vector of Room structs.
- @return void
 */
void SettingsMenu(vector<Room> *rooms) {
  while (true) {
    clearCout();
    int choice = 0;

    printLine('=');
    printCentered("Settings Menu");
    printLine('=');

    cout << "\n  Press\n"
         << "    1. Initialize the system\n"
         << "    2. Update the features\n"
         << "    3. Select modes\n"
         << "    4. Exit\n"
         << endl;
    printLine('-');

    choice = getInt();

    // Proceed with the selected settings operation.
    switch (choice) {
    case 1:
      InitializeMenu(rooms);
      break;
    case 2:
      InitializeMenu(rooms);
      break;
    case 3:
      ModeSelectionMenu(rooms);
      break;
    case 4:
      waitEnter();
      return;
    default:
      printCentered("Incorrect choice");
      waitEnter();
    }
  }
}

/**
- @brief Allows the user to select between manual mode and timer mode.
- @param rooms Pointer to the vector of Room structs.
- @return void
 */
void ModeSelectionMenu(vector<Room> *rooms) {
  clearCout();
  int choice = 0;

  printLine('=');
  printCentered("Mode Selection Menu");
  printLine('=');

  cout << "\n  Press\n"
       << "    1. Manual Mode\n"
       << "    2. Timer Mode\n"
       << "    3. Exit\n"
       << endl;
  printLine('-');

  choice = getInt();

  // Proceed with the selected operating mode.
  switch (choice) {
  case 1:
    ManualMode(rooms);
    break;
  case 2:
    TimerMode(rooms);
    break;
  case 3:
    waitEnter();
    return;
  }
}

/**
- @brief recives the number of rooms from the user.
- @return int
 */
int GetRoomCount() {
  int Num;
  cout << "\nEnter the number of rooms" << endl;
  Num = getInt();
  return Num;
}

/**
- @brief Displays the Initialize menu and handles the selected operation.
- @param rooms Pointer to the vector of Room structs.
- @return void
 */
void InitializeMenu(vector<Room> *rooms) {
  int choice = 0;
  while (choice != 3) {
    clearCout();
    printLine('=');
    printCentered("Mode Initialize Menu");
    printLine('=');

    cout << "\n  Press\n"
         << "    1. Add number of rooms\n"
         << "    2. Add device\n"
         << "    3. Exit\n"
         << endl;
    printLine('-');

    choice = getInt();
    switch (choice) {
    case 1: {
      // Clear the existing rooms before creating new ones.
      rooms->clear();
      // Create the requested number of rooms by the user.
      int NRooms = GetRoomCount();
      for (int i = 0; i < NRooms; i++) {
        Room room = {};
        room.ID = i;
        rooms->push_back(room);
      }
      break;
    }
    case 2:
      // Select a room to add devices.
      SelectRoom(rooms);
      break;
    case 3:
      waitEnter();
      return;
    default:
      printCentered("incorrect choice");
      waitEnter();
      return;
    }
  }
}

/**
- @brief Selects a room and adds devices with their power ratings.
- @param rooms Pointer to the vector of Room structs.
- @return void
 */
void SelectRoom(vector<Room> *rooms) {
  clearCout();
  // Displays a message if there is no rooms added.
  if (rooms->size() < 1) {
    printCentered("Please add rooms first");
    waitEnter();
    return;
  }

  // Display the available rooms.
  printLine('=');
  printCentered("Select the room");
  printLine('=');
  cout << endl;
  for (int i = 1; i <= (int)rooms->size(); i++) {
    cout << "  - Room " << i << endl;
  }
  cout << endl;
  int room_number = getInt();

  // Validate the selected room number.
  if (!isInRange(room_number, rooms->size())) {
    printCentered("Room not in range");
    waitEnter();
    return;
  }
  // receive the number of devices for the selected room.
  cout << "\nEnter the number of devices" << endl;
  int number_of_devices = getInt();

  // Access the selected room's device list.
  vector<Device> &devices = (*rooms)[room_number - 1].Devices;
  devices.clear();

  cout << "\nEnter the power rating for each device (in Watts):" << endl;
  printLine('-');

  // Add devices and store their power consumption values.
  for (int i = 1; i <= number_of_devices; i++) {
    Device d = {};
    cout << "  Device " << i << " power (W): ";
    d.PowerConsumption = getInt();
    devices.push_back(d);
    cout << "  Power for device number " << i << " = " << d.PowerConsumption
         << " W" << endl;
  }
}

/**
- @brief Allows the user to turn devices ON or OFF manually.
- @param rooms Pointer to the vector of Room structs.
- @return void
 */
void ManualMode(vector<Room> *rooms) {
  clearCout();
  // asks the user to add rooms if there is no rooms entered.
  if (rooms->empty()) {
    printCentered("Please add rooms first");
    waitEnter();
    return;
  }
  // asks the user to chose a room by number.
  printLine('=');
  cout << "Enter the room number" << endl;
  int room = getInt();

  // Validate the selected room.
  if (!isInRange(room, rooms->size())) {
    cout << "Please choose a room between 1 and " << rooms->size() << endl;
    waitEnter();
    return;
  }

  vector<Device> &devices = (*rooms)[room - 1].Devices;
  if (devices.empty()) {
    printCentered("No devices in this room yet");
    waitEnter();
    return;
  }
  // asks the user to chose a device by number.
  cout << "\nEnter the device number" << endl;
  int device = getInt();

  // Validate the selected device.
  if (!isInRange(device, devices.size())) {
    cout << "Please choose a device between 1 and " << devices.size() << endl;
    waitEnter();
    return;
  }

  cout << "\n  Press\n"
       << "    1. ON\n"
       << "    2. OFF\n"
       << endl;
  int status = getInt();

  // Validate the selected device operation.
  if (!isInRange(status, 3)) {
    printCentered("Please press either 1 or 2");
    waitEnter();
    return;
  }

  // Update the device status and record the operation time.
  Device &d = devices[device - 1];
  cout << endl;
  printLine('-');
  switch (status) {
  case 1:
    if (!d.Status) { // don't reset timer if already ON
      d.Status = true;
      d.OnTime = time(nullptr);
      d.OffTime = 0;
    }
    cout << "Room No " << room << " & Device No " << device << " is ON" << endl;
    printLine('-');
    waitEnter();
    break;
  case 2:
    if (d.Status && d.OnTime > 0) {
      double sec = difftime(time(nullptr), d.OnTime);
      if (sec > 0)
        d.AccumulatedHours += sec / 3600.0;
    }
    d.Status = false;
    d.OnTime = 0;
    d.OffTime = 0;
    cout << "Room No " << room << " & Device No " << device << " is OFF"
         << endl;
    printLine('-');
    waitEnter();
    break;
  default:
    printCentered("Incorrect choice");
    waitEnter();
    return;
  }
}

/**
- @brief Reads and validates the ON/OFF time entered in 24-hour format.
- @return time_t
 */
time_t getTimeInput() {
  int hour, min;
  while (true) {
    cout << "Enter time (24h format, e.g. 14 30): ";
    if (cin >> hour >> min && hour >= 0 && hour <= 23 && min >= 0 &&
        min <= 59) {
      cin.ignore(numeric_limits<streamsize>::max(), '\n');

      // Set the entered time using the current date.
      time_t now = time(nullptr);
      tm *t = localtime(&now);
      t->tm_hour = hour;
      t->tm_min = min;
      t->tm_sec = 0;
      return mktime(t);
    }

    // Clear invalid input and asks the user to record the time again.
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "Invalid time, try again.\n";
  }
}

/**
- @brief Controls a device automatically according to a scheduled time.
- @param rooms Pointer to the vector of Room structs.
- @return void
 */
void TimerMode(vector<Room> *rooms) {
  clearCout();
  if (rooms->empty()) {
    printCentered("Please add rooms first");
    waitEnter();
    return;
  }

  printLine('=');
  cout << "Enter the room number" << endl;
  int room = getInt();

  // Validate the selected room.
  if (room < 1 || room > (int)rooms->size()) {
    cout << "Please choose a room between 1 and " << rooms->size() << endl;
    waitEnter();
    return;
  }

  vector<Device> &devices = (*rooms)[room - 1].Devices;
  if (devices.empty()) {
    printCentered("No devices in this room yet");
    waitEnter();
    return;
  }

  cout << "\nEnter the device number" << endl;
  int device = getInt();

  // Validate the selected device.
  if (device < 1 || device > (int)devices.size()) {
    cout << "Please choose a device between 1 and " << devices.size() << endl;
    waitEnter();
    return;
  }

  // Get the scheduled ON and OFF times.
  cout << "\nEnter the ON time (T_on):" << endl;
  time_t tOn = getTimeInput();

  cout << "\nEnter the OFF time (T_off):" << endl;
  time_t tOff = getTimeInput();

  // Adjust the OFF time if the schedule continues into the next day.
  if (tOff <= tOn) {
    tOff += 24 * 3600;
  }

  // Store the schedule in the selected device.
  Device &d = devices[device - 1];
  d.AccumulatedHours = getDeviceHours(d);
  d.OnTime = tOn;
  d.OffTime = tOff;

  // Determine the device status based on the current time.
  time_t now = time(nullptr);
  d.Status = (now >= tOn && now < tOff);

  // Calculate the scheduled operating duration in hours.
  double hours = difftime(tOff, tOn) / 3600.0;
  cout << endl;
  printLine('-');
  cout << "The Room No " << room << " & Device No " << device
       << " will be ON for " << hours << " hours" << endl;
  printLine('-');
  waitEnter();
}

/**
- @brief Calculates the total operating hours of a device.
- @param d Reference to the Device struct.
- @return double
 */
double getDeviceHours(const Device &d) {
  double total = d.AccumulatedHours;

  if (d.OnTime != 0) {
    time_t end = (d.OffTime > d.OnTime) ? d.OffTime : time(nullptr);
    double sec = difftime(end, d.OnTime);
    if (sec > 0)
      total += sec / 3600.0;
  }

  return total;
}

/**
- @brief Displays the current ON/OFF status of a selected device.
- @param rooms Pointer to the vector of Room structs.
- @return void
 */
void EnquireStatus(vector<Room> *rooms) {
  clearCout();
  if (rooms->empty()) {
    printCentered("Please add rooms first");
    waitEnter();
    return;
  }

  printLine('=');
  cout << "Enter the room number" << endl;
  int room = getInt();

  // Validate the selected room.
  if (room < 1 || room > (int)rooms->size()) {
    printCentered("Room not in range");
    waitEnter();
    return;
  }

  vector<Device> &devices = (*rooms)[room - 1].Devices;
  if (devices.empty()) {
    printCentered("No devices in this room yet");
    waitEnter();
    return;
  }

  cout << "\nEnter the device number" << endl;
  int device = getInt();

  // Validate the selected device.
  if (device < 1 || device > (int)devices.size()) {
    printCentered("Device not in range");
    waitEnter();
    return;
  }

  Device &d = devices[device - 1];
  time_t now = time(nullptr);

  // Determine the actual device status using its schedule or stored status.
  bool isOn =
      (d.OffTime > d.OnTime) ? (now >= d.OnTime && now < d.OffTime) : d.Status;

  // Display the current device status.
  cout << endl;
  printLine('-');
  cout << "Room " << room << " Device " << device << " is "
       << (isOn ? "ON" : "OFF") << endl;
  printLine('-');
  waitEnter();
}

/**
- @brief Calculates and displays energy consumption and the estimated
- electricity bill.
- @param rooms Pointer to the vector of Room structs.
- @return void
 */
void Reports(vector<Room> *rooms) {
  clearCout();
  printLine('=');
  printCentered("Welcome to mySmart Home");
  printCentered("Reports");
  printLine('=');
  cout << endl;

  if (rooms->empty()) {
    printCentered("No rooms configured.");
    waitEnter();
    return;
  }

  double totalEnergy = 0.0;

  // Calculate the energy consumption of each room.
  for (int i = 1; i <= (int)rooms->size(); i++) {
    double roomEnergy = 0.0;
    vector<Device> &devices = (*rooms)[i - 1].Devices;

    // Calculate the energy consumed by every device in the room.
    for (int j = 1; j <= (int)devices.size(); j++) {
      Device &d = devices[j - 1];
      roomEnergy += (d.PowerConsumption * getDeviceHours(d)) / 1000.0;
    }

    cout << "  Energy consumed in Room-" << i << ": " << fixed
         << setprecision(3) << roomEnergy << " kWh" << endl;
    totalEnergy += roomEnergy;
  }

  // Calculate tiered electricity usage cost (EWA Bahrain domestic subsidy).
  double usageCost = 0.0;
  if (totalEnergy <= 3000) {
    usageCost = totalEnergy * 0.003;
  } else if (totalEnergy <= 5000) {
    usageCost = (3000 * 0.003) + ((totalEnergy - 3000) * 0.009);
  } else {
    usageCost =
        (3000 * 0.003) + (2000 * 0.009) + ((totalEnergy - 5000) * 0.016);
  }

  // Calculate the estimated bill including the fixed charge.
  double costBD = usageCost + 1.000;

  cout << endl;
  printLine('-');
  cout << "  Total Energy: " << totalEnergy << " kWh" << endl;
  cout << "  Estimated Bill (incl. 1.000 BD fixed): " << fixed
       << setprecision(3) << costBD << " BD" << endl;
  printLine('=');
  waitEnter();
}

/**
- @brief Analyzes energy consumption and identifies the highest-consuming rooms
- and devices.
- @param rooms Pointer to the vector of Room structs.
- @return void
 */
void Trends(vector<Room> *rooms) {
  clearCout();
  printLine('=');
  printCentered("Welcome to mySmart Home");
  printCentered("Trends");
  printLine('=');
  cout << endl;

  if (rooms->empty()) {
    printCentered("No rooms configured.");
    waitEnter();
    return;
  }

  // Initialize variables to track maximum energy and operating time.
  int maxRoom = -1, maxDevRoom = -1, maxDev = -1, maxTimeRoom = -1,
      maxTimeDev = -1;
  double maxRoomEnergy = -1.0, maxDevEnergy = -1.0, maxHours = -1.0;

  // Examine every room and its connected devices.
  for (int i = 1; i <= (int)rooms->size(); i++) {
    double roomEnergy = 0.0;
    vector<Device> &devices = (*rooms)[i - 1].Devices;

    // Calculate the energy consumption and operating hours of each device.
    for (int j = 1; j <= (int)devices.size(); j++) {
      Device &d = devices[j - 1];
      double hrs = getDeviceHours(d);
      double energy = (d.PowerConsumption * hrs) / 1000.0;
      roomEnergy += energy;

      // Identify the device with the highest energy consumption.
      if (energy > maxDevEnergy) {
        maxDevEnergy = energy;
        maxDevRoom = i;
        maxDev = j;
      }

      // Identify the device with the longest operating time.
      if (hrs > maxHours) {
        maxHours = hrs;
        maxTimeRoom = i;
        maxTimeDev = j;
      }
    }

    // Identify the room with the highest total energy consumption.
    if (roomEnergy > maxRoomEnergy) {
      maxRoomEnergy = roomEnergy;
      maxRoom = i;
    }
  }

  // Display the room with the highest energy consumption.
  cout << "  Which room consumes more energy? Room-" << maxRoom << " ("
       << maxRoomEnergy << " kWh)" << endl;

  // Display the device with the highest energy consumption and longest
  // operating time.
  if (maxDev != -1) {
    cout << "  Which device consumes more energy? Room-" << maxDevRoom
         << " Device-" << maxDev << " (" << maxDevEnergy << " kWh)" << endl;
    cout << "  Which device is activated for more time? Room-" << maxTimeRoom
         << " Device-" << maxTimeDev << " (" << maxHours << " hrs)" << endl;
  } else {
    printCentered("No devices added yet.");
  }

  cout << endl;
  printLine('=');
  waitEnter();
}
