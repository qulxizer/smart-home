#define UNIT_TEST
#include "main.cpp"
#include <cassert>
#include <cmath>
#include <sstream>

void testIsInRange() {
  assert(isInRange(1, 3) == true);
  assert(isInRange(3, 3) == true);
  assert(isInRange(0, 3) == false);
  assert(isInRange(-1, 3) == false);
  assert(isInRange(4, 3) == false);
}

void testGetDeviceHours() {
  Device d1 = {"", false, 0, 0, 60};
  assert(getDeviceHours(d1) == 0.0);

  Device d2 = {"", false, 1000, 1000 + 5400, 60}; // 1.5 hours
  assert(fabs(getDeviceHours(d2) - 1.5) < 0.0001);
}

void testAuth() {
  // Mock wrong passwords x3
  istringstream failIn("1111\n2222\n3333\n");
  ostringstream devNull;
  auto *oldIn = cin.rdbuf(failIn.rdbuf());
  auto *oldOut = cout.rdbuf(devNull.rdbuf());

  assert(Authenticate_User() == false);

  // Mock wrong then right password
  istringstream passIn("1234\n5680\n");
  cin.rdbuf(passIn.rdbuf());
  assert(Authenticate_User() == true);

  cin.rdbuf(oldIn);
  cout.rdbuf(oldOut);
}

void testReportsAndTrends() {
  // Appendix 2 scenario: 60W (1.5h), 40W (4.5h), 75W (9h)
  Room r1;
  r1.ID = 0;
  r1.Devices.push_back({"", false, 1000, 1000 + 5400, 60});  // 0.09 kWh
  r1.Devices.push_back({"", false, 1000, 1000 + 16200, 40}); // 0.18 kWh
  r1.Devices.push_back({"", false, 1000, 1000 + 32400, 75}); // 0.675 kWh
  vector<Room> rooms = {r1};

  istringstream enterIn("\n\n");
  ostringstream out;
  auto *oldIn = cin.rdbuf(enterIn.rdbuf());
  auto *oldOut = cout.rdbuf(out.rdbuf());

  Reports(&rooms);
  string repOut = out.str();
  assert(repOut.find("0.945 kWh") != string::npos);
  assert(repOut.find("1.003 BD") != string::npos);
  out.str("");
  Trends(&rooms);
  string trendOut = out.str();
  assert(trendOut.find("Room-1") != string::npos);
  assert(trendOut.find("Device-3") != string::npos);

  cin.rdbuf(oldIn);
  cout.rdbuf(oldOut);
}
void testCumulativeManualMode() {
  Room r1;
  r1.ID = 0;
  r1.Devices.push_back({"", false, 0, 0, 100, 0.0});
  vector<Room> rooms = {r1};

  ostringstream devNull;
  auto *oldIn = cin.rdbuf();
  auto *oldOut = cout.rdbuf(devNull.rdbuf());

  // Session 1: fake 1h ON, then turn OFF via ManualMode
  rooms[0].Devices[0].Status = true;
  rooms[0].Devices[0].OnTime = time(nullptr) - 3600;
  istringstream off1("1\n1\n2\n");
  cin.rdbuf(off1.rdbuf());
  ManualMode(&rooms);

  assert(rooms[0].Devices[0].Status == false);
  assert(fabs(getDeviceHours(rooms[0].Devices[0]) - 1.0) < 0.01);

  // Session 2: fake another 0.5h ON, then turn OFF (total should be 1.5h)
  rooms[0].Devices[0].Status = true;
  rooms[0].Devices[0].OnTime = time(nullptr) - 1800;
  istringstream off2("1\n1\n2\n");
  cin.rdbuf(off2.rdbuf());
  ManualMode(&rooms);

  assert(fabs(getDeviceHours(rooms[0].Devices[0]) - 1.5) < 0.01);

  // Session 3: currently running 0.5h + banked 1.5h = 2.0h
  rooms[0].Devices[0].Status = true;
  rooms[0].Devices[0].OnTime = time(nullptr) - 1800;
  assert(fabs(getDeviceHours(rooms[0].Devices[0]) - 2.0) < 0.01);

  cin.rdbuf(oldIn);
  cout.rdbuf(oldOut);
}
void testCumulativeTimerMode() {
  Room r1;
  r1.ID = 0;
  r1.Devices.push_back({"", false, 0, 0, 1000, 0.0});
  vector<Room> rooms = {r1};

  ostringstream devNull;
  auto *oldIn = cin.rdbuf();
  auto *oldOut = cout.rdbuf(devNull.rdbuf());

  // Schedule 1: 15:00 to 20:00 (5 hours)
  istringstream sched1("1\n1\n15 00\n20 00\n");
  cin.rdbuf(sched1.rdbuf());
  TimerMode(&rooms);
  assert(fabs(getDeviceHours(rooms[0].Devices[0]) - 5.0) < 0.01);

  // Schedule 2: 12:00 to 16:00 (4 hours) -> total should be 9 hours
  istringstream sched2("1\n1\n12 00\n16 00\n");
  cin.rdbuf(sched2.rdbuf());
  TimerMode(&rooms);
  assert(fabs(getDeviceHours(rooms[0].Devices[0]) - 9.0) < 0.01);

  cin.rdbuf(oldIn);
  cout.rdbuf(oldOut);
}

int main() {
  testIsInRange();
  cout << "[PASS] testIsInRange" << endl;

  testGetDeviceHours();
  cout << "[PASS] testGetDeviceHours" << endl;

  testAuth();
  cout << "[PASS] testAuth" << endl;

  testReportsAndTrends();
  cout << "[PASS] testReportsAndTrends" << endl;

  testCumulativeManualMode();
  cout << "[PASS] testCumulativeManualMode" << endl;

  cout << "\nAll tests passed!" << endl;
  return 0;
}
