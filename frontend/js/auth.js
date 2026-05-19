/**
 * @typedef {Object} LoginResponse
 * @property {string=} token
 * @property {string=} error
 */

/**
 * @typedef {Object} RegisterResponse
 * @property {string=} message
 * @property {string=} error
 */

function showError(message) {
    const errorBox = document.getElementById("auth-error");

    if (errorBox) {
        errorBox.textContent = message;
    }
}



async function login(username, password) {

    const data = await apiRequest(
        "/login",
        "POST",
        { username, password }
    );

    if (data.token) {

        localStorage.setItem("token", data.token);

        window.location.href = "dashboard.html";
    } else {
        showError(data.error || "Login failed");
    }
}

async function register(username, password) {

    const data = await apiRequest(
        "/register",
        "POST",
        { username, password }
    );

    if (data.message) {

        // optional success feedback instead of alert
        showError(""); // clear error

        window.location.href = "login.html";

    } else {
        showError(data.error || "Register failed");
    }
}

document.addEventListener("DOMContentLoaded", () => {

    const loginForm = document.getElementById("login-form");

    if (loginForm) {
        loginForm.addEventListener("submit", async (e) => {
            e.preventDefault();

            const username = document.getElementById("username").value;
            const password = document.getElementById("password").value;

            await login(username, password);
        });
    }

    const registerForm = document.getElementById("register-form");

    if (registerForm) {
        registerForm.addEventListener("submit", async (e) => {
            e.preventDefault();

            const username = document.getElementById("username").value;
            const password = document.getElementById("password").value;
            const confirmPassword = document.getElementById("confirm-password").value;

            if (password !== confirmPassword) {
                showError("Passwords do not match");
                return;
            }

            await register(username, password);
        });
    }
});

function logout() {

    localStorage.removeItem("token");

    window.location.href = "login.html";
}