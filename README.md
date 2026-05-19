# Weather App

A modern C++20 backend weather service built with clean layered architecture, JWT authentication, weather caching, and Docker support.
The application fetches weather data from an external API, caches responses to reduce API usage, and provides secure REST API endpoints for authenticated users.

---

## Features

- JWT authentication
- Weather caching layer
- REST API built with `cpp-httplib`
- Secure HTTPS requests
- Input validation
- Rate limiting
- MySQL persistence
- Argon2 password hashing
- Docker support
- Cross-platform support:
  - Windows
  - Linux
  - macOS

---

## Tech Stack

### Backend

- C++20
- `cpp-httplib`
- `nlohmann/json`
- `jwt-cpp`
- MySQL Connector/C++
- Argon2
- OpenSSL

### Tooling

- CMake
- Docker
- Git

---

## Quick Start (Docker)

## 1. Clone Repository

```bash
git clone <your_repo_url>
cd Weather_App
```

## 2. Create `.env` file in the project root:

```env
WEATHER_API_KEY=your_api_key
JWT_SECRET=your_super_secret_key
PORT=8080
```

## 3. Build and Run

```bash
docker compose up --build
```

Or:

```bash
docker-compose up --build
```

## 4. Stop Application

```bash
docker compose down
```

---

## Manual Setup

### Windows

## 1. Install Required Tools

Install:

- Visual Studio Community
- CMake
- Git

### Visual Studio

Install Visual Studio with:

- Desktop development with C++

### Verify Installation

```bash
cmake --version
git --version
```

---

## 2. Install vcpkg (Recommended)

```bash
git clone https://github.com/microsoft/vcpkg
cd vcpkg

bootstrap-vcpkg.bat
```

Install dependencies:

```bash
vcpkg install openssl mysql-connector-cpp nlohmann-json argon2
```

---

## 3. Build Project

```bash
git clone <your_repo_url>
cd Weather_App

mkdir build
cd build

cmake ..
cmake --build .
```

---

## 4. Run

```bash
./Weather_App.exe
```

---

### Linux (Ubuntu/Debian)

## 1. Install Dependencies

```bash
sudo apt update

sudo apt install -y \
    build-essential \
    cmake \
    git \
    libssl-dev \
    libmysqlcppconn-dev \
    libargon2-dev
```

---

## 2. Build Project

```bash
git clone <your_repo_url>
cd Weather_App

mkdir build
cd build

cmake ..
make
```

---

## 3. Run

```bash
./Weather_App
```

---

### macOS

## 1. Install Homebrew

Install Homebrew if not already installed.

---

## 2. Install Dependencies

```bash
brew install cmake openssl mysql argon2 git
```

---

## 3. Build Project

```bash
git clone <your_repo_url>
cd Weather_App

mkdir build
cd build

cmake ..
make
```

---

## 4. Run

```bash
./Weather_App
```

---


## Accessing the Application

After starting the application with Docker or running the server manually, open the application in your browser:

```text
https://localhost
```
or
```text
http://localhost
```
The backend API runs on port `8080` by default and can be configured in the `.env` file:

```env
PORT=8080
```

## API Endpoints

## POST `/register`

Registers a new user.

## Request Body

```json
{
  "username": "johnny",
  "password": "StrongPassword123!"
}
```

---

## POST `/login`

Authenticates a user and returns a JWT token.

## Request Body

```json
{
  "username": "johnny",
  "password": "StrongPassword123!"
}
```

---

## GET `/weather?city=London`

Returns weather data for a city.

## Headers

```http
Authorization: Bearer <token>
```

## Example Response

```json
{
  "city": "London",
  "country": "United Kingdom",
  "temperature_c": 18.5,
  "condition": "Partly cloudy"
}
```

---

## Architecture

The application follows a clean layered architecture:

```text
Controller Layer
        ↓
Service Layer
        ↓
Database/API Layer
```

## Responsibilities

### Controllers

Handle HTTP requests and responses.

### Services

Contain business logic and orchestration.

### Database Layer

Handles persistence and weather caching.

### Weather Client

Handles communication with the external weather API.

---

## Security Features

- JWT authentication
- Password complexity validation
- HTTPS requests with SSL verification
- Input sanitization
- Protected API routes
- SQL abstraction layer

---

## Cache Strategy

The application minimizes external API usage using a database cache.

```text
Request weather
       ↓
Check cache
       ↓
Cache hit? ---- YES → Return cached data
       ↓ NO
Call external Weather API
       ↓
Save to cache
       ↓
Return result
```

---

## Validation Rules

### Username

- Maximum 32 characters
- Alphanumeric only
- `_` and `-` allowed

### Password

Must contain:

- Uppercase letter
- Lowercase letter
- Number
- Special character
- Minimum 10 characters

### City

- Alphabetic characters only
- Spaces allowed
- Hyphens allowed

---

## Example Usage

### Register

```bash
curl -X POST http://localhost:8080/register \
-H "Content-Type: application/json" \
-d '{
  "username":"johnny",
  "password":"StrongPassword123!"
}'
```

### Login

```bash
curl -X POST http://localhost:8080/login \
-H "Content-Type: application/json" \
-d '{
  "username":"johnny",
  "password":"StrongPassword123!"
}'
```

### Get Weather

```bash
curl "http://localhost:8080/weather?city=London" \
-H "Authorization: Bearer <token>"
```

## Example Logs

```text
[CONFIG] Environment loaded
[DB] Connected successfully
[HTTP SERVER] Running on port 8080
[CACHE MISS] warsaw
[CACHE HIT] warsaw
```



## Environment Variables

Do not commit your `.env` file or secrets to version control.


## License

MIT License
