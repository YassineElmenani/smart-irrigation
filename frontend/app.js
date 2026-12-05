
// ========================================
// 1. Get HTML elements
// ========================================

const deviceSelect = document.getElementById("device-select");
const connectionStatus = document.getElementById("connection-status");

const soilMoistureValue = document.getElementById("soil-moisture-value");
const temperatureValue = document.getElementById("temperature-value");
const airHumidityValue = document.getElementById("air-humidity-value");
const predictionValue = document.getElementById("prediction-value");
const pumpStatusValue = document.getElementById("pump-status-value");
const lastUpdate = document.getElementById("last-update");
const samplesValue = document.getElementById("samples-value");
const soilMinValue = document.getElementById("soil-min-value");
const soilMaxValue = document.getElementById("soil-max-value");
const soilAvgValue = document.getElementById("soil-avg-value");
const historyTable = document.getElementById("history-table");
const historyMessage = document.getElementById("history-message");
let soilMoistureChart = null;


// ========================================
// 2. Retrieve latest telemetry
// ========================================

async function loadLatestTelemetry() {

    // Get the selected ESP32 device
    const deviceId = deviceSelect.value;

    try {

        // Check whether the backend is responding
        const healthResponse = await fetch("/health");

        if (!healthResponse.ok) {
            throw new Error("Backend is unavailable");
        }

        connectionStatus.textContent = "Backend connected";


        // Request the latest measurement
        const response = await fetch(
            `/api/telemetry/latest?device_id=${encodeURIComponent(deviceId)}`
        );

        // Handle devices with no measurements
        if (response.status === 404) {
            soilMoistureValue.textContent = "-- %";
            temperatureValue.textContent = "-- °C";
            airHumidityValue.textContent = "-- %";
            predictionValue.textContent = "--";
            pumpStatusValue.textContent = "--";
            lastUpdate.textContent = "No measurements found";

            return;
        }

        if (!response.ok) {
            throw new Error(`Request failed: ${response.status}`);
        }

        // Convert the JSON response into a JavaScript object
        const data = await response.json();


        // ========================================
        // 3. Update the dashboard
        // ========================================

        soilMoistureValue.textContent =
            `${data.soil_moisture} %`;

        temperatureValue.textContent =
            `${data.temperature} °C`;

        airHumidityValue.textContent =
            `${data.air_humidity} %`;


        // Convert the prediction into readable text
        if (data.prediction === "irrigate") {
            predictionValue.textContent = "Irrigation needed";
        } else if (data.prediction === "no_irrigate") {
            predictionValue.textContent = "No irrigation needed";
        } else {
            predictionValue.textContent = "--";
        }


        // Display the recorded pump state
        pumpStatusValue.textContent =
            data.pump_status?.toUpperCase() ?? "--";


        // Display the measurement reception time
        const dateValue = data.received_at ?? data.timestamp;

        if (dateValue) {
            const date = new Date(dateValue);

            lastUpdate.textContent = Number.isNaN(date.getTime())
                ? dateValue
                : date.toLocaleString();
        } else {
            lastUpdate.textContent = "Time unavailable";
        }

    } catch (error) {

        connectionStatus.textContent = "Connection error";

        console.error("Dashboard error:", error);
    }
}

async function loadStatistics() {

    const deviceId = deviceSelect.value;

    try {

        const response = await fetch(
            `/api/telemetry/stats?device_id=${encodeURIComponent(deviceId)}&hours=24`
        );

        if (!response.ok) {
            throw new Error(`Statistics request failed: ${response.status}`);
        }

        const data = await response.json();

        // Number of measurements
        samplesValue.textContent = data.samples;

        // Display soil moisture statistics
        soilMinValue.textContent =
            data.soil_moisture_min === null
                ? "--"
                : `${Number(data.soil_moisture_min).toFixed(1)} %`;

        soilMaxValue.textContent =
            data.soil_moisture_max === null
                ? "--"
                : `${Number(data.soil_moisture_max).toFixed(1)} %`;

        soilAvgValue.textContent =
            data.soil_moisture_avg === null
                ? "--"
                : `${Number(data.soil_moisture_avg).toFixed(1)} %`;

    } catch (error) {

        console.error("Statistics error:", error);

    }
}


function updateSoilMoistureChart(records) {

    // Check that Chart.js loaded successfully
    if (typeof Chart === "undefined") {
        console.error("Chart.js is not loaded.");
        return;
    }

    // API returns newest first.
    // Reverse a copy to display measurements chronologically.
    const chronologicalRecords = [...records].reverse();

    // Prepare chart labels (measurement dates)
    const labels = chronologicalRecords.map(record => {

        const dateValue = record.received_at ?? record.timestamp;

        if (!dateValue) return "Unknown time";

        const date = new Date(dateValue);

        return Number.isNaN(date.getTime())
            ? "Unknown time"
            : date.toLocaleString();

    });

    // Prepare soil moisture values
    const values = chronologicalRecords.map(
        record => Number(record.soil_moisture)
    );

    // Get the chart canvas
    const canvas = document.getElementById("soil-moisture-chart");

    // Create the chart the first time
    if (soilMoistureChart === null) {

        soilMoistureChart = new Chart(canvas, {

            type: "line",

            data: {
                labels: labels,

                datasets: [{
                    label: "Soil Moisture (%)",
                    data: values,
                    borderColor: "#237a57",
                    backgroundColor: "rgba(35, 122, 87, 0.12)",
                    borderWidth: 2,
                    pointRadius: 5,
                    pointHoverRadius: 7,
                    tension: 0.3,
                    fill: true
                }]
            },

            options: {
                responsive: true,
                maintainAspectRatio: false,

                plugins: {
                    legend: {
                        display: true
                    }
                },

                scales: {
                    y: {
                        min: 0,
                        max: 100,
                        title: {
                            display: true,
                            text: "Soil Moisture (%)"
                        }
                    },

                    x: {
                        title: {
                            display: true,
                            text: "Measurement Time"
                        }
                    }
                }
            }

        });

    } else {

        // Update the existing chart with new measurements
        soilMoistureChart.data.labels = labels;
        soilMoistureChart.data.datasets[0].data = values;

        soilMoistureChart.update();

    }
}


async function loadTelemetryHistory() {

    const deviceId = deviceSelect.value;

    try {

        // Request the latest 10 measurements for this device
        const response = await fetch(
            `/api/telemetry?skip=0&limit=10&device_id=${encodeURIComponent(deviceId)}`
        );

        if (!response.ok) {
            throw new Error(`History request failed: ${response.status}`);
        }

        // The backend returns an array of measurements
        const records = await response.json();

        updateSoilMoistureChart(records);

        // Clear the previous table contents
        historyTable.replaceChildren();

        // Handle the case where no records exist
        if (records.length === 0) {
            historyMessage.textContent = "No measurements found for this device.";
            return;
        }

        historyMessage.textContent =
            `Showing ${records.length} recent measurements.`;

        // Create one table row for each measurement
        records.forEach(record => {

            const row = document.createElement("tr");

            // Format the measurement date
            const dateValue = record.received_at ?? record.timestamp;
            const date = dateValue ? new Date(dateValue) : null;

            const formattedDate = date && !Number.isNaN(date.getTime())
                ? date.toLocaleString()
                : "--";

            // Convert prediction into readable text
            const prediction =
                record.prediction === "irrigate"
                    ? "Irrigation needed"
                    : record.prediction === "no_irrigate"
                        ? "No irrigation needed"
                        : "--";

            // Values to display in the table
            const values = [
                formattedDate,
                `${record.soil_moisture} %`,
                `${record.temperature} °C`,
                `${record.air_humidity} %`,
                prediction,
                record.pump_status?.toUpperCase() ?? "--"
            ];

            // Create a table cell for every value
            values.forEach(value => {

                const cell = document.createElement("td");

                cell.textContent = value;

                row.appendChild(cell);

            });

            // Add the completed row to the table
            historyTable.appendChild(row);

        });

    } catch (error) {

        historyMessage.textContent = "Unable to load measurement history.";

        console.error("History error:", error);

    }
}



// ========================================
// 4. React to device selection
// ========================================

async function loadDashboard() {

    await Promise.all([
        loadLatestTelemetry(),
        loadStatistics(),
        loadTelemetryHistory()
    ]);

}

deviceSelect.addEventListener("change", loadDashboard);

loadDashboard();

setInterval(loadDashboard, 15000);