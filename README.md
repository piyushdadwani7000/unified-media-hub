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

## Running the Application

### 1. Run the C++ Backend
```bash
cd backend
.\build\Release\fluid_curator_server.exe
```

### 2. Run the React Frontend
*(Open a new terminal window)*
```bash
cd frontend
npm start
```

The React app will automatically open in your browser at **http://localhost:3000**. The proxy is already configured to route API calls to your C++ server on port 8080!

---

## OOP Concepts Demonstration Guide



### 1. Polymorphism
- The application processes all Database objects uniformly without knowing their specific types upon database query. 
- **Where:** `backend/include/Media.h` (Lines ~42+).
- **Example:** We defined `virtual std::string getType() const = 0;` inside the parent class, forcing every unique media class child to self-declare its type organically.

### 2. Inheritance
- The application strips all duplicate field definitions (like Title, ReleaseDate) into a parent `Media` base. Custom fields exist inside specialized children.
- **Where:** `backend/include/Game.h` (Line 8+).
- **Example:** `class Game : public Media` shows explicit inheritance where the specific `Game` class takes the Parent `Media` class blueprint and expands it with local parameters like `minRAM` and `platform`.

### 3. Overloading
- The system gracefully handles multiple initializations and custom sorting algorithms dynamically.
- **Where:** `backend/include/Media.h` (Lines ~25+ and ~50+).
- **Function Overloading:** You built explicit `Media(...)` constructors that handle different parameters depending on what query logic is calling it.
- **Operator Overloading:** You successfully overloaded the greater-than bracket `bool operator>(const Media& other) const` giving C++ the native ability to compare Media popularity generically across completely different media types.

### 4. Overriding
- The polymorphic children must dictate how they actually act. Here we force a child context over a generic Parent frame.
- **Where:** `backend/include/Game.h` (Lines ~38+).
- **Example:** You use the `override` keyword on `void displayDetails() const override { ... }` so that if someone runs the parent function `Media.displayDetails()`, it dynamically intercepts and runs the specific `[GAME]` terminal print formatter instead.

---

## DBMS Concepts Demonstration Guide



### 1. DDL and DML Commands
- **DDL (Data Definition Language)**: Used for defining the entire architecture. 
  - **Where:** Located in `sql/schema.sql`. 
  - **Example:** `CREATE TABLE IF NOT EXISTS MEDIA ( MediaID INT AUTO_INCREMENT PRIMARY KEY ... )` dropping and recreating schemas cleanly.
- **DML (Data Manipulation Language)**: Used for querying and populating the database.
  - **Where:** Used heavily in `backend/src/MediaRepository.cpp` (SQL `SELECT` statement mapping) and `sql/schema.sql` (Seed data `INSERT INTO` around line 184).
  - **Example:** `INSERT INTO MEDIA (Title, ReleaseDate, ...) VALUES ('Elden Ring', '2022-02-25', ...)`

### 2. Relation Between Two Tables
- We implemented both a **One-to-One** relationship between the parent `MEDIA` table and its polymorphic specialized child tables (`GAME`, `MOVIE`), and a **One-to-Many** relationship from `MEDIA` to `EXTERNALRATING`.
- **Where:** `sql/schema.sql`
- **Example:** The `MOVIE` table defines `MediaID INT PRIMARY KEY` and enforces relational linkage using `FOREIGN KEY (MediaID) REFERENCES MEDIA(MediaID) ON DELETE CASCADE`.

### 3. Constraints
- The schema enforces strict logic to maintain data integrity.
- **Where:** `sql/schema.sql` throughout all table creations.
- **Examples Implemented:** 
  - `PRIMARY KEY` (Ensures unique indexing on `MediaID`).
  - `NOT NULL` (Enforces that core fields like `Title` or `ReleaseDate` cannot be empty).
  - `ENUM('MOVIE','TVSHOW','GAME','PODCAST')` (Prevents bad inputs, forcing `MediaType` to string literals).
  - `UNIQUE KEY uq_media_source (MediaID, Source)` (Prevents duplicate review sources from the same publication).

### 4. Use of Joins
- Real-world database APIs must aggregate data. We use massive `LEFT JOIN` operations to cleanly combine the base `MEDIA` records with all possible subtype definitions dynamically.
- **Where:** `backend/src/MediaRepository.cpp` inside `MediaRepository::getAllMedia()`.
- **Example:** 
  ```sql
  SELECT m.MediaID, m.Title, m.CreatedAt, g.Platform, t.Seasons
  FROM MEDIA m
  LEFT JOIN GAME g ON m.MediaID = g.MediaID
  LEFT JOIN TVSHOW t ON m.MediaID = t.MediaID
  LEFT JOIN MOVIE mo ON m.MediaID = mo.MediaID
  ```

### 5. Create a Function or Procedure
- The database is intelligent and performs processing natively via Routines.
- **Where:** `sql/schema.sql`
- **Stored Function Example:** `CalculateAvgScore(p_MediaID INT)` reads aggregate math, doing `AVG((Score / MaxScore) * 10.0)` from `EXTERNALRATING` to convert varying review scales securely into a strict 10.0 scale natively in the database.
- **Stored Procedure Example:** `AddMediaEntry` uses a `START TRANSACTION`, inserts the base media row, fetches the `LAST_INSERT_ID()`, handles an intricate `CASE` statement, and seamlessly maps the new ID sequentially into the specific child tables.

### 6. Backend Connectivity & Core DB Operations
- The Database is securely isolated behind the C++ Server logic, feeding the React Client.
- **Where:** Implemented heavily within `backend/src/MediaRepository.cpp` (see the `MediaRepository` constructor for the connector, and methods like `getAllMedia()` for cursors and queries).
- **How the Pipeline Works:**
  1. The User's browser natively calls `fetch('/api/media')` from React.
  2. The modern C++ Crow API server intercepts `/api/media`.
  3. **C++ As A Connector**: The server spins up the **Oracle MySQL C++ Connector** (`sql::mysql::MySQL_Driver`) and logically bonds to the DB via `driver->connect()`.
  4. **Create Cursor for the Database**: To manipulate data, the backend generates statements (`conn->createStatement()`) acting as our cursor handle for database operations.
  5. **Execute SQL Queries**: Methods like `stmt->executeQuery(sql)` push raw SQL over the wire to retrieve/modify our records.
  6. The C++ Backend uses the cursor (`rs->next()`) to rip out the structured Table rows, instantiating C++ OOP classes (`std::make_shared<Game>`).
  7. The C++ `JsonSerializer` converts those memory objects into dynamic JSON arrays, securely streaming them back visually to the Frontend React client!
