const API_BASE = "/api/tasks";

const form = document.getElementById("task-form");
const input = document.getElementById("task-title");
const list = document.getElementById("task-list");
const emptyState = document.getElementById("empty-state");
const errorState = document.getElementById("error-state");
const filterButtons = document.querySelectorAll(".filter-btn");

let tasks = [];
let currentFilter = "all";

async function fetchTasks() {
  try {
    const res = await fetch(API_BASE);
    if (!res.ok) throw new Error("Failed to load tasks");
    tasks = await res.json();
    render();
    hideError();
  } catch (err) {
    showError("Could not reach the backend. Is the server running on port 8080?");
  }
}

async function addTask(title) {
  try {
    const res = await fetch(API_BASE, {
      method: "POST",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ title, done: false }),
    });
    if (!res.ok) throw new Error("Failed to add task");
    const newTask = await res.json();
    tasks.push(newTask);
    render();
  } catch (err) {
    showError("Could not add the task. Please try again.");
  }
}

async function toggleTask(id, done) {
  try {
    const res = await fetch(`${API_BASE}/${id}`, {
      method: "PUT",
      headers: { "Content-Type": "application/json" },
      body: JSON.stringify({ done }),
    });
    if (!res.ok) throw new Error("Failed to update task");
    const updated = await res.json();
    tasks = tasks.map((t) => (t.id === id ? updated : t));
    render();
  } catch (err) {
    showError("Could not update the task. Please try again.");
  }
}

async function deleteTask(id) {
  try {
    const res = await fetch(`${API_BASE}/${id}`, { method: "DELETE" });
    if (!res.ok && res.status !== 204) throw new Error("Failed to delete task");
    tasks = tasks.filter((t) => t.id !== id);
    render();
  } catch (err) {
    showError("Could not delete the task. Please try again.");
  }
}

function showError(message) {
  errorState.textContent = message;
  errorState.hidden = false;
}

function hideError() {
  errorState.hidden = true;
}

function filteredTasks() {
  if (currentFilter === "active") return tasks.filter((t) => !t.done);
  if (currentFilter === "done") return tasks.filter((t) => t.done);
  return tasks;
}

function render() {
  const visible = filteredTasks();
  list.innerHTML = "";

  visible.forEach((task) => {
    const li = document.createElement("li");
    li.className = "task-item" + (task.done ? " done" : "");

    const checkbox = document.createElement("input");
    checkbox.type = "checkbox";
    checkbox.checked = task.done;
    checkbox.addEventListener("change", () => toggleTask(task.id, checkbox.checked));

    const title = document.createElement("span");
    title.className = "task-title";
    title.textContent = task.title;

    const deleteBtn = document.createElement("button");
    deleteBtn.className = "delete-btn";
    deleteBtn.textContent = "×";
    deleteBtn.addEventListener("click", () => deleteTask(task.id));

    li.append(checkbox, title, deleteBtn);
    list.appendChild(li);
  });

  emptyState.hidden = visible.length !== 0;
}

form.addEventListener("submit", (e) => {
  e.preventDefault();
  const title = input.value.trim();
  if (!title) return;
  addTask(title);
  input.value = "";
});

filterButtons.forEach((btn) => {
  btn.addEventListener("click", () => {
    filterButtons.forEach((b) => b.classList.remove("active"));
    btn.classList.add("active");
    currentFilter = btn.dataset.filter;
    render();
  });
});

fetchTasks();
