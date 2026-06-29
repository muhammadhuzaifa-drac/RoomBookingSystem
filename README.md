# Random Room Booking System (Pure C)

A clean, modular, console-based Room Booking System written in Pure C. The project models a hotel with multiple floors and rooms, and implements random room assignment, specific bookings, persistence to disk, and real-time statistics.

## Project Structure

- **[hotel.h](file:///c:/Huzaifa/Projects/RoomBookingSystem/hotel.h)**: Defines constants (`FLOORS`, `ROOMS_PER_FLOOR`), data structures (`Room`, `Hotel`), and function prototypes.
- **[hotel.c](file:///c:/Huzaifa/Projects/RoomBookingSystem/hotel.c)**: Contains implementations for booking logic, cancellation, searching, persistence (file I/O), and statistical calculations.
- **[main.c](file:///c:/Huzaifa/Projects/RoomBookingSystem/main.c)**: Coordinates the console loop, reads menu choices, seeds the random generator, and controls the program lifecycle.
- **[Makefile](file:///c:/Huzaifa/Projects/RoomBookingSystem/Makefile)**: Build instructions for automatic compilation.

---

## Key Features

1. **Hotel Structure**: Models a grid of 5 floors with 10 rooms per floor (50 rooms total) with room numbers configured dynamically (e.g., 101 to 510).
2. **Random Booking**: Uses a random search algorithm with up to 100 trials and a sequential fallback to guarantee assignment if available.
3. **Manual Booking**: Enables reserving a specific room number with custom guest names and check-in dates.
4. **Cancellation**: Frees a booked room and clears its associated guest details.
5. **Persistence**: Saves and loads bookings from a file (`bookings.txt`) using a clean, robust, pipeline-separated format (`|`).
6. **Detailed Statistics**: Calculates overall occupancy rate, floor-by-floor breakdown, and identifies the most occupied floor (handling ties).

---

## Prerequisites

To compile and run this system, you need a C compiler (GCC) installed on your system. 

If using **MinGW on Windows**:
1. Make sure `C:\MinGW\bin` is added to your environment `PATH` variable.
2. The installation should contain GCC and `mingw32-make`.

---

## Compilation Guidelines

Navigate to the project folder in your terminal:
```powershell
cd "c:\Huzaifa\Projects\RoomBookingSystem"
```

### Option A: Using the Makefile (Recommended)
Compile the project automatically using the make target:
```powershell
mingw32-make
```
*Note: If you have a standard POSIX make utility, you can just run `make`.*

This compiles and links the source files into a `booking_system.exe` binary.

### Option B: Compiling Manually with GCC
If you do not have `make` or `mingw32-make` available, compile the source files directly:
```powershell
gcc -Wall -Wextra -std=c99 main.c hotel.c -o booking_system.exe
```

---

## Running the Application

After compiling, launch the executable:
```powershell
.\booking_system.exe
```

### Main Menu Options

- **Option 1**: Shows a status map of all hotel rooms (e.g., `[101:.]` for available, `[101:X]` for booked).
- **Option 2 & 3**: Prompts for booking details.
- **Option 4 & 5**: Cancels or searches room details by room number.
- **Option 7 & 8**: Persists the active state to `bookings.txt` or loads previously saved states.
- **Option 9**: Displays current statistics (occupancy metrics).
- **Option 0**: Exits the system.

---

## Cleaning Build Artifacts

To remove compiled `.o` object files and the `.exe` binary:
```powershell
mingw32-make clean
```
Or manually:
```powershell
del *.o *.exe
```
