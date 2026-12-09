# My Smart Home

## 1. Introduction
mySmart Home is a C++ console programme which enables the user to manage, and analyse, the electric devices within a house.  
It has the ability to categorise devices; to turn them on and OFF; to set times for devices to be turned on and OFF and to analyse and report on energy usage.

> Therefore the aim of this project is to devise a system which both manages and analyses house electricity in a simplifier way.

---

## 2. Features
The programme includes;

- **User Login :** This is used to secure the settings menu with a password.
- **Rooms :** Enables a user to make and categorise rooms.
- **Devices :** Enables the user to introduce devices and input the power rating of these.
- **Manual :** Lets the user turn devices on and OFF.
- **Timer :** Enables the user to define times at which devices should be switched on and OFF.
- **Device On/Off :** Tells the user whether a chosen device is currently on or OFF.
- **Reports :** Analyses and reports on the energy used within individual rooms and for the house as a whole in units (kWh).
- **Electricity Charges :** Enables the user to analyse and estimate the cost of electricity in Bahraini Dinars (BD) for their house.
- **Trends :** Highlights both the most and least energy efficient room and device and lets the user know which device is used for the most extended period of time.

---

## 4. Main Menu
Upon opening the programme the home screen provides a menu with the following four options;

- Settings
- Enquire Device On/Off
- Reports
- Trends

Each of these links to a section of the mysmartHome programme.

### Requirements
In order to execute the project code, you must have;

- A computer/laptop.
- A C++ compiler.
- C++11 or newer.
- An Integrated Development Environment (IDE) including for example Code::Blocks or Visual Studio Code.

---

## 5. How to execute the programme
1. Download the project pdf.
2. Open `main.cpp` and execute this within codeblocks or using the Makefile with gcc.
3. Compile and run the programme.
4. The main menu will then be shown on the console.

```bash
./smart_home
