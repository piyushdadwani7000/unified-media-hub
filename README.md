# The Fluid Curator — Setup Guide

## Project Structure

```
fluid-curator/
├── sql/
│   └── schema.sql              ← Run this first in MySQL
├── backend/
│   ├── CMakeLists.txt
│   ├── include/
│   │   ├── Media.h             ← Base class (OOP)
│   │   ├── Game.h              ← Derived class
│   │   ├── Movie.h             ← Derived class (also has Podcast)
│   │   ├── TVShow.h            ← Derived class
│   │   ├── MediaRepository.h   ← DB abstraction layer
│   │   ├── JsonSerializer.h    ← C++ → JSON converter
│   │   └── crow_all.h          ← ⚠ DOWNLOAD SEPARATELY (step 3)
│   └── src/
│       ├── main.cpp            ← Crow REST server + routes
│       └── MediaRepository.cpp ← All SQL queries
└── frontend/
    ├── package.json
    └── src/                    ← React app
```

---

## STEP 1 — Install Prerequisites

### Windows (recommended: Visual Studio 2022 or VS Code + MSVC)

1. **MySQL Server 8.x**
   - Download: https://dev.mysql.com/downloads/installer/
   - During install, set root password (you'll use it in `MediaRepository.h`)

2. **C++ Dependencies (vcpkg)**
   Run these exact commands in PowerShell to install the required libraries (`mysql-connector-cpp`, `boost`, `crow`). *(Building may take a few minutes)*:
   ```powershell
   git clone https://github.com/microsoft/vcpkg C:\vcpkg
   C:\vcpkg\bootstrap-vcpkg.bat
   C:\vcpkg\vcpkg install mysql-connector-cpp:x64-windows
   C:\vcpkg\vcpkg install boost:x64-windows
   C:\vcpkg\vcpkg install crow:x64-windows
   ```

3. **CMake** — https://cmake.org/download/

4. **Node.js 18+** — https://nodejs.org/

### Linux (Ubuntu/Debian)

```bash
sudo apt update
sudo apt install -y mysql-server mysql-client
sudo apt install -y libmysqlcppconn-dev
sudo apt install -y cmake build-essential libboost-all-dev
sudo apt install -y nodejs npm
```

### macOS

```bash
brew install mysql mysql-connector-c++ cmake boost node
```

---

## STEP 2 — Set Up the Database

```bash
# Start MySQL
# Windows: MySQL is running as a service after install
# Linux:   sudo systemctl start mysql
# macOS:   brew services start mysql

# Log in and run the schema
mysql -u root -p < sql/schema.sql

# Verify it worked
mysql -u root -p -e "USE fluid_curator; SELECT Title, MediaType FROM MEDIA;"
```

---

## STEP 3 — Download Crow (single header)

Crow is a single-header C++ micro-framework. Download `crow_all.h` and put it in `backend/`:

```bash
# Linux/macOS
curl -L https://github.com/CrowCpp/Crow/releases/download/v1.0+5/crow_all.h \
     -o backend/crow_all.h

# Windows (PowerShell)
Invoke-WebRequest `
  -Uri "https://github.com/CrowCpp/Crow/releases/download/v1.0+5/crow_all.h" `
  -OutFile "backend\crow_all.h"
```

---

## STEP 4 — Configure Your DB Password

Open `backend/include/MediaRepository.h` and change:

```cpp
std::string password = "password";   // <-- change to your MySQL root password
```

---

## STEP 5 — Build the C++ Backend

### Option A: Command Line (Recommended)

After a successful library installation, build the server:

```bash
cd backend
mkdir build && cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build . --config Debug
```

Run the generated binary:
- Windows:   `.\Debug\fluid_curator_server.exe`
- Linux/Mac: `./fluid_curator_server`

### Option B: VS Code (with CMake Tools extension)

1. Install extensions: **CMake Tools** + **C/C++** from Microsoft
2. Open the `backend/` folder in VS Code
3. Press `Ctrl+Shift+P` → type "CMake: Configure" and press Enter
4. Press `Ctrl+Shift+P` → type "CMake: Build" and press Enter
5. Run the generated binary (`.\build\Debug\fluid_curator_server.exe` on Windows).

### Option C: Visual Studio 2022

1. Open Visual Studio → "Open a local folder" → select `backend/`
2. Visual Studio auto-detects CMakeLists.txt
3. Set startup item to `fluid_curator_server.exe`
4. Build → Run (F5)

You should see:
```
[DB] Connected to MySQL: fluid_curator
[Server] The Fluid Curator backend running on :8080
```

---

## STEP 6 — Run the React Frontend

```bash
cd frontend
npm install
npm start
```

React dev server opens at **http://localhost:3000**

The `"proxy": "http://localhost:8080"` in package.json forwards `/api/*`
requests to your C++ server automatically.

---

## STEP 7 — Test the API Manually

```bash
curl http://localhost:8080/api/health
curl http://localhost:8080/api/media
curl http://localhost:8080/api/media/1
curl http://localhost:8080/api/media/type/GAME
curl http://localhost:8080/api/media/type/MOVIE
```

---

## Troubleshooting

| Problem | Fix |
|---------|-----|
| `Access denied for user 'root'` | Wrong password in `MediaRepository.h` |
| `crow_all.h not found` | Download it (Step 3) and place in `backend/` |
| `mysqlcppconn not found` | Install connector (Step 1) or check vcpkg path in CMakeLists.txt |
| React shows "Backend Unreachable" | Start the C++ server first on port 8080 |
| CMake can't find Boost | `sudo apt install libboost-all-dev` or vcpkg install boost |
| Port 8080 already in use | Change `app.port(8080)` in `main.cpp` to 8081, update `api.js` |

---

## OOP Requirements Checklist (for your panel)

| Requirement | Where |
|-------------|-------|
| Base class | `Media.h` |
| Inheritance | `Game.h`, `Movie.h`, `TVShow.h` (all inherit `Media`) |
| Virtual function | `displayDetails()` in `Media.h` |
| Overriding | Each derived class overrides `displayDetails()` |
| Constructor overloading | `Media` has 3 constructors |
| Operator overloading | `operator>` in `Media.h` compares by avgScore |
| Stored Procedure | `AddMediaEntry` in `schema.sql` |
| Stored Function | `CalculateAvgScore(MediaID)` in `schema.sql` |
| INNER JOIN | `getAllMedia()` in `MediaRepository.cpp` |
| Foreign Keys | `EXTERNALRATING`, `EDITORIALREVIEW` → `MEDIA` |
| REST API | `main.cpp` (Crow routes) |
| React Frontend | `frontend/src/` |
