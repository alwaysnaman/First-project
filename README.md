# Task Manager

A full-stack task manager: a C++ REST API backend and an HTML/CSS/JS frontend, served together on `http://localhost:8080`.

- **Backend:** C++17, [cpp-httplib](https://github.com/yhirose/cpp-httplib) for the HTTP server, [nlohmann/json](https://github.com/nlohmann/json) for JSON. Tasks persist to a JSON file on disk — no database setup needed.
- **Frontend:** Plain HTML/CSS/JS (no build step, no framework). Talks to the backend via `fetch()`.

## Features

- Add, complete/uncomplete, and delete tasks
- Filter by All / Active / Done
- Tasks persist across restarts (`data/tasks.json`)
- Simple REST API you can call from `curl`, Postman, or any other client

## Project structure

```
task-manager/
├── backend/
│   ├── main.cpp          # Server + REST API (GET/POST/PUT/DELETE /api/tasks)
│   ├── CMakeLists.txt     # CMake build config
│   └── include/           # Vendored single-header libraries
│       ├── httplib.h
│       └── json.hpp
├── frontend/
│   ├── index.html
│   ├── style.css
│   └── script.js
├── data/
│   └── tasks.json         # Task storage (auto-created/updated)
├── .gitignore
└── README.md
```

## Requirements

- A C++17 compiler (g++ or clang++)
- CMake 3.10+ (optional — you can also compile directly, see below)

## Build & run

### Option A: CMake

```bash
cd backend
mkdir build && cd build
cmake ..
cmake --build .
./task_manager
```

### Option B: Direct compile (no CMake needed)

```bash
cd backend
g++ -std=c++17 -O2 -Iinclude main.cpp -o task_manager -lpthread
./task_manager
```

Then open **http://localhost:8080** in your browser.

## API reference

| Method | Endpoint          | Body                          | Description            |
|--------|-------------------|--------------------------------|-------------------------|
| GET    | `/api/tasks`      | —                               | List all tasks          |
| POST   | `/api/tasks`      | `{ "title": "..." }`           | Create a task            |
| PUT    | `/api/tasks/:id`  | `{ "title"?, "done"? }`        | Update a task            |
| DELETE | `/api/tasks/:id`  | —                               | Delete a task            |

Example:

```bash
curl -X POST http://localhost:8080/api/tasks \
  -H "Content-Type: application/json" \
  -d '{"title":"Buy groceries"}'
```

## Pushing this to GitHub

From the `task-manager/` folder:

```bash
git init
git add .
git commit -m "Initial commit: task manager app"
git branch -M main
git remote add origin https://github.com/<your-username>/<your-repo>.git
git push -u origin main
```

## Notes / possible extensions

- The `data/tasks.json` file is committed with an empty array by default; it will be rewritten as you use the app.
- To reset all tasks, stop the server and set `data/tasks.json` back to `[]`.
- Ideas for extending this: due dates, tags/categories, user accounts + auth, swap the JSON file for SQLite, add pagination.

## License

MIT — see [LICENSE](LICENSE).
