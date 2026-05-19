const API_BASE = "/api";

/**
 * Generic API wrapper for backend communication
 * Handles JSON serialization + auth headers + error handling
 */
async function apiRequest(endpoint, method = "GET", body = null, token = null) {

    const options = {
        method,
        headers: {
            "Content-Type": "application/json"
        }
    };

    if (body) {
        options.body = JSON.stringify(body);
    }

    if (token) {
        options.headers["Authorization"] = `Bearer ${token}`;
    }

    try {
        const response = await fetch(API_BASE + endpoint, options);

        // IMPORTANT: handle HTTP errors explicitly
        const data = await response.json().catch(() => ({}));

        if (!response.ok) {
            return {
                error: data.error || `HTTP Error ${response.status}`
            };
        }

        return data;

    } catch (error) {
        return {
            error: "Network/server error"
        };
    }
}