// Task Manager - C++ Backend
// A simple REST API server built with cpp-httplib + nlohmann/json.
// Serves a JSON-backed task list API and the static frontend files.

#include "httplib.h"
#include "json.hpp"

#include <fstream>
#include <iostream>
#include <mutex>
#include <sstream>

using json = nlohmann::json;

static const std::string DATA_FILE = "../data/tasks.json";
static std::mutex data_mutex;

// ---------- Persistence helpers ----------

json load_tasks() {
    std::lock_guard<std::mutex> lock(data_mutex);
    std::ifstream in(DATA_FILE);
    if (!in.is_open()) {
        return json::array();
    }
    json data;
    try {
        in >> data;
    } catch (...) {
        return json::array();
    }
    return data;
}

void save_tasks(const json& tasks) {
    std::lock_guard<std::mutex> lock(data_mutex);
    std::ofstream out(DATA_FILE);
    out << tasks.dump(2);
}

int next_id(const json& tasks) {
    int max_id = 0;
    for (const auto& t : tasks) {
        if (t.contains("id") && t["id"].is_number_integer()) {
            max_id = std::max(max_id, t["id"].get<int>());
        }
    }
    return max_id + 1;
}

// ---------- CORS helper (useful if frontend is served separately) ----------

void set_cors(httplib::Response& res) {
    res.set_header("Access-Control-Allow-Origin", "*");
    res.set_header("Access-Control-Allow-Methods", "GET, POST, PUT, DELETE, OPTIONS");
    res.set_header("Access-Control-Allow-Headers", "Content-Type");
}

int main() {
    httplib::Server svr;

    // Serve static frontend files (index.html, style.css, script.js)
    svr.set_mount_point("/", "../frontend");

    // Handle CORS preflight
    svr.Options(R"(/api/.*)", [](const httplib::Request&, httplib::Response& res) {
        set_cors(res);
        res.status = 204;
    });

    // GET /api/tasks - list all tasks
    svr.Get("/api/tasks", [](const httplib::Request&, httplib::Response& res) {
        set_cors(res);
        json tasks = load_tasks();
        res.set_content(tasks.dump(), "application/json");
    });

    // POST /api/tasks - create a new task { "title": "...", "done": false }
    svr.Post("/api/tasks", [](const httplib::Request& req, httplib::Response& res) {
        set_cors(res);
        try {
            json body = json::parse(req.body);
            if (!body.contains("title") || !body["title"].is_string() || body["title"].get<std::string>().empty()) {
                res.status = 400;
                res.set_content(R"({"error":"title is required"})", "application/json");
                return;
            }

            json tasks = load_tasks();
            json new_task;
            new_task["id"] = next_id(tasks);
            new_task["title"] = body["title"];
            new_task["done"] = body.value("done", false);

            tasks.push_back(new_task);
            save_tasks(tasks);

            res.status = 201;
            res.set_content(new_task.dump(), "application/json");
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(R"({"error":"invalid JSON body"})", "application/json");
        }
    });

    // PUT /api/tasks/:id - update a task (title and/or done)
    svr.Put(R"(/api/tasks/(\d+))", [](const httplib::Request& req, httplib::Response& res) {
        set_cors(res);
        int id = std::stoi(req.matches[1]);

        try {
            json body = json::parse(req.body);
            json tasks = load_tasks();

            bool found = false;
            for (auto& t : tasks) {
                if (t["id"] == id) {
                    if (body.contains("title")) t["title"] = body["title"];
                    if (body.contains("done")) t["done"] = body["done"];
                    found = true;
                    res.set_content(t.dump(), "application/json");
                    break;
                }
            }

            if (!found) {
                res.status = 404;
                res.set_content(R"({"error":"task not found"})", "application/json");
                return;
            }

            save_tasks(tasks);
        } catch (const std::exception& e) {
            res.status = 400;
            res.set_content(R"({"error":"invalid JSON body"})", "application/json");
        }
    });

    // DELETE /api/tasks/:id - remove a task
    svr.Delete(R"(/api/tasks/(\d+))", [](const httplib::Request& req, httplib::Response& res) {
        set_cors(res);
        int id = std::stoi(req.matches[1]);

        json tasks = load_tasks();
        json filtered = json::array();
        bool found = false;
        for (auto& t : tasks) {
            if (t["id"] == id) {
                found = true;
                continue;
            }
            filtered.push_back(t);
        }

        if (!found) {
            res.status = 404;
            res.set_content(R"({"error":"task not found"})", "application/json");
            return;
        }

        save_tasks(filtered);
        res.status = 204;
    });

    std::cout << "Task Manager server running at http://localhost:8080" << std::endl;
    svr.listen("0.0.0.0", 8080);

    return 0;
}
