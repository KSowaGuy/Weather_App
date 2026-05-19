/**
 * @typedef {Object} WeatherResponse
 * @property {string} city
 * @property {number} temperature
 * @property {string} description
 * @property {string=} error
 */

async function searchWeather() {

    const city = document.getElementById("city").value;

    const token = localStorage.getItem("token");


    if (!city || city.length > 100) {
        const result = document.getElementById("weather-result");

        result.innerHTML = "";

        const error = document.createElement("p");
        error.className = "error-text";
        error.textContent = "Invalid city name";

        result.appendChild(error);
        return;
    }

    /** @type {WeatherResponse} */
    const data = await apiRequest(
        `/weather?city=${encodeURIComponent(city)}`,
        "GET",
        null,
        token
    );

    const result =
        document.getElementById("weather-result");

    if (data.error) {

        result.innerHTML = "";

        const error = document.createElement("p");
        error.className = "error-text";
        error.textContent = data.error;

        result.appendChild(error);
        return;
    }

    result.innerHTML = "";

    const cityEl = document.createElement("h2");
    cityEl.textContent = data.city;

    const tempEl = document.createElement("p");
    tempEl.textContent = `${Number(data.temperature).toFixed(1)} °C`;

    const descEl = document.createElement("p");
    descEl.textContent = data.description;

    result.appendChild(cityEl);
    result.appendChild(tempEl);
    result.appendChild(descEl);
}

document.addEventListener("DOMContentLoaded", () => {

    const token = localStorage.getItem("token");

    if (!token) {

        window.location.href = "login.html";

        return;
    }

    const form =
        document.getElementById("weather-form");

    if (form) {

        form.addEventListener("submit", async (e) => {

            e.preventDefault();

            await searchWeather();
        });
    }

    const logoutButton =
        document.getElementById("logout-button");

    if (logoutButton) {

        logoutButton.addEventListener(
            "click",
            logout
        );
    }
});