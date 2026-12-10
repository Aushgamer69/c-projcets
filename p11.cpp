// - Built a console countdown timer in C++ that takes minutes and seconds and formats the remaining time as `HH:MM:SS`.
// - Used `<chrono>` and `<thread>` (`this_thread::sleep_for`) for one-second timing intervals and `<iomanip>` (`setw` and `setfill`) to keep leading zeros in place.
// - Added basic negative-input guarding so invalid times exit cleanly instead of starting a broken countdown.
// - Added a `"time up"` message and a Windows `Beep` call (`<windows.h>`) at the end of the loop (still tuning the frequency and 30-second ring behavior).
// - Tested on Windows in VS Code; needs Windows audio/console support for `Beep`.
#include <iostream>
#include <iomanip>
#include <chrono>
#include <thread>
#include <windows.h>
using namespace std;

void displayTime(int TotalTime)
{
    int hours = 0;
    int minutes = 0;
    int seconds = 0;
    hours = TotalTime / 3600;
    minutes = TotalTime % 3600 / 60;
    seconds = TotalTime % 60;
    cout << setfill('0') << setw(2) << hours << ":" << setw(2) << minutes << ":" << setw(2) << seconds << endl;
}
int main()
{

    int minutes = 0;
    int seconds = 0;
    cout << "Set Time" << endl;
    cin >> minutes >> seconds;

    int TotalTime = 0;
    if (minutes < 0 || seconds < 0)
    {
        return 0;
    }
    TotalTime = (minutes * 60) + seconds;

    while (TotalTime >= 0)
    {

        displayTime(TotalTime);
        if (TotalTime == 0)
            break;
        this_thread::sleep_for(chrono::seconds(1));
        TotalTime--;
    }
    cout << "time up" << endl;
    Beep(30000, 5000);

    return 0;
}